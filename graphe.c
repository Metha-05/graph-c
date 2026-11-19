#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "hash.h"
#include "graphe.h"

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
 * init_graph - cree et initialise un graphe.
 * Utilise vertex_create et create_empty_graphe.
 * 
 * Il prend comme argument  :
 * capacity                 : la capacite du graphe a cree (capacity > 0).
 * 
 * init_graphe - retourne l'adresse du graphe cree en cas de reussit et NULL sinon.
 */
graph_t *init_graph (unsigned int capacity)
{
    if (capacity == 0) return NULL;
    graph_t *graph = create_empty_graph();
    if (graph == NULL) return NULL;
    graph->vertex = create_empty_vertex(capacity);
    if (is_NULL((char *)graph->vertex)) {free(graph) ;return NULL;}
    graph->correspondence_hash = hash_create(capacity);
    graph->graph_capacity = capacity;
    if (is_NULL((char *)graph->correspondence_hash)) {free(graph->vertex); free(graph); return NULL;}
    return graph;
}
// -----------------------------------------------------------------------------------------------------------------------------
/*
 * create_correspondence - Alloue une correspondence dns la memoir et 
 * initialise ces pointeur a NULL et les autre champ selon les modalites du
 * graphe
 * 
 * il prend comme argument  :
 * graphe                   : l'adresse du graphe conserner.
 * key                      : la clee associer a une correspondence.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme ou que 
 * la tentative d'allocation echoue create_correspondence retourne directement NULL.
 * Sinon create_correspondence retourne l'adresse le la correspondense allouer.
 */
static correspondence_t *create_correspondence (graph_t *graphe, char *key)
{
    if (graphe == NULL || key == NULL || strlen(key) >= SIZE_KEY) return NULL;
    correspondence_t *correspondence = malloc(sizeof(correspondence_t));
    if (is_NULL((char *)correspondence)) return NULL;
    correspondence->index = graphe->graph_size;
    correspondence->next = NULL;
    correspondence->neighbor = NULL;
    strcpy(correspondence->key, key);
    return correspondence;
}
// -----------------------------------------------------------------------------------------------------------------------------
/*
 * push_on_liste_of_neighbor - Ajout a la maniere d'une pile un voisin a la liste 
 * correspondence d'un vertext.
 * 
 * Il prend comme argument  :
 * correspondence           : l'adresse de la correspondence qui subie l'ajout.
 * vertex                   : l'adresse du voisin a ajouter.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme
 * push_on_liste_of_neighbor retourne directement 0.
 * Sinon push_on_liste_of_neighbor retourne 1.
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
 * create_link - Cree un lien symetrique entre un sommet principal et un autre sommet 
 * d'un graphe grace a push_on_liste_of_neighbor.
 * Il prend comme argument  :
 * graphe                   : l'adresse du graphe conserner.
 * main_vertex              : la sommet associe à la correspondence_1
 * correspondence_1 et 2    : les adresses de correspondences des 02 sommets conserner.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme
 * create_link retourne directement 0, sinon create_link retourne 1.
 */
static int create_link (graph_t *graphe, vertex_t *main_vertex, correspondence_t *correspondence_1, correspondence_t *correspondence_2)
{
    if (graphe == NULL || correspondence_1 == NULL || main_vertex == NULL || correspondence_2 == NULL) return 0;
    vertex_t *vertex2 = graphe->vertex[correspondence_2->index];
    if (!push_on_liste_of_neighbor(correspondence_1, vertex2) || 
        !push_on_liste_of_neighbor(correspondence_2, main_vertex)) return 0;
    return 1;    
}
// -----------------------------------------------------------------------------------------------------------------------------  
/*
 * create_all_links - cree un lien symetrique entre une sommet et une liste de sommets
 * tous dans le meme graphe.
 * create_all_links ne cree des liens avec le sommet pincipal que si possible.
 * 
 * Il prend comme argument  :
 * graphe                   : l'adresse du graphe conserner.
 * vertex                   : l'adresse du sommet principal.
 * main_correspondence      : la correspondence du sommet principal.
 * key_neighbors            : les clees des sommets voisins.
 * num_of_neighbor          : le nombre de voisin.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme 
 * ou que on ai un ensemble de cles vide qui a un cardinal different de 0 
 * ou un ensemble de cles non vide qui a un cardinal egal 0 alors 
 * create_all_links retourne directement -1,
 * sinon create_all_links retourne le nombre de lien cree.
 */  
