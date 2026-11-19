#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graphe.h"
#include "hash.h"
// if ((float)(*hash)->size / (*hash)->capacity >= 0.75)  
// static void hash_resize(hash_t ** h); 
/*
 * is_NULL verifie si un pointeur est egale a NULL ou pas.
 * 
 * Il prend en argument :
 * ptr                  : un pointeur de type char.
 *
 * Si le poiteur est NULL is_NULL affiche "Error" et retourne 1
 * sinon il retourne simplement 0.
 */
int is_NULL (char *ptr)
{
    if (ptr == NULL)
    {
        fprintf(stderr,"\nError\n");
        return 1;
    }
    return 0;
}
// ----------------------------------------------------------------------------------
/*
 * hash_index - Calcule l'index ou on doit placer entry grace a sa cléé
 * index = la somme du produit de chaque caractere (valeur dans la table ASCI) et 
 * sa position de la chaine de caractere.
 * 
 * On utilise l'operation modulo pour faire tomber l'index dans le tableau.
 */
static unsigned int hash_index (char *key,unsigned int capacity)
{
    unsigned int index = 0;
    int size = strlen(key);
    for (int i = 0; i < size; i++)
        index += (i + 1) * (255 & key[i]);
    return index % capacity;
}

// ----------------------------------------------------------------------------------
/* 
 * correspondence_init - Alloue un tableau de pointeur (correspondence_t *) de la taille de la capaciter du 
 * table de hachage et les initialyse a null 
 * 
 * correspondence_init - retourne le tableau en cas de reussite de malloc et NULL sinon.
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
 * hash_create - Alloue une structure hash et l'initialise avec sa capacite une taille nulle et
 * un tableau créé par correspondence_init
 * 
 * hash_create - retourne l'adresse de la structure alloué en cas de reussite des allocations 
 * et NULL sinon.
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
 * hash_push - Ajoute une correspondence dans dans la table de hachage.
 * Elle prend en argument   :
 * hash                     : la table de hachage conserner,
 * new_correspondence       : la correspondence que l'on souhaiterai ajouter,
 * key                      : la clée assigne a la correspondence,
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au norme ou 
 * que la clée donner est deja assigner a une auter correspondence 
 * deja presente dans le tableau de hachage l'ajout et ne sera pas effectuer.
 * 
 * hash_push - Retourne 1 si l'ajout a etre effectuer et 0 sinon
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
 * hash_get_correspondence - Retourne la correspondense assigner a la clee donner en paramettre.
 * Ces paramettre sont :
 * hash : le tableau de hachage où on cherche la correspondense.
 * key  : la clee assigne a la correspondense rechercher.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme ou que
 * le tableau de hachage est vide la tentative de recherche ne sera pas effectuer et 
 * hash_get retourne directement NULL.
 * 
 * Si a la suit de la tentative de recherche l'element est trouve son adresse sera retourne
 * par hash_get_correspondence sinon hash_get retourne NULL;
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
 * destroy_nodes - Libere tout les node_t d'un correspondence.
 *
 * Il prend en argument :
 * correspondence       : la correspondence a qui on veut liberer les node_t.
 * 
 * destroy_nodes retourne 1 si la liberation a reussi et 0 sinon.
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
 * hash_delete_correspondence - Supprime une correspondence par une methode untilisant un double pointeur.
 * Ces paramettre sont  :
 * hash                 : le tableau de hachage ou on veut sipprimer la correspondence.
 * key                  : la clee assigne a la correspondence conserner par la suppression.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme ou que
 * le tableau de hachage est vide la tentative de suppression ne sera pas effectuer et 
 * hash_delete retourne directement 0.
 * 
 * hash_delete_correspondence - Retourne 1 si la suppression a ete effectuer et 0 sinon.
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
 * duplicate_correspondence - duplique un correspondence et retourne l'adresse de la copie dupliquer
 *
 * Il prend en argument :
 * correspondence       : l'adresse de la correspondence à dupliquer.
 * 
 * Si la duplication a correctement ete effectuer duplicate_correspondence retourne l'adresse 
 * de la copie, sinon elle retourne NULL.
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
 * hash_copy_correspondense - Place une liste chainer de correspondense dans une tableau de hachage
 * grace a la recurresivite.
 * Il prend en argument :
 * correspondence       : le correspondence actuel a placer.
 * hash                 : le tableau de hashage ou on doit placer la liste.
 * 
 * Si hash est null la tentative de placement ne s'effectuera pas.
 * 
 * hash_copy_correspondense - Retourne 1 si le placement a totalement ete effectuer et 0 sinon.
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
 * soft_destroy - libere toute le tableau de hachage ainsi que ses composantes et
 * saut les noeud (node_t).
 * 
 * Il prend comme argument  :
 * hash                     : l'adresse du tableau de hachage a liberer.
 * 
 * soft_destroy - Retourne 1 si la liberation a reussi et 0 sinon.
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
 * hash_resize - Cree une nouvelle table de hachage avec une capacity au moins
 * 02 foix superieur a la capacity du tableau precedent. 
 * Copie toutes les correspondanses stocké dans l'ancien tableau dans le nouveau 
 * 
 * Les arguments de hash_resize sont :
 * hast         : l'adresse du pointeur de l'ancien tableau de hachage.
 * capacity     : la capacité du nouveau tableau de hachage 
 *                (il doit etre au moins 02 foix a la capacite de l'ancien).
 * 
 * hash_resize - Retourne l'adresse du nouveau tableau si la creation du nouveau 
 * tableau a reussie et NULL sinon.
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
 * correspondence_destroy - libere iterativement une liste chainer de correspondence 
 * par un free, donc les correspondenses doit imperativement avoir ete cree par 
 * une fonction d'allocation (malloc(), realloc()...)
 * 
 * il prend comme argument  :
 * correspondense           : la correspondense actuel a libere.
 * 
 * correspondence_destroy retourne le nombre de correspondent qu'il a liberee.
 */
