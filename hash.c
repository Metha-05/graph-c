#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"
#include "hash.h"

/*
 * is_NULL - checks whether a pointer is NULL.
 *
 * ptr : a char pointer.
 *
 * Prints "Error" and returns 1 if ptr is NULL, otherwise returns 0.
 */
int is_NULL (char *ptr)
{
    if (ptr != NULL)
        return 0;
    fprintf(stderr,"\nError\n");
    return 1;
}
// ----------------------------------------------------------------------------------
/*
 * hash_index - computes the bucket index of a key: the sum of each character
 * value (ASCII) multiplied by its position in the string,
 * modulo the capacity of the table.
 */
static unsigned int hash_index (char *key, unsigned int capacity)
{
    unsigned int index = 0;
    int size = strlen(key);
    for (int i = 0; i < size; i++)
        index += (i + 1) * (255 & key[i]);
    return index % capacity;
}
// ----------------------------------------------------------------------------------
/*
 * correspondence_init - allocates an array of correspondence_t pointers of the
 * size of the table capacity and sets them to NULL.
 *
 * Returns the array, or NULL if malloc fails.
 */
static correspondence_t **correspondence_init (unsigned int capacity)
{
    correspondence_t **tab = malloc(sizeof(correspondence_t *) * capacity);
    if (is_NULL((char *)tab)) return NULL;
    for (unsigned int i = 0; i < capacity; i++)
        tab[i] = NULL;
    return tab;
}
// ----------------------------------------------------------------------------------
/*
 * hash_create - allocates and initializes a hash table with the given capacity,
 * a size of zero and an array built by correspondence_init.
 *
 * Returns the address of the table, or NULL if an allocation fails.
 */
hash_t *hash_create (unsigned int capacity)
{
    hash_t *new_hash_tab = malloc(sizeof(hash_t));
    if (is_NULL((char *)new_hash_tab)) return NULL;
    new_hash_tab->capacity = capacity;
    new_hash_tab->size = 0;
    new_hash_tab->tab_correspondence = correspondence_init(new_hash_tab->capacity);
    if (is_NULL((char *)new_hash_tab->tab_correspondence)){free(new_hash_tab); return NULL;}
    return new_hash_tab;
}
 
// ----------------------------------------------------------------------------------
/*
 * hash_push_correspondence - adds a correspondence to the hash table.
 *
 * hash               : the hash table.
 * new_correspondence : the correspondence to add.
 * key                : its key.
 *
 * Nothing is added if an argument is invalid or if the key is already
 * in the table. Returns 1 on success, otherwise 0.
 */
int hash_push_correspondence (hash_t *hash,correspondence_t *new_correspondence,char *key)
{
    if (hash == NULL || new_correspondence == NULL || key == NULL)  return 0;
    if (hash_get_correspondence(hash, key) != NULL) return 0;
    if (strlen(key) >= SIZE_KEY) return 0;
    int index = hash_index(key, hash->capacity);
    new_correspondence->next = hash->tab_correspondence[index];
    hash->tab_correspondence[index] = new_correspondence;
    hash->size++;
    return 1;
}

// ----------------------------------------------------------------------------------
/*
 * hash_get_correspondence - finds the correspondence associated with a key.
 *
 * hash : the hash table to search.
 * key  : the key to look for.
 *
 * Returns the address of the correspondence if found. Returns NULL if it is
 * not found, if an argument is invalid or if the table is empty.
 */
correspondence_t *hash_get_correspondence (hash_t *hash, char *key)
{
    if (hash == NULL || hash->size == 0 || key == NULL) return NULL;
    if (strlen(key) >= SIZE_KEY) return NULL;
    int index = hash_index(key, hash->capacity);
    correspondence_t *correspondence = hash->tab_correspondence[index];
    while (correspondence != NULL)
    {
        if (strcmp(correspondence->key,key) == 0)
            return correspondence;
        correspondence = correspondence->next;
    }
    return NULL;
}
     