static int create_all_links (graph_t *graphe,vertex_t *main_vertex, correspondence_t *main_correspondence, char **key_neighbors, int num_of_neighbor)
{
    if (graphe == NULL || main_vertex == NULL || main_correspondence == NULL ||
         ((num_of_neighbor > 0 && key_neighbors == NULL) || (num_of_neighbor <= 0 && key_neighbors != NULL)) ) return -1;
    int num_of_link_create = 0;
    for (int i = 0; i < num_of_neighbor; i++)
    {
        correspondence_t *correspondence_of_neighbor = hash_get_correspondence(graphe->correspondence_hash, key_neighbors[i]);
        num_of_link_create += create_link(graphe, main_vertex, main_correspondence,correspondence_of_neighbor);
    }
    return num_of_link_create;
}

// ----------------------------------------------------------------------------------------------------------------------------- 

/*
 * multiple_insertion_of_one_key - Verifie si une clee est present plus d'une fois dans
 * une tableau de clee.
 * 
 * Il prend comme argument  :
 * key_array                : le tableau de clee.
 * num_of_key               : le nombre de clee dans le tableau.
 * 
 * Si l'un des argument siter ci-dessus ne correspond pas au norme alors 
 * multiple_insertion_of_one_key retourne directement 0.
 * 
 * Si une clee est present plus d'une fois dans une tableau alors 
 * multiple_insertion_of_one_key retourne 1 sinon, il retourne 0.
 */
int multiple_insertion_of_one_key (char **key_array, int num_of_key)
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
 * key_of_main_vertex_is_on_neighbor_array - verifie si une clee principal est present 
 * dans un tableau d'autre clee
 *
 * il prend en argument :
 * main_key             : la clee principal.
 * key_nieghbors        : le tableau de clee.
 * num_of_neighbor      : nombre de clee dans le tableau.
 * 
 * Si l'un des argument siter ci-dessus ne correspond pas au norme alors 
 * key_of_main_vertex_is_on_neighbor_array retourne directement 0.
 * 
 * Si main_key est present dans le tableau alors key_of_main_vertex_is_on_neighbor_array
 * retourne 1 sinon, il retourne 0.
 */
