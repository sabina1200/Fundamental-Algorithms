#include <stdlib.h>
#include <string.h>
#include "bfs.h"

/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
*
* BFS: each node is initialised once (O(V)), then every node is enqueued and dequeued at most once, and its adjacency list is scanned once.
* the graph is undirected, the lists hold 2E entries in total => O(V+E).
*
* Chart I (V=100 fixed): the number of operations grows linearly with E (2 operations per edge)
*
* Chart II (E=4500 fixed): the operations grow linearly with V
*
* The charts are linear because the generated graph is always connected, so BFS reaches every vertex and the count depends only on V and E
*/

int get_neighbors(const Grid *grid, Point p, Point neighb[])
{
    int count = 0;
    // up
    if (p.row - 1 >= 0 && grid->mat[p.row - 1][p.col] == 0) {
        neighb[count].row = p.row - 1;
        neighb[count].col = p.col;
        count++;
    }
    // down
    if (p.row + 1 < grid->rows && grid->mat[p.row + 1][p.col] == 0) {
        neighb[count].row = p.row + 1;
        neighb[count].col = p.col;
        count++;
    }
    // left
    if (p.col - 1 >= 0 && grid->mat[p.row][p.col - 1] == 0) {
        neighb[count].row = p.row;
        neighb[count].col = p.col - 1;
        count++;
    }
    // right
    if (p.col + 1 < grid->cols && grid->mat[p.row][p.col + 1] == 0) {
        neighb[count].row = p.row;
        neighb[count].col = p.col + 1;
        count++;
    }
    return count;
}

void grid_to_graph(const Grid *grid, Graph *graph)
{
    //we need to keep the nodes in a matrix, so we can easily refer to a position in the grid
    Node *nodes[MAX_ROWS][MAX_COLS];
    int i, j, k;
    Point neighb[4];

    //compute how many nodes we have and allocate each node
    graph->nrNodes = 0;
    for(i=0; i<grid->rows; ++i){
        for(j=0; j<grid->cols; ++j){
            if(grid->mat[i][j] == 0){
                nodes[i][j] = (Node*)malloc(sizeof(Node));
                memset(nodes[i][j], 0, sizeof(Node)); //initialize all fields with 0/NULL
                nodes[i][j]->position.row = i;
                nodes[i][j]->position.col = j;
                ++graph->nrNodes;
            }else{
                nodes[i][j] = NULL;
            }
        }
    }
    graph->v = (Node**)malloc(graph->nrNodes * sizeof(Node*));
    k = 0;
    for(i=0; i<grid->rows; ++i){
        for(j=0; j<grid->cols; ++j){
            if(nodes[i][j] != NULL){
                graph->v[k++] = nodes[i][j];
            }
        }
    }

    //compute the adjacency list for each node
    for(i=0; i<graph->nrNodes; ++i){
        graph->v[i]->adjSize = get_neighbors(grid, graph->v[i]->position, neighb);
        if(graph->v[i]->adjSize != 0){
            graph->v[i]->adj = (Node**)malloc(graph->v[i]->adjSize * sizeof(Node*));
            k = 0;
            for(j=0; j<graph->v[i]->adjSize; ++j){
                if( neighb[j].row >= 0 && neighb[j].row < grid->rows &&
                    neighb[j].col >= 0 && neighb[j].col < grid->cols &&
                    grid->mat[neighb[j].row][neighb[j].col] == 0){
                        graph->v[i]->adj[k++] = nodes[neighb[j].row][neighb[j].col];
                }
            }
            if(k < graph->v[i]->adjSize){
                //get_neighbors returned some invalid neighbors
                graph->v[i]->adjSize = k;
                graph->v[i]->adj = (Node**)realloc(graph->v[i]->adj, k * sizeof(Node*));
            }
        }
    }
}

