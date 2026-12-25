# GRAPH

A graph is a data structure that creates links between the data it stores.
The different data stored in the graph are called vertices, and the links between these vertices are called edges.

Our graph has a capacity that doubles automatically
when the size of the graph is greater than 3/4 of the current capacity.
This functionality is provided by the `resize_graph` function.

To create a link between the different vertices, correspondences are used that are contained
in a hash table that has the same capacity as the graph and the same size-increase rule.

In our project, we have the following functions:

- `init_graph`: initializes an empty graph with a given capacity;
- `push_vertex`: adds a vertex to the graph;
- `hash_get_correspondence`: returns the pointer to a given correspondence;
- `show_neighbors`: displays all neighbors of a vertex;
- `delete_vertex`: deletes a vertex;
- `destroy_graph`: destroys the graph in its entirety.

## Usage standard

No function in this program accepts a NULL pointer, except `push_vertex`, provided
that the number of neighbors of the vertex to add is zero.

## Compilation

The project contains three files: `graph.c`, `hash.c`, and `test.c`.

```bash
gcc -Wall -Wextra -Werror -Wpedantic graph.c hash.c test.c -o graph
```

Then run the program with `./graph` (or `graph.exe` on Windows with MinGW).

## Behavior

- Directionality: our graph is undirected, each link is reciprocal: if A is linked to B, then B is linked to A.
- Vertex memory: during a push, only the pointer to the vertex is added to the graph, and the vertex is not freed when the graph is destroyed.
- Vertex deletion: deleting a vertex causes the deletion of the links that vertex had with the other vertices in the graph, as well as the correspondence associated with it. However, it does not cause the vertex to be freed: this task is delegated to whoever allocated the vertex.
- Duplicates: duplicates are not allowed in our graph. Pushing a vertex that has the same key as a vertex already present in the graph causes the push to fail.

## Functions

### `init_graph`
```c
graph_t *init_graph (unsigned int capacity);
```
Initializes an empty graph with a given capacity.

- **Parameters**: `capacity` is the capacity of the graph to initialize (`capacity` > 0).
- **Success case**: the address of the created graph.
- **Error case**: NULL if initialization was not performed.

### `push_vertex`
```c
int push_vertex (graph_t *graph, vertex_t *vertex, char **key_neighbors, int num_of_neighbor);
```
Adds a vertex to the graph and creates links between the other vertices of this graph and the added vertex.

- **Parameters**:
    -   `graph` is the address of the graph concerned by the addition,
    -   `vertex` is the address of the vertex to add,
    -   `key_neighbors` are the keys assigned to the neighbors of the vertex to add,
    -   `num_of_neighbor` is the number of neighbors of the added vertex.
- **Error case**: `push_vertex` returns 0 if:
    -   one of the elements mentioned above does not comply with the standard,
    -   one of the vertex's neighbors is not in the graph,
    -   one of the neighbors is listed twice,
    -   the vertex has itself as a neighbor.
- **Success case**: `push_vertex` returns 1.

### `hash_get_correspondence`
```c
correspondence_t *hash_get_correspondence (hash_t *hash, char *key);
```
Returns the correspondence assigned to the key passed as a parameter.

- **Parameters**:
    -   `hash` is the address of the hash table where the correspondence is searched for,
    -   `key` is the key assigned to the searched correspondence.
- **Error case**: `hash_get_correspondence` returns NULL if one of the elements mentioned above does not comply with the standard.
- **Success case**: `hash_get_correspondence` returns:
    -   the address of the searched correspondence if it is found,
    -   NULL otherwise (correspondence not present in the graph).

### `delete_vertex`
```c
int delete_vertex (graph_t *graph, char *key);
```
Deletes a vertex from the graph.

- **Parameters**:
    -   `graph` is the address of the graph from which to delete a vertex,
    -   `key` is the key of the vertex to delete.
- **Error case**: `delete_vertex` returns 0 if one of the elements mentioned above does not comply with the standard.
- **Success case**: `delete_vertex` returns:
    -   1 if the deletion was performed,
    -   0 otherwise (vertex not present in the graph).

### `destroy_graph`
```c
int destroy_graph(graph_t **graph);
```
Destroys the graph in its entirety.

- **Parameters**: `graph` is the address of the graph to destroy.
- **Error case**: `destroy_graph` returns 0 if one of the elements mentioned above does not comply with the standard.
- **Success case**: `destroy_graph` returns:
    -   1 if the destruction was performed,
    -   0 otherwise (destruction failure).

### `show_neighbors`
```c
int show_neighbors (correspondence_t *correspondence);
```
Displays all neighbors of a vertex.

- **Parameters**: `correspondence` is the address of the correspondence whose neighbors are to be displayed.
- **Error case**: `show_neighbors` returns 0 if one of the elements mentioned above does not comply with the standard.
- **Success case**: `show_neighbors` returns:
    -   1 if all neighbors were displayed,
    -   0 otherwise.