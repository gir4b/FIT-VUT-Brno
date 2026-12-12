// Program vykona zhlukovu analyzu flowov nacitanych z tecxtoveho suboru, zluci ich
// do zadaneho poctu clusterov a vypise na standardny vystup

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IP_LENGTH 16
#define STANDARD_INPUT_LENGTH 7
#define WEIGHTS_COUNT 4

/*
    Datovy typ flow uchováva informacie o jednom sietovom toku
*/
typedef struct
{
    int flow_id;          // identifikátor toku
    int total_bytes;      // celkove prenesene data (byte)
    int flow_duration;    // dlzka trvania toku (sek)
    double avg_ira_time;  // priemerna doba medzi paketmi (sek)
    double avg_pt_length; // priemerna dlzka paketu (byte)
} Flow;

/*
    Datovy typ Cluster zdruzuje k sebe jednotlivé Flow-y
*/
typedef struct
{
    Flow *clust; // prvky clusteru
    int capacity;
    int size; // pocet prvkov clusteru
} Cluster;

/*
    Funkcia print_flow vypise jeden prvok struktury Flow
    pouzivane pri debuggovani
*/
/*
void print_flow(Flow flow){
    printf("%d %d %d %lf %lf\n", flow.flow_id, flow.total_bytes,
        flow.flow_duration, flow.avg_ira_time, flow.avg_pt_length );
}*/

/*
    Funkcia print_clust vypise obsah jednej struktury Cluster
    pouzivane pri debuggovani
*/
/*
void print_clust(Cluster *c){
    printf("SIZE: %d, CAPACITY: %d\n", c->size, c->capacity);
    for(int i = 0; i<c->size; i++){
        print_flow(c->clust[i]);
    }
}*/

/*
    Funkcia cluster_init vytvori jednu strukturu Cluster, nastavi velkost na 0,
    alokuje miesto pre jednu strukturu Flow a kapacitu nastavi na 1
*/
int cluster_init(Cluster *c)
{
    c->clust = malloc(sizeof(Flow));
    if (c->clust == NULL)
    { // nepodarilo sa alokovat pamat
        fprintf(stderr, "No memory");
        return 1;
    }

    c->size = 0;
    c->capacity = 1;
    return 0;
}

/*
    Funkcia cluster_add zvacsi alokovanu pamat o zadany parameter count
*/
int cluster_add(Cluster *c, int count)
{
    c->clust = realloc(c->clust, (c->capacity + count) * sizeof(Flow));
    if (c->clust == NULL)
    { // nepodarilo sa alokovat pamat
        fprintf(stderr, "No memory");
        return 1;
    }

    c->capacity += count;
    return 0;
}

/*
    Funkcia cluster_free uvolní alokovanu pamat a nastavy velkost
    a kapacitu na 0
*/
void cluster_free(Cluster *c)
{
    free(c->clust);
    c->clust = NULL;
    c->size = 0;
    c->capacity = 0;
}

/*
    Funkcia distance vypocita vazenu euklidovsku vzdialenost medzi dvomi Clustermi.
    Vahy jednotlivich prvkov v clusteroch su ulozene v zozname weights.
*/
double distance(Cluster *c1, Cluster *c2, double weights[WEIGHTS_COUNT])
{

    double min = INFINITY;

    for (int i = 0; i < c1->size; i++)
    {
        for (int j = 0; j < c2->size; j++)
        { // porovname kazdy Flow v Clustri c1 s Flowmi v c2

            Flow *f1 = &(c1->clust[i]);
            Flow *f2 = &(c2->clust[j]);
            double flow_dist = sqrt(
                weights[0] * pow((f1->total_bytes - f2->total_bytes), 2) +
                weights[1] * pow((f1->flow_duration - f2->flow_duration), 2) +
                weights[2] * pow((f1->avg_ira_time - f2->avg_ira_time), 2) +
                weights[3] * pow((f1->avg_pt_length - f2->avg_pt_length), 2));
            /*
            Do premennej flow_dist ulozime vzdialenost medzi dvomi flowmi vypocitanu
            podla vzorca:

            flow_dist = (w_x*((x1-x2)**2) + w_y*((y1-y2)**2) + ...)**(1/2)

            */

            if (flow_dist < min)
            {
                min = flow_dist; // v min je ulozena minimalna hodnota vzdialenosti medzi lubovolnimi flowmi
            }
        }
    }
    return min;
}