void free_graph(Graph *graph)
{
    if(graph->v != NULL){
        for(int i=0; i<graph->nrNodes; ++i){
            if(graph->v[i] != NULL){
                if(graph->v[i]->adj != NULL){
                    free(graph->v[i]->adj);
                    graph->v[i]->adj = NULL;
                }
                graph->v[i]->adjSize = 0;
                free(graph->v[i]);
                graph->v[i] = NULL;
            }
        }
        free(graph->v);
        graph->v = NULL;
    }
    graph->nrNodes = 0;
}

bool empty(int head, int tail) {
    if (head == tail) {
        return 1;
    }
    return 0;
}

void enqueue(Node** queue, int* tail, Node *s) {
    queue[(*tail)++] = s;
}

Node* pop(Node** queue, int* head) {
    return queue[(*head)++];
}

void bfs(Graph *graph, Node *s, Operation *op)
{
    for (int i = 0; i < graph->nrNodes; i++) {
        graph->v[i]->color = COLOR_WHITE;
        if (op)op->count();
        graph->v[i]->parent = nullptr;
        if (op)op->count();
        graph->v[i]->dist = -1;
        if (op)op->count();
    }
    s->dist = 0;
    if (op)op->count();
    Node** q = (Node**)malloc(sizeof(Node*)*graph->nrNodes);
    int head = 0;
    int tail = 0;
    enqueue(q, &tail, s);
    if (op)op->count();
    s->color = COLOR_GRAY;
    if (op)op->count();
    while (!empty(head, tail)) {
        Node* x = pop(q, &head);
        for (int i = 0; i < x->adjSize; i++) {
            Node* y = x->adj[i];
            if (op)op->count();
            if (y->color == COLOR_WHITE) {
                y->parent = x;
                if (op)op->count();
                y->dist = x->dist + 1;
                if (op)op->count();
                enqueue(q, &tail, y);
                if (op)op->count();
                y->color = COLOR_GRAY;
                if (op)op->count();
            }
        }
        x->color = COLOR_BLACK;
        if (op)op->count();
    }
    free(q);
}

