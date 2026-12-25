#ifndef HASH_H
#define HASH_H
#include "graph.h"
// --------------------------------------------
/*
 * node_t is used in linked lists.
 * Each vertex has a linked list containing all its neighbors.
 */
typedef struct node_t
{
    vertex_t *neighbor;
    struct node_t *next;
} node_t;
// --------------------------------------------
/*
 * Each vertex is given a correspondence structure containing:
 * index    : its index in the array "vertex_t **vertex",
 * key      : the key of the vertex,
 * neighbor : head of the neighbor list of this vertex,
 * next     : next correspondence in the same hash bucket.
 */
typedef struct correspondence_t
{
    unsigned int index;
    char key[SIZE_KEY];
    node_t *neighbor;
    struct correspondence_t *next;
} correspondence_t;
// --------------------------------------------
/*
 * The table itself. Internal layout: use the functions below instead of
 * reading or writing the fields, except size and capacity (read only).
 *   tab      : array of 'capacity' bucket heads
 *   size     : number of entries currently stored
 *   capacity : number of buckets
 */
typedef struct hash_t
{
    struct correspondence_t **tab_correspondence;
    unsigned int size;
    unsigned int capacity;
} hash_t;

// --------------------------------------------
hash_t *hash_create (unsigned int capacity);
int hash_push_correspondence (hash_t *hash,correspondence_t *new_correspondence_t,char *key);
correspondence_t *hash_get_correspondence (hash_t *hash, char *key);
int hash_delete_correspondence (hash_t *hash, char *key);
int hash_show_correspondence (hash_t *hash);
int hash_destroy (hash_t **hash);
int is_NULL(char *ptr);
hash_t *hash_resize (hash_t *hash, unsigned int capacity);
int destroy_nodes (correspondence_t *correspondence);
int soft_destroy (hash_t *hash);
// --------------------------------------------
#endif
