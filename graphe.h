#ifndef GRAPH_H
#define GRAPH_H
#define SIZE_KEY 30
typedef struct hash_t hash_t;
typedef struct correspondence_t correspondence_t;
// ---------------------------------------------------
/* Un sommet contient des information relatif a un etudiant et son index dans le tableau de sommet "vertex_t **vertex". */
typedef struct vertex_t
{
    char key[SIZE_KEY];
    char promotion[10];
    char num[10];
    char surname[50];
    char name[20];
} vertex_t;
// ---------------------------------------------------
/*
 * graph_t est la structure principale, elle contient :
 * graph_size            : le nombre de sommet dans le graphe,
 * graph_capacity        : le nombre de sommet que peut contenir le graphe,
 * correspondence_hash   : le tableau de hachage qui contient les adresse des 
 *                          structur de corespondence des sommet,
 * vertex                : le tableau contenant les differents sommets du graph,
 */
typedef struct graph_t
{
    unsigned int graph_size;
    unsigned int graph_capacity;
    hash_t *correspondence_hash;
    vertex_t **vertex;
} graph_t;

// ---------------------------------------------------
graph_t *init_graph (unsigned int capacity);
int push_vertex (graph_t *graphe, vertex_t *vertex, char **key_neighbors, int num_of_neigtbor);
int show_neighbors (correspondence_t *correspondence);
int delete_vertex (graph_t *graph, char *key);
int destroy_graph(graph_t **graphe);

#endif
