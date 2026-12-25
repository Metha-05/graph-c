#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"
#include "hash.h"
#define LISTE1 {"Ibrahima", "Seydina", "Demba", "Luc", "Moussa", "Fatima", "Max", "Khadija", "Mane", "Coumba", "Mounass", "Awa Wade"}
#define N 12
int check (int value);
int test_resize ();
int test_simple_push();
int test_get_correspondence();
int test_push_vertex_with_neighbors();
int test_get_delete_correspondence();
int test_push_after_delete_after_get();
int test_push_vertex_already_in_the_graph();
int test_push_vertex_with_double_neighbor();
int test_push_vertex_with_NULL_as_neighbor();
int test_push_vertex_with_him_self_as_neighbor();
int test_push_vertex_with_neighbor_not_in_graph();
int test_resize_with_push_vertex_with_neighbor();
int test_push_vertex_with_key_NULL_and_num_of_niegtbor_not_NULL();
int test_push_vertex_with_key_not_NULL_and_num_of_niegtbor_NULL();
int test_push_vertex_with_neighbor_before_resize_after_push();
int test_delete_vertex();
int test_delete_vertex_with_niegtbor();
int main(void)
{
    // Initialisation d'un graphe
    int compter = 0, num_of_test = 0;
    compter += check(test_simple_push()); num_of_test++;
    compter += check(test_push_vertex_with_neighbors()); num_of_test++;
    compter += check(test_push_vertex_already_in_the_graph()); num_of_test++;
    compter += check(test_push_vertex_with_NULL_as_neighbor()); num_of_test++;
    compter += check(test_push_vertex_with_him_self_as_neighbor()); num_of_test++;
    compter += check(test_push_vertex_with_double_neighbor()); num_of_test++;
    compter += check(test_push_vertex_with_neighbor_not_in_graph()); num_of_test++;
    compter += check(test_push_vertex_with_key_NULL_and_num_of_niegtbor_not_NULL()); num_of_test++;
    compter += check(test_push_vertex_with_key_not_NULL_and_num_of_niegtbor_NULL()); num_of_test++;
    compter += check(test_delete_vertex()); num_of_test++;
    compter += check(test_delete_vertex_with_niegtbor()); num_of_test++;
    compter += check(test_push_after_delete_after_get ()); num_of_test++;
    compter += check(test_get_delete_correspondence()); num_of_test++;
    compter += check(test_get_correspondence()); num_of_test++;
    compter += check(test_resize()); num_of_test++;
    compter += check(test_resize_with_push_vertex_with_neighbor()); num_of_test++;
    compter += check(test_push_vertex_with_neighbor_before_resize_after_push()); num_of_test++;
    printf ("Resumer : \nnombre de teste = %d.\nnombre de reussie = %d.\n", num_of_test, compter);
    return 0;
}

int test_push_vertex_with_neighbor_before_resize_after_push ()
{
    graph_t *graph = init_graph(1);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N - 5; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    strcpy(new_vertex->key, "Amadou");
    int is_push = push_vertex(graph, new_vertex, keys, N - 5);
    for (int i = N - 5; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    for (int i = 0; i < N - 5; i++)
    {
        correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash,keys[i]);
        if (correspondence == NULL || correspondence->neighbor == NULL || correspondence->neighbor->neighbor == NULL)
            is_push = 0;
        else
        {    
            vertex_t *vertex = correspondence->neighbor->neighbor;
            if (vertex == NULL || strcmp(vertex->key,new_vertex->key))
            is_push = 0;
        }
    }
    int size_graph_is_correct = graph->graph_size == (N + 1);
    int capacity_graph_is_correct = graph->graph_capacity == 32;
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return is_push && size_graph_is_correct && capacity_graph_is_correct;
}

int test_resize_with_push_vertex_with_neighbor ()
{
    graph_t *graph = init_graph(1);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    strcpy(new_vertex->key, "Amadou");
    int is_push = push_vertex(graph, new_vertex, keys, N);
    for (int i = 0; i < N; i++)
    {
        correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash,keys[i]);
        if (correspondence == NULL || correspondence->neighbor == NULL || correspondence->neighbor->neighbor == NULL)
            is_push = 0;
        else    
        {
            vertex_t *vertex = correspondence->neighbor->neighbor;
            if (vertex == NULL || strcmp(vertex->key,new_vertex->key))
                is_push = 0;
        }
    }
    int size_graph_is_correct = graph->graph_size == (N + 1);
    int capacity_graph_is_correct = graph->graph_capacity == 32;
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return is_push && size_graph_is_correct && capacity_graph_is_correct;
}

