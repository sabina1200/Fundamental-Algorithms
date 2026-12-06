#include "disjoint_sets.h"

#include "catch2.hpp"
#include <iostream>

/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation for the chart
* 
* MakeSet is linear. Kruskal calls it once per vertex and each call counts 3 assignments (3*n vertices). => O(n)
* Union is also linear. A MST has exactly n-1 edges, so Kruskal links two sets n-1 times. each link counts 1 or 2 operations => O(N)
* findSet is called twice in kruskal, so for 4*n edges it is far more than the other two. The curve is noisy because the number
* of edges examined depends on the random weights until it reaches n-1. It is still roughly linear since the path compression 
* and the union by rank keep the cost of each call almost constant.
*
*/

namespace lab08
{
	struct Node
	{
		int key;
		int rank;
		Node* p;
	};

	struct Edge
	{
		int src;
		int dest;
		int cost;
	};

	struct Graph
	{
		Edge** edges;
		int numVertices;
		int size;
	};

	Node* makeSet(int key, Operation* op)
	{
		Node* x = (Node*)malloc(sizeof(Node));
		if (op)op->count();
		x->p = nullptr;
		if (op)op->count();
		x->key = key;
		if (op)op->count();
		x->rank = 0;
		return x;
	}

	Node* findSet(Node* x, Operation* op) //O(h)
	{
		if (op)op->count();
		if (x->p == nullptr) {
			return x;
		}
		if (op)op->count();
		x->p = findSet(x->p, op);
		return x->p;
	}

	void link(Node* x, Node* y, Operation* op) {
		if (x == y) {
			return;
		}

		if (op)op->count();
		if (y->rank < x->rank) {
			y->p = x;
		}
		else if (y->rank > x->rank) {
			if (op)op->count();
			x->p = y;
		}
		else {
			if (op)op->count();
			y->p = x;
			x->rank++;
		}
	}

	void unionSets(Node* x, Node* y, Operation* op)
	{
		link(findSet(x, op), findSet(y, op), op);
	}

	int partition(Edge** edges, int l, int r, Operation* op) {
		int pivot = edges[r]->cost;
		if (op)op->count();
		int i = l - 1;
		for (int j = l; j < r; j++) {
			if (op)op->count();
			if (edges[j]->cost <= pivot) {
				i++;
				Edge* aux = edges[j];
				if (op)op->count();
				edges[j] = edges[i];
				if (op)op->count();
				edges[i] = aux;
				if (op)op->count();
			}
		}
		Edge* aux = edges[r];
		if (op)op->count();
		edges[r] = edges[i+1];
		if (op)op->count();
		edges[i + 1] = aux;
		if (op)op->count();
		return(i + 1);
	}

	void quickSort(Edge** edges, int l, int r, Operation* op) {
		if (l >= r) {
			return;
		}
		int i = partition(edges, l, r, op);
		quickSort(edges, l, i - 1, op);
		quickSort(edges, i+1, r, op);
	}

	void sortEdges(Graph* graph, Operation* op) {
		quickSort(graph->edges, 0, graph->size - 1, op);
	}

	Edge* kruskal(Graph* graph, int* mstSize, Operation* opFind, Operation* opUnion, Operation* opMake)
	{
		sortEdges(graph, nullptr);
		Node** nodes = (Node**)malloc(sizeof(Node*) * graph->numVertices);
		Edge* result = (Edge*)malloc(sizeof(Edge) * graph->numVertices);
		for (int i = 0; i < graph->numVertices; i++) {
			nodes[i] = makeSet(i, opMake);
		}
		for (int j = 0; j < graph->size; j++) {
			if (*mstSize >= graph->numVertices - 1) {
				break;
			}
			Edge* e = graph->edges[j];
			Node* u = findSet(nodes[e->src], opFind);
			Node* v = findSet(nodes[e->dest], opFind);
			if (u != v) {
				result[*mstSize]=*e;
				(*mstSize)++;
				link(u, v, opUnion);
			}
		}
		for (int i = 0; i < graph->numVertices; i++) {
			free(nodes[i]);
		}
		free(nodes);
		return result;
	}

	Graph* createGraph(int numVertices, int numEdges)
	{
		if (numEdges < numVertices - 1) {
			printf("too many vertices.\n");
			return nullptr;
		}

		if (numEdges > numVertices * (numVertices - 1) / 2) {
			printf("too many edges.\n");
			return nullptr;
		}

		Graph* graph = (Graph*)malloc(sizeof(Graph));
		graph->numVertices = numVertices;
		graph->size = numEdges;
		graph->edges = (Edge**)malloc(sizeof(Edge*) * numEdges);
		bool** adj = (bool**)malloc(sizeof(bool*) * numVertices);

		for (int i = 0; i < numVertices; i++) {
			adj[i] = (bool*)calloc(numVertices, sizeof(bool));//calloc pt a umple cu zerouri
		}

		for (int i = 0; i < numVertices - 1; i++) {
			graph->edges[i] = (Edge*)malloc(sizeof(Edge));
			int u = rand() % (i + 1);
			int v = i + 1;
			graph->edges[i]->src = u;
			graph->edges[i]->dest = v;
			graph->edges[i]->cost = rand() % 100 + 1;
			adj[u][v] = true;
			adj[v][u] = true;//undirected
		}

		for (int i = numVertices - 1; i < numEdges; i++) {
			int u = rand() % numVertices;
			int v = rand() % numVertices;
			if (u == v || adj[u][v]) {
				i--;
				continue;//tries another pair
			}
			graph->edges[i] = (Edge*)malloc(sizeof(Edge));
			graph->edges[i]->src = u;
			graph->edges[i]->dest = v;
			graph->edges[i]->cost = rand() % 100 + 1;
			adj[u][v] = true;
			adj[v][u] = true;
		}

		for (int i = 0; i < numVertices; i++) {
			free(adj[i]);
		}
		free(adj);
		return graph;
	}