static unsigned int correspondence_destroy (correspondence_t *correspondense)
{
    unsigned int num_correspondense_deleted = 0;
    while (correspondense != NULL)
    {
        correspondence_t *tmp_correspondense = correspondense;
        correspondense = correspondense->next;
        destroy_nodes(tmp_correspondense);
        free(tmp_correspondense);
        num_correspondense_deleted++;
    }
    return num_correspondense_deleted;
}

// ----------------------------------------------------------------------------------

/*
 * hash_destroy - libere toute le tableau de hachage ainsi que ses composantes et
 * met le pointeur du tableau de hachage a NULL.
 * 
 * Il prend comme argument  :
 * hash                     : l'adresse du pointeur du tableau de hachage a liberer.
 * 
 * hash_destroy - Retourne 1 si la liberation a reussi (dans sa totalite) et 0 sinon.
 */
int hash_destroy (hash_t **hash)
{
    if (hash == NULL || *hash == NULL) return 0;
    unsigned int size_hash = (*hash)->size;
    hash_t *tmp = *hash;
    *hash = NULL;
    unsigned int num_of_all_correspondense_delete = 0;
    for (unsigned int i = 0; i < tmp->capacity; i++)
        if (tmp->tab_correspondence[i] != NULL)
            num_of_all_correspondense_delete +=
            correspondence_destroy(tmp->tab_correspondence[i]);
    free(tmp->tab_correspondence);    
    free(tmp);
    if (num_of_all_correspondense_delete == size_hash) return 1;   
    return 0;
}

// ----------------------------------------------------------------------------------

/*
 * correspondence_show - Montre les information contenue dans les correspondances contenue
 * par une liste chainer.
 * Il prend comme argument  :
 * correspondence           : la tete de la liste chainer.
 * capacity                 : la capacite de la table de hash.
 * 
 * correspondence_show - renvoie le nombre de correspondence dont il a afficher les information.
 */
static int correspondence_show (correspondence_t *correspondence, int capacity)
{
    unsigned int num_correspondense_showed = 0;
    while (correspondence != NULL)
    {
        printf("\n=======================================================\n");
        printf("Index dans le tableau de hash : %d.\n", hash_index(correspondence->key, capacity));
        printf("Key : %s, ", correspondence->key);
        printf("Index dans la vertex : %d.\n", correspondence->index);
        printf("=======================================================\n");
        num_correspondense_showed++;
        correspondence = correspondence->next;
    }
    return num_correspondense_showed;
}

// ----------------------------------------------------------------------------------

/*
 *  hash_show_correspondence - Montre tout les information stocké dans le tableau de hachage.
 *
 * Il prend comme argument  :
 * hash                     : l'adresse du tableau de hachage.
 * 
 * hash_show_correspondence - Retourne 1 si les information du tableau on ete afficher de leur totalite
 *              et 0 sinon.
 */
int hash_show_correspondence (hash_t *hash)
{
    if (hash == NULL) return 0;
    printf("size = %d, capacity = %d\n", hash->size, hash->capacity);
    unsigned int num_of_all_correspondense_showed = 0;
    for (unsigned int i = 0; i < hash->capacity; i++)
        if (hash->tab_correspondence[i] != NULL)
            num_of_all_correspondense_showed += correspondence_show(hash->tab_correspondence[i], hash->capacity);
    if (num_of_all_correspondense_showed == hash->size)
        return 1;
    return 0;            
}