int key_of_main_vertex_is_on_neighbor_array (char *main_key, char **key_neighbors, int num_of_neighbor)
{
    if (main_key == NULL || key_neighbors == NULL || num_of_neighbor <= 0) return 0;
    for (int i = 0; i < num_of_neighbor; i++)
        if (!strcmp(main_key, key_neighbors[i]))
            return 1;
    return 0;
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * delete_node - Libere un noeud (node_t) d'une correspondence assigner a un sommet.
 * 
 * Il prend comme argument  :
 * correspondence           : l'adresse du correspondant possedant le noeud sibler.
 * key                      : la key du sommet voisin dont on souette supprimer le lien.
 *
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme delete_node
 * retourne 0.
 * Si la liberation a ete effectue delete_node retourne 1, sinon 0;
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
 * delete_parasite_node - Efface le lien entre un sommet pricipal et un ensemble de 
 * sommet auxiliere.
 * il prend comme argument  :
 * hash                     : l'adresse du tableau de hachage contenant les 
 *                                 correspondence assigner au different sommet.
 * main_key                 : la cle du sommet pricipal.
 * keys                     : les cles des sommet auxiliere.
 * size_key                 : le numbre de sommet auxiliere.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme
 * delete_parasite_node retourne -1.
 * Si la liberation a ete effectue delete_parasite_node retourne 
 * le nombre de noeud liberer.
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
 * push_vertex - Ajoute un sommet dans le graphe et cree des lien entre les autre
 * sommets de ce graphe et le sommet ajouter grace des fonctions secondaire.
 * 
 * il pend comme argument   :
 * graphe                   : l'adresse du graphe conserner par l'ajoue.
 * vertex                   : l'adresse du sommet à ajouter.
 * key_neighbors            : les cles assigne au voisin du sommet ajouter.
 * num_of_neighbor          : le nombre de voisin du sommet ajouter.
 * 
 * push_vertex echoue si :
 *      L'un de ces elements siter ci-dessus ne correspond au pas norme,
 *      Un des voisin du sommet n'est pas dans le graphe,
 *      Un des voisin est siter deux foix,
 *      Le sommet a comme voisin lui meme,
 * Dans c'est cas push_vertex retourne 0.
 * Si l'ajoute reusie push_vertex retourne 1.
 * 
 * push_vertex double la capacite du graphe quand taille du grape
 * est superieur a 0.75 fois sa capacite.
 */ 
static int resize_graph (graph_t *graph, unsigned int capacity);
int push_vertex (graph_t *graphe, vertex_t *vertex, char **key_neighbors, int num_of_neighbor)
{
    if (graphe == NULL || graphe->graph_size >= graphe->graph_capacity || vertex == NULL || num_of_neighbor < 0) return 0;
    if (multiple_insertion_of_one_key(key_neighbors, num_of_neighbor)) return 0;
    if (key_of_main_vertex_is_on_neighbor_array(vertex->key, key_neighbors, num_of_neighbor)) return 0;
    correspondence_t *correspondence = create_correspondence(graphe, vertex->key);
    if (correspondence == NULL) return 0;
    int is_not_correct = create_all_links(graphe, vertex, correspondence, key_neighbors, num_of_neighbor) != num_of_neighbor || 
        !hash_push_correspondence(graphe->correspondence_hash, correspondence, vertex->key);
    if (is_not_correct)
    {
        delete_parasite_node(graphe->correspondence_hash, vertex->key, key_neighbors, num_of_neighbor);
        destroy_nodes(correspondence);
        free(correspondence);
        return 0;
    }
    graphe->vertex[correspondence->index] = vertex;
    graphe->graph_size++;    
    if (graphe->graph_size > graphe->graph_capacity * 0.75)
        resize_graph(graphe, graphe->graph_capacity * 2);
    return 1;    
}
// ----------------------------------------------------------------------------------------------------------------------------- 
/*
 * show_neighbors - Affiche tout les voisins d'un sommet.
 *
 * Il prend en argument :
 * correspondence       : la correspondence assigner au sommet dont on
 *                          souette afficher les voisins.
 * 
 * Si la tentative d'affichage echoue show_neighbors retourne 0,
 * sinon 1.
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
 * delete_all_neighbors - Supprime tout les lien qu'avait un sommet avec les 
 *                      autres sommets d'un graphe.
 * 
 * Il prend comme argument  :
 * graph                : l'adresse du graphe conserner.
 * key                  : la cle du sommet conserner.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme
 * delete_parasite_node retourne 0.
 * 
 * Si la suppression reussie delete_all_neighbors retourne 1, sinon 0.
 */
static int delete_all_neighbors (graph_t *graph, char *key)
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
 * delete_vertex - Supprime un sommet d'un graphe et tout les lien qu'avait
 *                      ce sommet avec les autres sommets d'un graphe.
 * 
 * Il prend en argument :
 * graph                : l'adresse du graphe dont on veut supprimer un sommet.
 * key                  : la cle du sommet à supprimer.
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme
 * delete_parasite_node retourne 0.
 * 
 * Si la suppression reussie delete_vertex retourne 1, sinon 0.
 */
int delete_vertex (graph_t *graph, char *key)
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

// -----------------------------------------------------------------------------------------------------------------------------
/*
 * resize_graph - Augment la capacite d'un graphe de.
 *
 * Il prend en argument :
 * graph                : le graphe dont on veut augmentez la capacite.
 * capacity             : la nouvelle capacite du graphe
 *                          (il doit etre au moins 02 foix a la capacite de l'ancien).
 * 
 * Si l'un de ces elements siter ci-dessus ne correspond au pas norme, resize_graphe
 * retourne directement 0;
 * 
 * Si la tantative d'augmentation echoue resize_graph retourne 0 et laisse le
 * graphe intacte, sinon resize_graph retourne 1 et la capacite du graphe est
 * augmenter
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
int destroy_graph(graph_t **graphe)
{
    if (graphe == NULL || *graphe == NULL) return 0;
    graph_t *tmp = *graphe;
    *graphe = NULL;
    hash_destroy(&tmp->correspondence_hash);
    free(tmp->vertex);
    free(tmp);
    return 1;
}