// ----------------------------------------------------------------------------------
/*
 * destroy_nodes - frees all the nodes (node_t) of a correspondence.
 *
 * correspondence : the correspondence whose nodes are freed.
 *
 * Returns 1 on success, otherwise 0.
 */
int destroy_nodes (correspondence_t *correspondence)
{
    if (correspondence == NULL) return 0;
    node_t *node = correspondence->neighbor;
    while (node != NULL)
    {
        node_t *tmp = node;
        node = node->next;
        free(tmp);
    }
    return 1;
}
// ----------------------------------------------------------------------------------
/*
 * hash_delete_correspondence - removes a correspondence, using a double pointer.
 *
 * hash : the hash table.
 * key  : key of the correspondence to remove.
 *
 * Returns 1 if it was removed. Returns 0 otherwise, or if an argument is
 * invalid or the table is empty.
 */
int hash_delete_correspondence (hash_t *hash, char *key)
{
    if (hash == NULL || hash->size == 0 || key == NULL) return 0;
    if (strlen(key) >= SIZE_KEY) return 0;
    int index = hash_index(key, hash->capacity);
    correspondence_t **correspondence = &hash->tab_correspondence[index];
    while (*correspondence != NULL)
    {
        if (!strcmp((*correspondence)->key, key))
        {
            correspondence_t *tmp = (*correspondence);
            *correspondence = (*correspondence)->next;
            destroy_nodes(tmp);
            free(tmp);
            hash->size--;
            return 1;
        }
        correspondence = &(*correspondence)->next;
    }
    return 0;
}

// ----------------------------------------------------------------------------------
/*
 * duplicate_correspondence - duplicates a correspondence.
 *
 * correspondence : the correspondence to duplicate.
 *
 * Returns the address of the copy, or NULL on failure.
 */
static correspondence_t *duplicate_correspondence (correspondence_t *correspondence)
{
    if (correspondence == NULL) return NULL;
    correspondence_t *new_correspondence = malloc(sizeof(correspondence_t));
    if (is_NULL((char *)new_correspondence)) return NULL;
    new_correspondence->index = correspondence->index;
    new_correspondence->neighbor = correspondence->neighbor;
    strcpy(new_correspondence->key, correspondence->key);
    return new_correspondence;
}
// ----------------------------------------------------------------------------------

/*
 * hash_copy_entry - recursively inserts a linked list of correspondences
 * into a hash table.
 *
 * correspondence : the current correspondence.
 * hash           : the destination table.
 *
 * Returns 1 if the whole list was inserted, otherwise 0.
 */
static int hash_copy_entry (correspondence_t *correspondence, hash_t *hash)
{
    if(hash == NULL) return 0;
    if (correspondence == NULL) return 1;
    correspondence_t *next = correspondence->next;
    if (!hash_push_correspondence(hash, duplicate_correspondence(correspondence), correspondence->key)) return 0;
    return hash_copy_entry(next, hash);
}

// ----------------------------------------------------------------------------------
/*
 * soft_destroy - frees the hash table and its content,
 * but keeps the nodes (node_t).
 *
 * hash : the table to free.
 *
 * Returns 1 on success, otherwise 0.
 */

int soft_destroy (hash_t *hash)
{
    if (hash == NULL) return 0;
    for (unsigned int i = 0; i < hash->capacity; i++)
    {
        correspondence_t *correspondence = hash->tab_correspondence[i];
        while (correspondence != NULL)
        {
            correspondence_t *tmp = correspondence;
            correspondence = correspondence->next;
            free(tmp);
        }
    }
    free(hash->tab_correspondence);
    free(hash);
    return 1;
}
// ----------------------------------------------------------------------------------
/*
 * hash_resize - creates a new hash table whose capacity is at least twice the
 * previous one and copies all the correspondences into it.
 *
 * hash     : the old table.
 * capacity : capacity of the new table.
 *
 * Returns the address of the new table, or NULL on failure.
 */