int test_resize ()
{
    graph_t *graph = init_graph(1);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    // Ajout d'element
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    int push_is_correct = 1;
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_is_correct = push_is_correct && push_vertex(graph, vertexs + i, NULL, 0);
    }
    int graph_is_correct = 1;
    for (int i = 0; i < N; i++)
        graph_is_correct = graph_is_correct && hash_get_correspondence(graph->correspondence_hash, keys[i]) != NULL;
    int size_graph_is_correct =graph->graph_size == N;
    int capacity_graph_is_correct = graph->graph_capacity == 16;
    free(vertexs);
    destroy_graph(&graph);
    return push_is_correct && size_graph_is_correct && capacity_graph_is_correct && graph_is_correct;
}
int test_push_after_delete_after_get ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    // Ajout d'element
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    int push_is_correct = 1;
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_is_correct = push_is_correct && push_vertex(graph, vertexs + i, NULL, 0);
    }
    for (int i = 0; i < N - 2; i++)
        delete_vertex(graph, keys[i]);
    int graph_is_correct = 1;
    for (unsigned int i = N - 2; i < N; i++)
    {
        correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash, keys[i]);
        graph_is_correct = graph_is_correct && correspondence != NULL && !strcmp(keys[i], correspondence->key) && correspondence->index == N - 1 - i; 
    }
        
    int size_is_correct = graph->graph_size == 2;
    free(vertexs);
    destroy_graph(&graph);
    return push_is_correct && size_is_correct && graph_is_correct;
}

int test_get_delete_correspondence ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    vertex_t *vertex = malloc(sizeof(vertex_t));
    char *key = "Seydina";
    strcpy(vertex->key, key);
    push_vertex(graph, vertex, NULL, 0);
    delete_vertex(graph, key);
    correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash, key);
    int is_get = (correspondence == NULL) && graph->graph_size == 0;
    free(vertex);
    destroy_graph(&graph);
    return is_get;
}

int test_get_correspondence ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    vertex_t *vertex = malloc(sizeof(vertex_t));
    char *key = "Seydina";
    strcpy(vertex->key, key);
    push_vertex(graph, vertex, NULL, 0);
    correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash, key);
    int is_get = (correspondence != NULL) && !strcmp(correspondence->key, key) && correspondence->index == 0 && graph->graph_size == 1;
    free(vertex);
    destroy_graph(&graph);
    return is_get;
}

int test_delete_vertex_with_niegtbor ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    strcpy(new_vertex->key, "Amadou");
    int is_push = push_vertex(graph, new_vertex, keys, N);
    unsigned int size_of_graph_befor_test = graph->graph_size;
    int is_delete = delete_vertex(graph, new_vertex->key);
    for (int i = 0; i < N; i++)
    {
        correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash,keys[i]);
        if (correspondence == NULL || correspondence->neighbor != NULL)
            is_delete = 0;
        
    }
    is_delete = is_delete && hash_get_correspondence(graph->correspondence_hash,"Amadou") == NULL;
    int is_correct = graph->graph_size == (size_of_graph_befor_test - 1);
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return is_delete && is_push && is_correct;
}

int test_delete_vertex ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    // Ajout d'element
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    int push = 0;
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push += push_vertex(graph, vertexs + i, NULL, 0);
    }
    unsigned int size_of_graph_befor_test = graph->graph_size;
    int is_delete = delete_vertex(graph, "Luc");
    is_delete = is_delete && hash_get_correspondence(graph->correspondence_hash,"Luc") == NULL;
    int is_correct = graph->graph_size == (size_of_graph_befor_test - 1);
    free(vertexs);
    destroy_graph(&graph);
    return is_delete && is_correct && push == N;
}

int test_push_vertex_with_key_not_NULL_and_num_of_niegtbor_NULL ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[9] = {"Ibrahima","Seydina","Demba","Luc","Moussa","Fatima","Diarra","Khadija","Mane"};
    unsigned int size_of_graph_befor_test = graph->graph_size;
    vertex_t *vertex = malloc(sizeof(vertex_t));
    strcpy(vertex->key, "Bachir");
    int is_push = push_vertex(graph, vertex, keys, 0);
    int size_is_different = size_of_graph_befor_test != graph->graph_size;
    free(vertex);
    destroy_graph(&graph);
    return !is_push && !size_is_different;
}