/*
    Funkcia merge_clusters zluci dva  konkretne clustre tak, ze prvky z druheho
    premiestni do prveho
*/
int merge_clusters(Cluster *c1, Cluster *c2)
{

    if (cluster_add(c1, c2->size) == 1)
    { // pridelenie pamati zlyhalo
        return 1;
    };

    for (int i = 0; i < c2->size; i++)
    {
        c1->clust[c1->size] = c2->clust[i];
        c1->size += 1;
    }
    cluster_free(c2); // uvolnenie presunuteho clustru z pamati

    return 0;
}

/*
    Funkcia join_clusters prejde vsetkimi dvojicami clusterov a v nich najde dva najblizsie flowy
*/
int join_clusters(int flow_count, Cluster *p_cluster[flow_count], double weights[WEIGHTS_COUNT])
{
    double min_dist = INFINITY;

    int min_i; // ulozenie indexov clusterov, medzi ktorimi je najmensia vzdialenost
    int min_j;

    for (int i = 0; i < flow_count; i++)
    {
        for (int j = i + 1; j < flow_count; j++)
        {

            // nebudeme porovnavat, ak jedne z clustrov je uz spracovany
            if (i == j || p_cluster[i]->size == 0 || p_cluster[j]->size == 0)
            {
                continue;
            }

            double act_dist = distance(p_cluster[i], p_cluster[j], weights);

            if (act_dist < min_dist)
            {
                // ulozenie indexov medzi najblizsimi clustrami a ich indexy
                min_i = i;
                min_j = j;
                min_dist = act_dist;
            }
        }
    }

    merge_clusters(p_cluster[min_i], p_cluster[min_j]); // premiestnenie obsahu jedneho clustra do druheho
    return 0;
}

// pomocna funkcia pre qsort flowov
int cmp_flows(const void *a, const void *b)
{
    Flow *f_a = (Flow *)a;
    Flow *f_b = (Flow *)b;
    return f_a->flow_id - f_b->flow_id; // zoradujeme podla flow_id
}

// pomocna funkcia pre qsort clusterov
int cmp_clust(const void *a, const void *b)
{
    Cluster *c_a = *(Cluster **)a;
    Cluster *c_b = *(Cluster **)b;

    // nasledujuca dvojica podmienok zabezpeci, aby system nespadol ked narazi na null pointer
    // ukazujuci na cluster a zaroven posunie dane null pointre na koniec zoznamu
    if (c_a == NULL)
    {
        return 1;
    }
    if (c_b == NULL)
    {
        return -1;
    }

    // kedze flowy v clusteroch su uz usporiadane, jednotlive clustre usporiadame podla
    // flow_id prveho flowu ([0])
    return c_a->clust[0].flow_id - c_b->clust[0].flow_id;
}

int result(int flow_count, Cluster *p_cluster[flow_count], int cluster_need)
{

    for (int i = 0; i < flow_count; i++)
    { // usporiada jednotlive flowy v clustroch
        if (p_cluster[i]->size == 0)
        {
            cluster_free(p_cluster[i]);
            p_cluster[i] = NULL;
            continue;
        }
        // usporiada flowy v kazdom clustri
        qsort(p_cluster[i]->clust, p_cluster[i]->size, sizeof(Flow), cmp_flows);
    }
    // usporiada clustre
    qsort(p_cluster, flow_count, sizeof(Cluster *), cmp_clust);

    // VYSTUP
    printf("Clusters: \n");
    for (int i = 0; i < cluster_need; i++)
    {
        printf("cluster %d:", i);
        for (int j = 0; j < p_cluster[i]->size; j++)
        {
            printf(" %d", p_cluster[i]->clust[j].flow_id);
        }
        printf("\n");
        cluster_free(p_cluster[i]);
    }

    return 0;
}

