/*
Musím vytvorit:
- funkcie na dynamicé ovládanie clusterov (init, add, uvolnit)   OK
- premiestniť flowy do clusterov    OK
- funkcia na zlučovanie clusterov
- funkcia na usporiadanie
- výpis
*/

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
    int cluster_number;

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
    Funkcia print_flow vypíše jeden prvok struktury Flow
*/
void print_flow(Flow flow)
{
    printf("%d %d %d %lf %lf %d\n", flow.flow_id, flow.total_bytes,
           flow.flow_duration, flow.avg_ira_time, flow.avg_pt_length, flow.cluster_number);
}

int cluster_init(Cluster *c)
{
    c->clust = malloc(sizeof(Flow));
    if (c->clust == NULL)
    {
        fprintf(stderr, "FTW i dont have memory");
        return 1;
    }
    c->size = 0;
    c->capacity = 1;
    return 0;
}
int cluster_add(Cluster *c, int count)
{
    c->clust = realloc(c->clust, (c->capacity + count) * sizeof(Flow));
    if (c->clust == NULL)
    {
        fprintf(stderr, "FTW i dont have memory");
        return 1;
    }
    c->capacity += count;
    return 0;
}
void cluster_free(Cluster *c)
{
    free(c->clust);
    c->size = 0;
    c->capacity = 0;
}

double distance(Cluster *c1, Cluster *c2, double weights[WEIGHTS_COUNT])
{

    printf("Porovnavam clustre: \n");
    print_flow(c1->clust[0]);
    print_flow(c2->clust[0]);

    double min = INFINITY;
    for (int i = 0; i < c1->size; i++)
    {
        for (int j = 0; j < c2->size; j++)
        {
            Flow *f1 = &(c1->clust[i]);
            Flow *f2 = &(c2->clust[j]);
            double flow_dist = sqrt(
                weights[0] * pow((f1->total_bytes - f2->total_bytes), 2) +
                weights[1] * pow((f1->flow_duration - f2->flow_duration), 2) +
                weights[2] * pow((f1->avg_ira_time - f2->avg_ira_time), 2) +
                weights[3] * pow((f1->avg_pt_length - f2->avg_pt_length), 2));
            printf("flow_dist = %lf\n", flow_dist);
            printf("\n");
            if (flow_dist < min)
            {
                min = flow_dist;
            }
        }
    }
    return min;
}

int join_clusters(int flow_count, Cluster *p_cluster[flow_count], double weights[WEIGHTS_COUNT])
{
    double min_dist = INFINITY;
    int min_i;
    int min_j;
    for (int i = 0; i < flow_count; i++)
    {
        for (int j = i + 1; j < flow_count; j++)
        {
            if (i == j)
            {
                continue;
            }
            double act_dist = distance(p_cluster[i], p_cluster[j], weights);
            if (act_dist < min_dist)
            {
                min_i = i;
                min_j = j;
                min_dist = act_dist;
            }
        }
    }
    printf("       SMALLEST DIST = %lf between %d and %d \n", min_dist, min_i, min_j);
    merge_clusters(p_cluster[min_i], p_cluster[min_j]);
    return 0;
}

int make_clusters(int flow_count, Flow flows[], int argc, char *argv[])
{
    int cluster_need;
    double weights[WEIGHTS_COUNT];
    if (argc != STANDARD_INPUT_LENGTH)
    {
        cluster_need = flow_count;
    }
    else
    {
        cluster_need = atof(argv[2]);
        weights[0] = atof(argv[3]);
        weights[1] = atof(argv[4]);
        weights[2] = atof(argv[5]);
        weights[3] = atof(argv[6]);
    }

    Cluster clusters[flow_count];
    Cluster *p_clusters[flow_count];
    for (int i = 0; i < flow_count; i++)
    {
        p_clusters[i] = &clusters[i];
        cluster_init(p_clusters[i]);
        clusters[i].clust[0] = flows[i];
        clusters[i].size = 1;
    }

    //////////////////////////////////////////////////
    for (int i = 0; i < flow_count; i++)
    {
        printf("Cluster %d: clust = ", i);
        print_flow(p_clusters[i]->clust[0]);
        printf("   size = %d\n", p_clusters[i]->size);
        printf("   capacity = %d\n", p_clusters[i]->capacity);
    }
    for (int i = 0; i < (flow_count - cluster_need); i++)
    {
        join_clusters(flow_count, p_clusters, weights);
    }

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
        fscanf(file, "%d %*s %*s %d %d %d %lf",
               &(flows[i].flow_id),
               &(flows[i].total_bytes),
               &(flows[i].flow_duration),
               &(packet_count),
               &(flows[i].avg_ira_time));
        flows[i].avg_pt_length = (flows[i].total_bytes / packet_count);
        flows[i].cluster_number = -1;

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
        fprintf(stderr, "Wrong input, input should be: FILE [N WB WT WD WS] or FILE");
        return 1;
    }

    char *data_file = argv[1]; // nacitanie flowov zo suboru
    read_data(data_file, argc, argv);

    return 0;
}