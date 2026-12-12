#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct
{
    int id;
    double b; // total_bytes
    double t; // flow_duration
    double d; // avg_interarrival_time
    double s; // avg packet size = total_bytes / packet_count
} Flow;

typedef struct
{
    int *ids;
    int size;
    int capacity;
} Cluster;

/* ---- Utility: cluster operations ---- */
void cluster_init(Cluster *c)
{
    c->size = 0;
    c->capacity = 4;
    c->ids = malloc(c->capacity * sizeof(int));
}

void cluster_add(Cluster *c, int id)
{
    if (c->size == c->capacity)
    {
        c->capacity *= 2;
        c->ids = realloc(c->ids, c->capacity * sizeof(int));
    }
    c->ids[c->size++] = id;
}

void cluster_free(Cluster *c)
{
    free(c->ids);
}

/* ---- Sort helpers ---- */
int cmp_int(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

int cmp_cluster(const void *a, const void *b)
{
    const Cluster *c1 = (const Cluster *)a;
    const Cluster *c2 = (const Cluster *)b;
    return (c1->ids[0] - c2->ids[0]);
}

/* ---- Distance between two flows ---- */
double flow_distance(const Flow *f1, const Flow *f2,
                     double wb, double wt, double wd, double ws)
{
    double db = f1->b - f2->b;
    double dt = f1->t - f2->t;
    double dd = f1->d - f2->d;
    double ds = f1->s - f2->s;

    return sqrt(wb * db * db + wt * dt * dt + wd * dd * dd + ws * ds * ds);
}

/* ---- Single linkage distance between clusters ---- */
double cluster_distance(const Cluster *c1, const Cluster *c2,
                        const Flow *flows,
                        double wb, double wt, double wd, double ws)
{
    double min = INFINITY;

    for (int i = 0; i < c1->size; i++)
    {
        for (int j = 0; j < c2->size; j++)
        {
            int id1 = c1->ids[i];
            int id2 = c2->ids[j];
            const Flow *f1 = &flows[id1];
            const Flow *f2 = &flows[id2];

            double dist = flow_distance(f1, f2, wb, wt, wd, ws);
            if (dist < min)
                min = dist;
        }
    }
    return min;
}

/* ---- Merge clusters ---- */
void merge_clusters(Cluster *a, Cluster *b)
{
    for (int i = 0; i < b->size; i++)
        cluster_add(a, b->ids[i]);
}

/* ---- MAIN ---- */
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: ./flows FILE [N WB WT WD WS]\n");
        return 1;
    }

    /* ---- Parse arguments ---- */
    int do_cluster = 0;
    int target_clusters = 0;
    double wb = 0, wt = 0, wd = 0, ws = 0;

    if (argc == 7)
    {
        do_cluster = 1;
        target_clusters = atoi(argv[2]);
        if (target_clusters <= 0)
        {
            fprintf(stderr, "N must be > 0\n");
            return 1;
        }

        wb = atof(argv[3]);
        wt = atof(argv[4]);
        wd = atof(argv[5]);
        ws = atof(argv[6]);
        if (wb < 0 || wt < 0 || wd < 0 || ws < 0)
        {
            fprintf(stderr, "Weights must be non-negative\n");
            return 1;
        }
    }

    /* ---- Read file ---- */
    FILE *f = fopen(argv[1], "r");
    if (!f)
    {
        perror("Failed to open file");
        return 1;
    }

    char line[256];
    int count = 0;

    if (!fgets(line, sizeof(line), f))
    {
        fprintf(stderr, "Invalid input file\n");
        return 1;
    }

    if (sscanf(line, "count=%d", &count) != 1 || count <= 0)
    {
        fprintf(stderr, "Invalid count line\n");
        return 1;
    }

    Flow *flows = calloc(count, sizeof(Flow));

    for (int i = 0; i < count; i++)
    {
        int id, total_bytes, packet_count;
        double flow_duration, avg_interarrival;
        char src_ip[32], dst_ip[32];

        if (!fgets(line, sizeof(line), f))
        {
            fprintf(stderr, "Unexpected EOF\n");
            return 1;
        }

        if (sscanf(line, "%d %31s %31s %d %lf %d %lf",
                   &id, src_ip, dst_ip,
                   &total_bytes, &flow_duration,
                   &packet_count, &avg_interarrival) != 7)
        {
            fprintf(stderr, "Invalid input format\n");
            return 1;
        }

        flows[i].id = id;
        flows[i].b = total_bytes;
        flows[i].t = flow_duration;
        flows[i].d = avg_interarrival;
        flows[i].s = packet_count > 0 ? ((double)total_bytes / packet_count) : 0;
    }
    fclose(f);

    /* Map flow ID -> index (0..count-1) */
    int *id_to_index = malloc(sizeof(int) * 1000000);
    for (int i = 0; i < count; i++)
    {
        id_to_index[flows[i].id] = i;
    }

    /* Initialize clusters: each flow = one cluster */
    Cluster *clusters = malloc(count * sizeof(Cluster));
    int cluster_count = count;

    for (int i = 0; i < count; i++)
    {
        cluster_init(&clusters[i]);
        cluster_add(&clusters[i], flows[i].id);
    }

    /* ---- No clustering requested: print single clusters ---- */
    if (!do_cluster)
    {
        printf("Clusters:\n");
        for (int i = 0; i < count; i++)
        {
            printf("cluster %d: %d\n", i, clusters[i].ids[0]);
        }
        for (int i = 0; i < count; i++)
            cluster_free(&clusters[i]);
        free(clusters);
        free(flows);
        free(id_to_index);
        return 0;
    }

    /* ---- Perform single linkage clustering ---- */
    while (cluster_count > target_clusters)
    {
        double best = INFINITY;
        int ai = -1, bi = -1;

        for (int i = 0; i < cluster_count; i++)
        {
            for (int j = i + 1; j < cluster_count; j++)
            {
                double dist = cluster_distance(
                    &clusters[i], &clusters[j], flows,
                    wb, wt, wd, ws);
                if (dist < best)
                {
                    best = dist;
                    ai = i;
                    bi = j;
                }
            }
        }

        merge_clusters(&clusters[ai], &clusters[bi]);

        cluster_free(&clusters[bi]);
        clusters[bi] = clusters[cluster_count - 1];
        cluster_count--;
    }

    /* ---- Sort cluster contents and clusters ---- */
    for (int i = 0; i < cluster_count; i++)
    {
        qsort(clusters[i].ids, clusters[i].size, sizeof(int), cmp_int);
    }
    qsort(clusters, cluster_count, sizeof(Cluster), cmp_cluster);

    /* ---- Print result ---- */
    printf("Clusters:\n");
    for (int i = 0; i < cluster_count; i++)
    {
        printf("cluster %d:", i);
        for (int j = 0; j < clusters[i].size; j++)
        {
            printf(" %d", clusters[i].ids[j]);
        }
        printf("\n");
    }

    /* ---- Cleanup ---- */
    for (int i = 0; i < cluster_count; i++)
        cluster_free(&clusters[i]);

    free(clusters);
    free(flows);
    free(id_to_index);

    return 0;
}