/*
    Funkcia make_clusters nacita vahy, s ktorymi budeme prihladat na parametre Flowow,
    následne riadi zlucovanie clusterov
*/
int make_clusters(int flow_count, Flow flows[], int argc, char *argv[])
{

    int cluster_need;

    // nacitanie váh zo standardneho vstupu
    double weights[WEIGHTS_COUNT];
    if (argc != STANDARD_INPUT_LENGTH)
    { // ak niesu zadane argumenty
        cluster_need = flow_count;
    }
    else
    {
        cluster_need = atoi(argv[2]);
        weights[0] = atof(argv[3]);
        weights[1] = atof(argv[4]);
        weights[2] = atof(argv[5]);
        weights[3] = atof(argv[6]);
    }

    // vytvorenie pola Clusterov a pole ukazatelov na ne
    Cluster clusters[flow_count];
    Cluster *p_clusters[flow_count];
    for (int i = 0; i < flow_count; i++)
    {
        p_clusters[i] = &clusters[i];
        cluster_init(p_clusters[i]);
        clusters[i].clust[0] = flows[i]; // do kazdeho clusteru ulozime jeden Flow
        clusters[i].size = 1;
    }

    for (int i = 0; i < (flow_count - cluster_need); i++)
    {
        join_clusters(flow_count, p_clusters, weights); // zlucenie dvoch clusterov do jedneho
    }

    result(flow_count, p_clusters, cluster_need); // vypisanie vysledkov
    return 0;
}

/*
    Funkcia read_lines nacita riadky reprezentujuce kazdy flow a informacie ulozi
    do zoznamu Flow-ov
*/
int read_lines(int flow_count, Flow flows[], FILE *file)
{
    for (int i = 0; i < flow_count; i++)
    {

        int packet_count;
        fscanf(file, "%d %*s %*s %d %d %d %lf", // v takejto podobe je text v subore data.txt
               &(flows[i].flow_id),
               &(flows[i].total_bytes),
               &(flows[i].flow_duration),
               &(packet_count),
               &(flows[i].avg_ira_time));
        flows[i].avg_pt_length = (flows[i].total_bytes / packet_count);

        // print_flow(flows[i]);
    }
    return 0;
}

/*
    Funkcia read_data nacita subor, a z neho pocet Flowov
*/
int read_data(char *data_file, int argc, char *argv[])
{
    FILE *file = fopen(data_file, "r");
    if (file == NULL)
    { // nepodarilo sa nacitat subor
        fprintf(stderr, "The file is not open");
        return 1;
    }
    int flow_count;
    fscanf(file, "count=%d", &flow_count); // pocet flowov prichádza na prvy riadok
                                           // vo formate count="pocet_riadkov"

    char ch;
    fscanf(file, "%c", &ch); // načítanie prázdneho znaku z konca riadka

    Flow flows[flow_count];
    read_lines(flow_count, flows, file);
    fclose(file);

    make_clusters(flow_count, flows, argc, argv);
    return 0;
}

/*
    Funkcia main nacita vstupy zo standardneho vstupu a rozdeli ulohy
*/
int main(int argc, char *argv[])
{
    if ((argc != 2) && (argc != 7))
    { // osetrenie nesprávneho vstupu
        fprintf(stderr, "Wrong input, input should be: FILE [N WB WT WD WS] or just FILE");
        return 1;
    }

    char *data_file = argv[1]; // nacitanie flowov zo suboru
    read_data(data_file, argc, argv);

    return 0;
}