hash_t *hash_resize (hash_t *hash, unsigned int capacity)
{
    if (capacity < 2 * hash->capacity) return NULL;
    hash_t *new_hash = hash_create(capacity);
    if (new_hash == NULL) return NULL;
    int copy_is_correct = 1;
    for (unsigned int i = 0; i < hash->capacity; i++)
        copy_is_correct = 
        copy_is_correct && hash_copy_entry(hash->tab_correspondence[i], new_hash);
    if (copy_is_correct)
        return new_hash;
    soft_destroy(new_hash);
    return NULL;
}

// ----------------------------------------------------------------------------------

/*
 * correspondence_destroy - iteratively frees a linked list of correspondences.
 * They must have been created by an allocation function (malloc, realloc...).
 *
 * correspondence : head of the list.
 *
 * Returns the number of correspondences freed.
 */
static unsigned int correspondence_destroy (correspondence_t *correspondence)
{
    unsigned int num_correspondence_deleted = 0;
    while (correspondence != NULL)
    {
        correspondence_t *tmp_correspondence = correspondence;
        correspondence = correspondence->next;
        destroy_nodes(tmp_correspondence);
        free(tmp_correspondence);
        num_correspondence_deleted++;
    }
    return num_correspondence_deleted;
}

// ----------------------------------------------------------------------------------

/*
 * hash_destroy - frees the hash table and its content, and sets the pointer
 * to the table to NULL.
 *
 * hash : address of the table pointer.
 *
 * Returns 1 if everything was freed, otherwise 0.
 */
int hash_destroy (hash_t **hash)
{
    if (hash == NULL || *hash == NULL) return 0;
    unsigned int size_hash = (*hash)->size;
    hash_t *tmp = *hash;
    *hash = NULL;
    unsigned int num_of_all_correspondence_delete = 0;
    for (unsigned int i = 0; i < tmp->capacity; i++)
        if (tmp->tab_correspondence[i] != NULL)
            num_of_all_correspondence_delete +=
            correspondence_destroy(tmp->tab_correspondence[i]);
    free(tmp->tab_correspondence);    
    free(tmp);
    if (num_of_all_correspondence_delete == size_hash) return 1;   
    return 0;
}

// ----------------------------------------------------------------------------------

/*
 * correspondence_show - prints the information of the correspondences of a
 * linked list.
 *
 * correspondence : head of the list.
 * capacity       : capacity of the hash table.
 *
 * Returns the number of correspondences printed.
 */
static int correspondence_show (correspondence_t *correspondence, int capacity)
{
    unsigned int num_correspondence_showed = 0;
    while (correspondence != NULL)
    {
        printf("\n=======================================================\n");
        printf("Index dans le tableau de hash : %d.\n", hash_index(correspondence->key, capacity));
        printf("Key : %s, ", correspondence->key);
        printf("Index dans la vertex : %d.\n", correspondence->index);
        printf("=======================================================\n");
        num_correspondence_showed++;
        correspondence = correspondence->next;
    }
    return num_correspondence_showed;
}

// ----------------------------------------------------------------------------------

/*
 * hash_show_correspondence - prints everything stored in the hash table.
 *
 * hash : the hash table.
 *
 * Returns 1 if all the entries were printed, otherwise 0.
 */
int hash_show_correspondence (hash_t *hash)
{
    if (hash == NULL) return 0;
    printf("size = %d, capacity = %d\n", hash->size, hash->capacity);
    unsigned int num_of_all_correspondence_showed = 0;
    for (unsigned int i = 0; i < hash->capacity; i++)
        if (hash->tab_correspondence[i] != NULL)
            num_of_all_correspondence_showed += correspondence_show(hash->tab_correspondence[i], hash->capacity);
    if (num_of_all_correspondence_showed == hash->size)
        return 1;
    return 0;            
}