	void freeGraph(Graph* graph) {
		if (!graph) {
			return;
		}
		for (int i = 0; i < graph->size; i++) {
			free(graph->edges[i]);
		}
		free(graph->edges);
		free(graph);
	}

	void demonstrate(int size)
	{
		Node** n=(Node**)malloc(sizeof(Node*)*size);
		for (int i = 0; i < size; i++) {
			n[i] = makeSet(i, nullptr);
		}
		printf("Contents of the sets, element and its representative:\n");
		for (int i = 0; i < size; i++) {
			printf("%d, %d\n", i, findSet(n[i])->key);
		}
		unionSets(n[0], n[1]);
		unionSets(n[2], n[3]);
		unionSets(n[1], n[2]);
		unionSets(n[4], n[5]);
		unionSets(n[6], n[7]);
		printf("Unions are:\n");
		for (int i = 0; i < size; i++) {
			printf("%d, %d\n", i, findSet(n[i])->key);
		}
		printf("5 finds are:\n");
		for (int i = 3; i < 8; i++) {
			printf("%d's set is %d\n", i, findSet(n[i])->key);
		}

		Graph* graph = createGraph(5, 9);
		printf("Edges of the created graph are:\n");
		for (int i = 0; i < graph->size; i++) {
			printf("source:%d, destination:%d, cost:%d\n", graph->edges[i]->src,
				graph->edges[i]->dest, graph->edges[i]->cost);
		}
		int mstSize = 0;
		Edge* e = kruskal(graph, &mstSize);
		printf("Chosen edges after kruskal are:\n");
		for (int i = 0; i < mstSize; i++) {
			printf("source:%d, destination:%d, cost:%d\n", e[i].src, e[i].dest, e[i].cost);
		}
		free(e);
		freeGraph(graph);

		for (int i = 0; i < size; i++) {
			free(n[i]);
		}
		free(n);
	}

	void performance(Profiler& profiler)
	{
		for (int n = 100; n <= 10000; n += 100) {
			Operation opFind = profiler.createOperation("findSet", n);
			Operation opUnion = profiler.createOperation("union", n);
			Operation opMake = profiler.createOperation("makeSet", n);
			Graph* g = createGraph(n, 4 * n);
			int mstSize = 0;
			Edge* mst = kruskal(g, &mstSize, &opFind, &opUnion, &opMake);
			free(mst);
			freeGraph(g);
		}
		profiler.createGroup("kruskal_op", "findSet", "union", "makeSet");
	}

	TEST_CASE("Disjoint Sets Operations")
	{
		SECTION("MAKE_SET") {
			Node* x = makeSet(1, nullptr);
			REQUIRE(x->key == 1);
			REQUIRE(x->rank == 0);
			REQUIRE(x->p == nullptr);
			free(x);
		}

		SECTION("FIND_SET") {
			Node* a = makeSet(1, nullptr);
			Node* b = makeSet(2, nullptr);
			REQUIRE(findSet(a, nullptr) == a);
			unionSets(a, b, nullptr);
			REQUIRE(findSet(a, nullptr) == findSet(b, nullptr));
			free(a);
			free(b);
		}

		SECTION("UNION") {
			Node* a = makeSet(1, nullptr);
			Node* b = makeSet(2, nullptr);
			Node* c = makeSet(3, nullptr);
			REQUIRE(findSet(a, nullptr) != findSet(b, nullptr));
			unionSets(a, b, nullptr);
			REQUIRE(findSet(a, nullptr) == findSet(b, nullptr));
			REQUIRE(findSet(a, nullptr) != findSet(c, nullptr));
			REQUIRE(findSet(b, nullptr) != findSet(c, nullptr));
			free(a);
			free(b);
			free(c);
		}

		SECTION("KRUSKAL") {
			Graph* g = (Graph*)malloc(sizeof(Graph));
			g->numVertices = 3;
			g->size = 3;
			g->edges = (Edge**)malloc(sizeof(Edge*) * 3);
			int d[3][3] = { {0, 1, 3}, {1, 2, 1}, {0, 2, 2} };
			for (int i = 0; i < 3; i++) {
				g->edges[i] = (Edge*)malloc(sizeof(Edge));
				g->edges[i]->src = d[i][0];
				g->edges[i]->dest = d[i][1];
				g->edges[i]->cost = d[i][2];
			}
			int mstSize = 0;
			Edge* mst = kruskal(g, &mstSize, nullptr, nullptr);
			REQUIRE(mstSize == 2);
			REQUIRE(mst[0].cost + mst[1].cost == 3);
			free(mst);
			freeGraph(g);
		}
	}

} // namespace lab08