int test_push_vertex_with_key_NULL_and_num_of_niegtbor_not_NULL ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    unsigned int size_of_graph_befor_test = graph->graph_size;
    vertex_t *vertex = malloc(sizeof(vertex_t));
    strcpy(vertex->key, "Bachir");
    int is_push = push_vertex(graph, vertex, NULL, 9);
    int size_is_different = size_of_graph_befor_test != graph->graph_size;
    free(vertex);
    destroy_graph(&graph);
    return !is_push && !size_is_different;
}

int test_push_vertex_with_NULL_as_neighbor ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    unsigned int size_of_graph_befor_test = graph->graph_size;
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    keys[0] = NULL;
    strcpy(new_vertex->key, "Amadou");
    int is_push = push_vertex(graph, new_vertex, keys, N);
    int size_is_different = size_of_graph_befor_test != graph->graph_size;
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return !is_push && !size_is_different;
}

int test_push_vertex_with_neighbor_not_in_graph()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N + 1] = {"Ibrahima", "Seydina", "Demba", "Luc", "Moussa", "Fatima", "Max", "Khadija", "Mane", "Coumba", "Mounass", "Awa Wade", "Taph"};
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    unsigned int size_of_graph_befor_test = graph->graph_size;
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    strcpy(new_vertex->key, "samba");
    
    int is_push = push_vertex(graph, new_vertex, keys, N + 1);
    int size_is_different = size_of_graph_befor_test != graph->graph_size;
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return !is_push && !size_is_different;
}

int test_push_vertex_with_double_neighbor ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N + 1] = {"Ibrahima", "Seydina", "Demba", "Luc", "Moussa", "Fatima", "Max", "Khadija", "Mane", "Coumba", "Mounass", "Awa Wade", "Seydina"};
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    unsigned int size_of_graph_befor_test = graph->graph_size;
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    strcpy(new_vertex->key, "samba");
    int is_push = push_vertex(graph, new_vertex, keys, N + 1);
    int size_is_different = size_of_graph_befor_test != graph->graph_size;
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return !is_push && !size_is_different;
}

int test_push_vertex_with_him_self_as_neighbor ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N + 1] = {"Ibrahima", "Seydina", "Demba", "Luc", "Moussa", "Fatima", "Max", "Khadija", "Mane", "Coumba", "Mounass", "Awa Wade", "Samba"};
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    unsigned int size_of_graph_befor_test = graph->graph_size;
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    strcpy(new_vertex->key, "Samba");
    int is_push = push_vertex(graph, new_vertex, keys, N + 1);
    int size_is_different = size_of_graph_befor_test != graph->graph_size;
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return !is_push && !size_is_different;
}

int test_push_vertex_already_in_the_graph ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    // Ajout d'element
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    int is_push = 0;
    for (int i = 0; i < N; i++)
    is_push = is_push || push_vertex(graph, vertexs + i, NULL, 0);
    int is_correct = graph->graph_size == N;
    free(vertexs);
    destroy_graph(&graph);
    return !is_push && is_correct;
}
int test_push_vertex_with_neighbors ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_vertex(graph, vertexs + i, NULL, 0);
    }
    vertex_t *new_vertex = malloc(sizeof(vertex_t));
    strcpy(new_vertex->key, "Amadou");
    int is_push = push_vertex(graph, new_vertex, keys, N);
    for (int i = 0; i < N; i++)
    {
        correspondence_t *correspondence = hash_get_correspondence(graph->correspondence_hash,keys[i]);
        if (correspondence == NULL || correspondence->neighbor == NULL || correspondence->neighbor->neighbor == NULL)
            is_push = 0;
        else    
        {
            vertex_t *vertex = correspondence->neighbor->neighbor;
            if (vertex == NULL || strcmp(vertex->key,new_vertex->key))
                is_push = 0;
        }
    }
    int is_correct = graph->graph_size == (N + 1);
    free(vertexs);
    free(new_vertex);
    destroy_graph(&graph);
    return is_push && is_correct;
}

int test_simple_push ()
{
    graph_t *graph = init_graph(30);
    if (graph == NULL) return 0;
    char *keys[N] = LISTE1;
    // Ajout d'element
    vertex_t *vertexs = malloc(sizeof(vertex_t) * N);
    int push_is_correct = 1;
    for (int i = 0; i < N; i++)
    {
        strcpy(vertexs[i].key, keys[i]);
        push_is_correct = push_is_correct && push_vertex(graph, vertexs + i, NULL, 0);
    }
    int is_correct = graph->graph_size == N;
    free(vertexs);
    destroy_graph(&graph);
    return push_is_correct && is_correct;
}

int check (int value)
{
    if (value == 1)
    {
        printf("test OK\n"); 
        return 1;
    }
    printf("test ECHEC\n"); 
    return 0;
}