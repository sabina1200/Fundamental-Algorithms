#include "Profiler.h"
#include <stdio.h>
#include <stdlib.h>

/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
*
* DFS: each node is initialised once (O(V)), then every node is visited recursively, and its adjacency list is scanned once.
* the graph is directed, the lists hold E entries in total => O(V+E).
*
* Chart I (V=100 fixed): the number of operations grows linearly with E(1 operation per edge)
* Chart II (E=4500 fixed): the operations grow linearly with V(8 operations per node)
*
* The charts are linear because DFS iterates over all vertices and explores every directed edge once, so it depends only on V and E
*/

enum {
	COLOR_WHITE = 0,
	COLOR_GRAY,
	COLOR_BLACK
};

typedef struct _Node{
	struct _Node** adj;
	struct _Node* parent;
	int adj_size;
	int color;
	int discovery_time;
	int finish_time;

	int index;
	int lowlink;
	bool onStack;
}Node;

typedef struct{
	int nrNodes;
	Node** v;
}Graph;

int timeDfs = 0;

void dfsVisit(Graph* graph, Node* x, Operation* op) {
	x->color = COLOR_GRAY;
	if (op)op->count();
	x->discovery_time = timeDfs++;
	if (op)op->count();
	for (int i = 0; i < x->adj_size; i++) {
		Node* y = x->adj[i];
		if (op)op->count();
		if (y->color == COLOR_WHITE) {
			y->parent = x;
			if (op)op->count();
			dfsVisit(graph, y, op);
		}
	}
	x->color = COLOR_BLACK;
	if (op)op->count();
	x->finish_time = timeDfs++;
	if (op)op->count();
}

void dfs(Graph* graph, Operation* op) {
	timeDfs = 1;
	for (int i = 0; i < graph->nrNodes; i++) {
		Node* node = graph->v[i];
		node->color = COLOR_WHITE;
		if (op)op->count();
		node->parent = nullptr;
		if (op)op->count();
	}
	for (int i = 0; i < graph->nrNodes; i++) {
		Node* node = graph->v[i];
		if (op)op->count();
		if (node->color == COLOR_WHITE) {
			dfsVisit(graph, node, op);
		}
	}
}

bool isEdge(Node* a, Node* b) {
	for (int i = 0; i < a->adj_size; i++) {
		if (a->adj[i] == b) {
			return true;
		}
	}
	return false;
}

void createGraph(Graph* graph, int numEdges) {
	int n = graph->nrNodes;
	if (numEdges > n * (n - 1)) {
		printf("too many edges.\n");
		return;
	}
	for (int i = 0; i < n; i++) {
		graph->v[i]->adj = (Node**)malloc(sizeof(Node*) * n);
		graph->v[i]->adj_size = 0;
	}
	for (int i = 0; i < numEdges; i++) {
		int u = rand() % n;
		int v = rand() % n;
		if (u == v || isEdge(graph->v[u], graph->v[v])) {
			i--;
			continue;
		}
		Node* a = graph->v[u];
		a->adj[a->adj_size++] = graph->v[v];
	}
}

void printGraph(Graph* g) {
	printf("Printing the graph's adjacency lists:\n");
	for (int i = 0; i < g->nrNodes; i++) {
		printf("%d:", i);
		for (int j = 0; j < g->nrNodes; j++) {
			if (isEdge(g->v[i], g->v[j])) {
				printf(" %d", j);
			}
		}
		printf("\n");
	}
}

void printTree(Graph* g, int x, int depth) {
	for (int i = 0; i < depth; i++) {
		printf("\t");
	}
	printf("%d: %d/%d; color:%d\n", x, g->v[x]->discovery_time, g->v[x]->finish_time, g->v[x]->color);
	for (int j = 0; j < g->nrNodes; j++) {
		if (g->v[j]->parent == g->v[x]) {
			printTree(g, j, depth + 1);
		}
	}
}

void freeGraph(Graph* g) {
	for (int i = 0; i < g->nrNodes; i++) {
		free(g->v[i]->adj);
		free(g->v[i]);
	}
	free(g->v);
	free(g);
}

void tpologicalVisit(Graph* graph, Node* x, Node** stack, int* top, bool* cycle) {
	x->color = COLOR_GRAY;
	x->discovery_time = timeDfs++;
	for (int i = 0; i < x->adj_size; i++) {
		Node* y = x->adj[i];
		if (y->color == COLOR_WHITE) {
			y->parent = x;
			tpologicalVisit(graph, y, stack, top, cycle);
		}
		else if (y->color == COLOR_GRAY) {
			*cycle = true;
		}
	}
	x->color = COLOR_BLACK;
	x->finish_time = timeDfs++;
	stack[*top] = x;
	(*top)++;
}

void topologicalSort(Graph* g) {
	timeDfs = 1;
	Node** stack = (Node**)malloc(g->nrNodes * sizeof(Node*));
	int top = 0;
	bool cycle = false;
	for (int i = 0; i < g->nrNodes; i++) {
		Node* node = g->v[i];
		node->color = COLOR_WHITE;
		node->parent = nullptr;
	}
	for (int i = 0; i < g->nrNodes; i++) {
		Node* node = g->v[i];
		if (node->color == COLOR_WHITE) {
			tpologicalVisit(g, g->v[i], stack, &top, &cycle);
		}
	}
	if (cycle) {
		printf("There is no topological sort.\n");
	}
	else {
		printf("Topological sort is:");
		for (int i = top - 1; i >= 0; i--) {
			for (int j = 0; j < g->nrNodes; j++) {
				if (g->v[j] == stack[i]) {
					printf(" %d", j);
					break;
				}
			}
		}
		printf("\n");
	}
	free(stack);
}