void print_bfs_tree(Graph *graph)
{
    //first, we will represent the BFS tree as a parent array
    int n = 0; //the number of nodes
    int *p = NULL; //the parent array
    Point *repr = NULL; //the representation for each element in p

    //some of the nodes in graph->v may not have been reached by BFS
    //p and repr will contain only the reachable nodes
    int *transf = (int*)malloc(graph->nrNodes * sizeof(int));
    for(int i=0; i<graph->nrNodes; ++i){
        if(graph->v[i]->color == COLOR_BLACK){
            transf[i] = n;
            ++n;
        }else{
            transf[i] = -1;
        }
    }
    if(n == 0){
        //no BFS tree
        free(transf);
        return;
    }

    int err = 0;
    p = (int*)malloc(n * sizeof(int));
    repr = (Point*)malloc(n * sizeof(Node));
    for(int i=0; i<graph->nrNodes && !err; ++i){
        if(graph->v[i]->color == COLOR_BLACK){
            if(transf[i] < 0 || transf[i] >= n){
                err = 1;
            }else{
                repr[transf[i]] = graph->v[i]->position;
                if(graph->v[i]->parent == NULL){
                    p[transf[i]] = -1;
                }else{
                    err = 1;
                    for(int j=0; j<graph->nrNodes; ++j){
                        if(graph->v[i]->parent == graph->v[j]){
                            if(transf[j] >= 0 && transf[j] < n){
                                p[transf[i]] = transf[j];
                                err = 0;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    free(transf);
    transf = NULL;

    if(!err){
        // TODO: pretty print the BFS tree
        // the parrent array is p (p[k] is the parent for node k or -1 if k is the root)
        // when printing the node k, print repr[k] (it contains the row and column for that point)
        int root = -1;
        for (int i = 0; i < n; i++) {
            if (p[i] == -1) {
                root = i;
                break;
            }
        }
        if (root != -1) {
            printf("%d, %d\n", repr[root].row, repr[root].col);
            int depth = 0;
            int search = 0;
            int currentParent = root;
            while (currentParent != -1) {
                int nextChild = -1;
                for (int i = search; i < n; i++) {
                    if (p[i] == currentParent) {
                        nextChild = i;
                        break;
                    }
                }
                if (nextChild != -1) {
                    depth++;
                    for (int i = 0; i < depth; i++) {
                        printf("\t");
                    }
                    printf("%d, %d\n", repr[nextChild].row, repr[nextChild].col);
                    currentParent = nextChild;
                    search = 0;
                }
                else {
                    search = currentParent + 1;
                    currentParent = p[currentParent];
                    depth--;
                }
            }
        }

    }

    if(p != NULL){
        free(p);
        p = NULL;
    }
    if(repr != NULL){
        free(repr);
        repr = NULL;
    }
}

void createGraph(Graph* graph, int numEdges)
{
    if (numEdges < graph->nrNodes - 1) {
        printf("too many vertices.\n");
        return;
    }

    if (numEdges > graph->nrNodes * (graph->nrNodes - 1) / 2) {
        printf("too many edges.\n");
        return;
    }

    for (int i = 0; i < graph->nrNodes; i++) {
        graph->v[i]->adj = (Node**)malloc(graph->nrNodes * sizeof(Node*));
    }

    bool** adj = (bool**)malloc(sizeof(bool*) * graph->nrNodes);
    for (int i = 0; i < graph->nrNodes; i++) {
        adj[i] = (bool*)calloc(graph->nrNodes, sizeof(bool));//calloc pt a umple cu zerouri
    }

    for (int i = 0; i < graph->nrNodes - 1; i++) {
        int u = rand() % (i + 1);
        int v = i + 1;
        Node* a = graph->v[u];
        Node* b = graph->v[v];
        a->adj[a->adjSize++] = b;
        b->adj[b->adjSize++] = a;
        adj[u][v] = true;
        adj[v][u] = true;//undirected
    }

    for (int i = graph->nrNodes - 1; i < numEdges; i++) {
        int u = rand() % graph->nrNodes;
        int v = rand() % graph->nrNodes;
        if (u == v || adj[u][v]) {
            i--;
            continue;//tries another pair
        }
        Node* a = graph->v[u];
        Node* b = graph->v[v];
        a->adj[a->adjSize++] = b;
        b->adj[b->adjSize++] = a;
        adj[u][v] = true;
        adj[v][u] = true;
    }

    for (int i = 0; i < graph->nrNodes; i++) {
        free(adj[i]);
    }
    free(adj);
}

int shortest_path(Graph* graph, Node* start, Node* end, Node* path[]) {
    return -1;
}

void performance()
{
    int n, i;
    Profiler p("bfs");

    // vary the number of edges
    for(n=1000; n<=4500; n+=100){
        Operation op = p.createOperation("bfs-edges", n);
        Graph graph;
        graph.nrNodes = 100;
        //initialize the nodes of the graph
        graph.v = (Node**)malloc(graph.nrNodes * sizeof(Node*));
        for(i=0; i<graph.nrNodes; ++i){
            graph.v[i] = (Node*)malloc(sizeof(Node));
            memset(graph.v[i], 0, sizeof(Node));
        }
        // TODO: generate n random edges
        // make sure the generated graph is connected
        createGraph(&graph, n);

        bfs(&graph, graph.v[0], &op);
        free_graph(&graph);
    }

    // vary the number of vertices
    for(n=100; n<=200; n+=10){
        Operation op = p.createOperation("bfs-vertices", n);
        Graph graph;
        graph.nrNodes = n;
        //initialize the nodes of the graph
        graph.v = (Node**)malloc(graph.nrNodes * sizeof(Node*));
        for(i=0; i<graph.nrNodes; ++i){
            graph.v[i] = (Node*)malloc(sizeof(Node));
            memset(graph.v[i], 0, sizeof(Node));
        }
        // TODO: generate 4500 random edges
        // make sure the generated graph is connected
        createGraph(&graph, 4500);

        bfs(&graph, graph.v[0], &op);
        free_graph(&graph);
    }

    p.showReport();
}
