#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "hash.h"
#include "graph.h"

// -----------------------------------------------------------------------------------------------------------------------------
static graph_t *create_empty_graph ()
{
    graph_t *graph = malloc(sizeof(graph_t));
    if (is_NULL((char *)graph)) return NULL;
    graph->graph_capacity = 0;
    graph->graph_size = 0;
    graph->vertex = NULL;
    graph->correspondence_hash = NULL;
    return graph;
}
// -----------------------------------------------------------------------------------------------------------------------------
static vertex_t **create_empty_vertex (unsigned int capacity)
{
    vertex_t **vertex = malloc(sizeof(vertex_t *) * capacity);
    if (is_NULL((char *)vertex)) return NULL;
    for (unsigned int i = 0; i < capacity; i++)
        vertex[i] = NULL;
    return vertex;
}
// -----------------------------------------------------------------------------------------------------------------------------
/*
 * init_graph - creates and initializes a graph.
 * Uses create_empty_vertex and create_empty_graph.
 *
 * capacity : capacity of the graph to create (capacity > 0).
 *
 * Returns the address of the new graph, or NULL on failure.
 */
graph_t *init_graph (unsigned int capacity)
{
    if (capacity == 0) return NULL;
    graph_t *graph = create_empty_graph();
    if (graph == NULL) return NULL;
    graph->vertex = create_empty_vertex(capacity);
    if (is_NULL((char *)graph->vertex)) {free(graph); return NULL;}
    graph->correspondence_hash = hash_create(capacity);
    graph->graph_capacity = capacity;
    if (is_NULL((char *)graph->correspondence_hash)) {free(graph->vertex); free(graph); return NULL;}
    return graph;
}
// -----------------------------------------------------------------------------------------------------------------------------
/*
 * create_correspondence - allocates a correspondence and initializes its
 * pointers to NULL and its other fields according to the graph.
 *
 * graph : the graph concerned.
 * key   : the key of the correspondence.
 *
 * Returns NULL if an argument is invalid or the allocation fails,
 * otherwise the address of the new correspondence.
 */
static correspondence_t *create_correspondence (graph_t *graph, char *key)
{
    if (graph == NULL || key == NULL || strlen(key) >= SIZE_KEY) return NULL;
    correspondence_t *correspondence = malloc(sizeof(correspondence_t));
    if (is_NULL((char *)correspondence)) return NULL;
    correspondence->index = graph->graph_size;
    correspondence->next = NULL;
    correspondence->neighbor = NULL;
    strcpy(correspondence->key, key);
    return correspondence;
}
// -----------------------------------------------------------------------------------------------------------------------------
/*
 * push_on_liste_of_neighbor - pushes a neighbor, stack-like, onto the list
 * of a vertex's correspondence.
 *
 * correspondence : the correspondence receiving the neighbor.
 * vertex         : the neighbor to add.
 *
 * Returns 0 if an argument is invalid or the allocation fails, otherwise 1.
 */
static int push_on_liste_of_neighbor (correspondence_t *correspondence, vertex_t *vertex)
{
    if (correspondence == NULL || vertex == NULL) return 0;
    node_t *new_neighbor = malloc(sizeof(node_t));
    if (is_NULL((char *)new_neighbor)) return 0;
    new_neighbor->neighbor = vertex;
    new_neighbor->next = correspondence->neighbor;
    correspondence->neighbor = new_neighbor;
    return 1;    
}
// -----------------------------------------------------------------------------------------------------------------------------
/*
 * create_link - creates a symmetric link between a main vertex and another
 * vertex of the graph, using push_on_liste_of_neighbor.
 *
 * graph                : the graph concerned.
 * main_vertex          : the vertex associated with correspondence_1.
 * correspondence_1, 2  : the correspondences of the two vertices.
 *
 * Returns 0 on failure, otherwise 1.
 */
static int create_link (graph_t *graph, vertex_t *main_vertex, correspondence_t *correspondence_1, correspondence_t *correspondence_2)
{
    if (graph == NULL || correspondence_1 == NULL || main_vertex == NULL || correspondence_2 == NULL) return 0;
    vertex_t *vertex2 = graph->vertex[correspondence_2->index];
    if (!push_on_liste_of_neighbor(correspondence_1, vertex2) || 
        !push_on_liste_of_neighbor(correspondence_2, main_vertex)) return 0;
    return 1;    
}
// -----------------------------------------------------------------------------------------------------------------------------  
/*
 * create_all_links - creates symmetric links between a vertex and a list of
 * vertices of the same graph, whenever possible.
 *
 * graph               : the graph concerned.
 * main_vertex         : the main vertex.
 * main_correspondence : correspondence of the main vertex.
 * key_neighbors       : keys of the neighbor vertices.
 * num_of_neighbor     : number of neighbors.
 *
 * Returns -1 if an argument is invalid, or if the key array and the number
 * of neighbors are inconsistent. Otherwise returns the number of links created.
 */  
