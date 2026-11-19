#ifndef HASH_H
#define HASH_H
#include "graphe.h"
// --------------------------------------------
/* 
 * node_t sera utiliser dans des liste chainer.
 * chaque sommet aura une liste chainer qui contiendra lensemble de ses voisins.
 */
typedef struct node_t
{
    vertex_t *neighbor;
    struct node_t *next;
} node_t;
// --------------------------------------------
/*
 * Pour chaque sommet créé on lui attribuera une structure qui contiendra :
 * intdex    : son index dans le tableau de sommet "vertex_t **vertex",
 * key       : la cle du sommet,
 * neighbor  : un pointeur qui pointe vers la tete de la liste chainer associer a ce sommet,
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
struct correspondence_t;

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