void tarjanVisit(Graph* graph, Node* x, Node** stack, int* top, int* index) {
	x->color = COLOR_GRAY;
	x->index = *index;
	x->lowlink = *index;
	(*index)++;
	stack[*top] = x;
	(*top)++;
	x->onStack = true;
	for (int i = 0; i < x->adj_size; i++) {
		Node* y = x->adj[i];
		if (y->color == COLOR_WHITE) {
			y->parent = x;
			tarjanVisit(graph, y, stack, top, index);
			x->lowlink = min(x->lowlink, y->lowlink);
		}
		else if (y->onStack) {
			x->lowlink = min(x->lowlink, y->index);
		}
	}
	x->color = COLOR_BLACK;
	if (x->index == x->lowlink) {
		printf("Strongly connected components are:");
		Node* node = nullptr;
		while (node != x) {
			(*top)--;
			node = stack[*top];
			node->onStack = false;
			for (int i = 0; i < graph->nrNodes; i++) {
				if (graph->v[i] == node) {
					printf(" %d", i);
					break;
				}
			}
		}
		printf("\n");
	}
}

void tarjan(Graph* g) {
	Node** stack = (Node**)malloc(g->nrNodes * sizeof(Node*));
	int top = 0;
	int index = 0;
	for (int i = 0; i < g->nrNodes; i++) {
		Node* node = g->v[i];
		node->color = COLOR_WHITE;
		node->parent = nullptr;
	}
	for (int i = 0; i < g->nrNodes; i++) {
		Node* node = g->v[i];
		if (node->color == COLOR_WHITE) {
			tarjanVisit(g, g->v[i], stack, &top, &index);
		}
	}
	free(stack);
}

void demo() {
	//dfs
	Graph* g = (Graph*)malloc(sizeof(Graph));
	int n = 5;
	g->nrNodes = n;
	g->v = (Node**)malloc(n * sizeof(Node*));
	for (int i = 0; i < n; i++) {
		g->v[i] = (Node*)calloc(1, sizeof(Node));
	}
	createGraph(g, 11);
	printGraph(g);
	dfs(g, nullptr);
	printf("Tree after dfs:\n");
	for (int i = 0; i < g->nrNodes; i++) {
		if (g->v[i]->parent == nullptr) {
			printTree(g, i, 0);
		}
	}
	//topological sort with cycle
	printf("Topological sort on a cyclic graph:\n");
	topologicalSort(g);

	//tarjan
	printf("Tarjan with one SCC(cyclic graph):\n");
	tarjan(g);

	freeGraph(g);

	//topological sort without cycle
	g = (Graph*)malloc(sizeof(Graph));
	g->nrNodes = n;
	g->v = (Node**)malloc(n * sizeof(Node*));
	for (int i = 0; i < n; i++) {
		g->v[i] = (Node*)calloc(1, sizeof(Node));
		g->v[i]->adj = (Node**)malloc(n * sizeof(Node*));
	}
	for (int i = 0; i < n; i++) {
		int u = rand() % n;
		int v = rand() % n;
		if (u > v) {
			int aux = u;
			u = v;
			v = aux;
		}
		if (u == v || isEdge(g->v[u], g->v[v])) {
			i--;
			continue;
		}
		g->v[u]->adj[g->v[u]->adj_size++] = g->v[v];
	}
	printf("Topological sort on a directed acyclic graph:\n");
	printGraph(g);
	topologicalSort(g);
	freeGraph(g);

	//tarjan with several SCC
	n = 6;
	g = (Graph*)malloc(sizeof(Graph));
	g->nrNodes = n;
	g->v = (Node**)malloc(n * sizeof(Node*));
	for (int i = 0; i < n; i++) {
		g->v[i] = (Node*)calloc(1, sizeof(Node));
		g->v[i]->adj = (Node**)malloc(n * sizeof(Node*));
	}
	int edges[][2] = { {0,1}, {1,2}, {2,0}, {2,3}, {3,4}, {4,5}, {5,3} };
	for (int i = 0; i < 7; i++) {
		Node* a = g->v[edges[i][0]];
		a->adj[a->adj_size++] = g->v[edges[i][1]];
	}
	printf("Tarjan on a graph with two components:\n");
	printGraph(g);
	tarjan(g);
	freeGraph(g);
}

void performance() {

	int n, i;
	Profiler p("dfs");
	//vary number of edges
	for (n = 1000; n <= 4500; n += 100) {
		Operation op = p.createOperation("dfs-edges", n);
		Graph* graph = (Graph*)malloc(sizeof(Graph));
		graph->nrNodes = 100;
		graph->v = (Node**)malloc(graph->nrNodes * sizeof(Node*));
		for (i = 0; i < graph->nrNodes; ++i) {
			graph->v[i] = (Node*)calloc(1, sizeof(Node));
		}
		createGraph(graph, n);
		dfs(graph, &op);
		freeGraph(graph);
	}

	//vary number of vertices
	for (n = 100; n <= 200; n += 10) {
		Operation op = p.createOperation("dfs-vertices", n);
		Graph* graph = (Graph*)malloc(sizeof(Graph));
		graph->nrNodes = n;
		graph->v = (Node**)malloc(graph->nrNodes * sizeof(Node*));
		for (i = 0; i < graph->nrNodes; ++i) {
			graph->v[i] = (Node*)calloc(1, sizeof(Node));
		}
		createGraph(graph, 4500);
		dfs(graph, &op);
		freeGraph(graph);
	}

	p.showReport();
}

int main() {
	demo();
	//performance();
	return 0;
}