static int create_all_links (graph_t *graph,vertex_t *main_vertex, correspondence_t *main_correspondence, char **key_neighbors, int num_of_neighbor)
{
    if (graph == NULL || main_vertex == NULL || main_correspondence == NULL ||
         ((num_of_neighbor > 0 && key_neighbors == NULL) || (num_of_neighbor <= 0 && key_neighbors != NULL)) ) return -1;
    int num_of_link_create = 0;
    for (int i = 0; i < num_of_neighbor; i++)
    {
        correspondence_t *correspondence_of_neighbor = hash_get_correspondence(graph->correspondence_hash, key_neighbors[i]);
        num_of_link_create += create_link(graph, main_vertex, main_correspondence,correspondence_of_neighbor);
    }
    return num_of_link_create;
}

// ----------------------------------------------------------------------------------------------------------------------------- 

/*
 * multiple_insertion_of_one_key - checks whether a key appears more than once
 * in an array of keys.
 *
 * key_array  : array of keys.
 * num_of_key : number of keys in the array.
 *
 * Returns 1 if a key appears more than once.
 * Returns 0 otherwise, or if an argument is invalid.
 */
static int multiple_insertion_of_one_key (char **key_array, int num_of_key)
{
    if (key_array == NULL || num_of_key <= 0) return 0;
    for (int i = 0; i < num_of_key; i++)
        for (int j = i + 1; j < num_of_key; j++)
            if (!strcmp(key_array[i], key_array[j]))
                return 1;
    return 0;
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * key_of_main_vertex_is_on_neighbor_array - checks whether the main key is in
 * an array of other keys.
 *
 * main_key        : the main key.
 * key_neighbors   : array of keys.
 * num_of_neighbor : number of keys in the array.
 *
 * Returns 1 if main_key is in the array or if a slot of the array is NULL.
 * Returns 0 otherwise, or if an argument is invalid.
 */
static int key_of_main_vertex_is_on_neighbor_array (char *main_key, char **key_neighbors, int num_of_neighbor)
{
    if (main_key == NULL || key_neighbors == NULL || num_of_neighbor <= 0) return 0;
    for (int i = 0; i < num_of_neighbor; i++)
        if (key_neighbors[i] == NULL || !strcmp(main_key, key_neighbors[i]))
            return 1;
    return 0;
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * delete_node - frees one node (node_t) of a vertex's correspondence.
 *
 * correspondence : the correspondence owning the node.
 * key            : key of the neighbor whose link must be removed.
 *
 * Returns 1 if the node was freed, otherwise 0.
 */
static int delete_node (correspondence_t *correspondence, char *key)
{
    if (correspondence == NULL || key == NULL) return 0;
    node_t **node = &correspondence->neighbor;

    while (*node != NULL)
    {
        if (!strcmp((*node)->neighbor->key, key))
        {
            node_t *tmp = *node;
            *node = (*node)->next;
            free(tmp);
            return 1;
        };
        node = &(*node)->next;
    }
    return 0;
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * delete_parasite_node - removes the links between a main vertex and a set of
 * other vertices.
 *
 * hash     : hash table containing the correspondences.
 * main_key : key of the main vertex.
 * keys     : keys of the other vertices.
 * size_key : number of other vertices.
 *
 * Returns -1 if an argument is invalid, otherwise the number of nodes freed.
 */
static int delete_parasite_node (hash_t *hash, char *main_key, char **keys, int size_key)
{
    if (hash  == NULL || main_key == NULL || keys == NULL || size_key <= 0) return -1;
    int num_node_delete = 0;
    for (int i = 0; i < size_key; i++)
        num_node_delete += delete_node(hash_get_correspondence(hash, keys[i]), main_key);
    return num_node_delete;
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * push_vertex - adds a vertex to the graph and links it to other vertices.
 *
 * graph           : the graph receiving the vertex.
 * vertex          : the vertex to add.
 * key_neighbors   : keys of the neighbors of the new vertex.
 * num_of_neighbor : number of neighbors.
 *
 * push_vertex fails and returns 0 if:
 *      an argument is invalid or the graph is full,
 *      a neighbor is not in the graph,
 *      a neighbor is listed twice,
 *      the vertex lists itself as a neighbor,
 *      an allocation fails.
 * Returns 1 on success.
 *
 * The capacity of the graph is doubled when its size exceeds 0.75 times
 * its capacity.
 */ 
static int resize_graph (graph_t *graph, unsigned int capacity);
int push_vertex (graph_t *graph, vertex_t *vertex, char **key_neighbors, int num_of_neighbor)
{
    if (graph == NULL || graph->graph_size >= graph->graph_capacity || vertex == NULL || num_of_neighbor < 0) return 0;
    if (key_of_main_vertex_is_on_neighbor_array(vertex->key, key_neighbors, num_of_neighbor)) return 0;
    if (multiple_insertion_of_one_key(key_neighbors, num_of_neighbor)) return 0;
    correspondence_t *correspondence = create_correspondence(graph, vertex->key);
    if (correspondence == NULL) return 0;
    int is_not_correct = create_all_links(graph, vertex, correspondence, key_neighbors, num_of_neighbor) != num_of_neighbor || 
        !hash_push_correspondence(graph->correspondence_hash, correspondence, vertex->key);
    if (is_not_correct)
    {
        delete_parasite_node(graph->correspondence_hash, vertex->key, key_neighbors, num_of_neighbor);
        destroy_nodes(correspondence);
        free(correspondence);
        return 0;
    }
    graph->vertex[correspondence->index] = vertex;
    graph->graph_size++;    
    if (graph->graph_size > graph->graph_capacity * 0.75)
        resize_graph(graph, graph->graph_capacity * 2);
    return 1;    
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * show_neighbors - prints all the neighbors of a vertex.
 *
 * correspondence : correspondence of the vertex.
 *
 * Returns 0 if printing fails, otherwise 1.
 */
int show_neighbors (correspondence_t *correspondence)
{
    if (correspondence == NULL) return 0;
    node_t *node = correspondence->neighbor;
    printf("Key : %s", correspondence->key);
    printf("\n=======================================================\n");
    if (node == NULL)
        printf("Auchun Ami");
    else {
        printf("Ami : ");
        while (node != NULL)
        {
            printf("%s ", node->neighbor->key);
            node = node->next;
        }}
    printf("\n=======================================================\n");
    return 1;
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * delete_all_neighbors - removes all the links between a vertex and the other
 * vertices of the graph.
 *
 * graph : the graph concerned.
 * key   : key of the vertex.
 *
 * Returns 1 on success, otherwise 0.
 */
int delete_all_neighbors (graph_t *graph, char *key)
{
    if (graph == NULL || key == NULL) return 0;
    correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash, key);
    if (correspondence == NULL) return 0;
    node_t *node = correspondence->neighbor;
    while (node != NULL)
    {
        delete_node(hash_get_correspondence(graph->correspondence_hash, node->neighbor->key), key);
        node = node->next;
    }
    return 1;
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * delete_vertex - removes a vertex from the graph.
 *
 * graph : the graph concerned.
 * key   : key of the vertex to remove.
 *
 * Returns 1 on success, otherwise 0.
 */
int  delete_vertex (graph_t *graph, char *key)
{
    if (graph == NULL || key == NULL) return 0;
    if (!delete_all_neighbors(graph, key)) return 0;
    correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash, key);
    correspondence_t *correspondence_last_vertex = hash_get_correspondence(graph->correspondence_hash, graph->vertex[graph->graph_size - 1]->key);
    graph->vertex[correspondence->index] = graph->vertex[graph->graph_size - 1];
    correspondence_last_vertex->index = correspondence->index;
    graph->vertex[graph->graph_size - 1] = NULL;
    hash_delete_correspondence(graph->correspondence_hash, key);
    graph->graph_size--;
    return 1;
}
// -----------------------------------------------------------------------------------------------------------------------------
/*
 * resize_graph - increases the capacity of a graph.
 *
 * graph    : the graph to resize.
 * capacity : the new capacity (at least twice the old one).
 *
 * Returns 0 on failure and leaves the graph unchanged.
 * Returns 1 once the capacity has been increased.
 */ 
static int resize_graph (graph_t *graph, unsigned int capacity)
{
    if (graph == NULL || capacity < 2 * graph->graph_capacity) return 0;
    hash_t *new_correspondence_hash = hash_resize(graph->correspondence_hash, capacity);
    if (new_correspondence_hash == NULL) return 0;
    vertex_t **new_vertex = realloc(graph->vertex, sizeof(vertex_t *) * capacity);
    if (new_vertex == NULL) {soft_destroy(new_correspondence_hash); return 0;}
    for (unsigned int i = graph->graph_size; i < capacity; i++)
        new_vertex[i] = NULL;
    hash_t *tmp_hash = graph->correspondence_hash;
    graph->correspondence_hash = new_correspondence_hash;
    graph->vertex = new_vertex;
    graph->graph_capacity = capacity;
    soft_destroy(tmp_hash);
    return 1;
}
// -----------------------------------------------------------------------------------------------------------------------------
int destroy_graph(graph_t **graph)
{
    if (graph == NULL || *graph == NULL) return 0;
    graph_t *tmp = *graph;
    *graph = NULL;
    if (!hash_destroy(&tmp->correspondence_hash)) return 0;
    free(tmp->vertex);
    free(tmp);
    return 1;
}