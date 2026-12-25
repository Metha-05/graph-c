#ifndef GRAPH_H
#define GRAPH_H
#define SIZE_KEY 30
typedef struct hash_t hash_t;
typedef struct correspondence_t correspondence_t;
// ---------------------------------------------------
/* A vertex holds information about a student. */
typedef struct
{
    char key[SIZE_KEY];
    char promotion[10];
    char num[10];
    char surname[50];
    char name[20];
} vertex_t;
// ---------------------------------------------------
/*
 * graph_t is the main structure. It contains:
 * graph_size          : number of vertices in the graph,
 * graph_capacity      : number of vertices the graph can hold,
 * correspondence_hash : hash table storing the correspondence of each vertex,
 * vertex              : array of the vertices of the graph.
 */
typedef struct
{
    unsigned int graph_size;
    unsigned int graph_capacity;
    hash_t *correspondence_hash;
    vertex_t **vertex;
} graph_t;

// ---------------------------------------------------
graph_t *init_graph (unsigned int capacity);
int push_vertex (graph_t *graph, vertex_t *vertex, char **key_neighbors, int num_of_neigtbor);
int show_neighbors (correspondence_t *correspondence);
int delete_vertex (graph_t *graph, char *key);
int destroy_graph(graph_t **graph);

#endif
