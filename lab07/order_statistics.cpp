#include "order_statistics.h"
#include "catch2.hpp"
#include <iostream>
#include "Profiler.h"

extern Profiler profiler;

/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
*
* Building the tree is done with a divide and conquer function.
* 
* osSelect uses the size of the left subtree to go left or right in order to find the i-th element(element of rank i) in the tree.
* osDelete then takes the selected node, decrements the size of the ancestors that i-th node has, then removes it with the BST deletion
* (if the node has two children, it takes the inorder successor to maintain the BST property).
* 
* Chart interpretation
* Build is linear(5n), because each node is created only once and it counts 5 operations per node.
* Select and Delete have n operations that each take log(n) => O(nlog(n)).
* Delete is above Select because deletion searches by key, may look for the successor, updates the sizes of ancestors and rewires pointers.
* for large n, build is a single pass while select and delete perform n operations (while(node!=nullptr))
*/

namespace lab07
{

	OS_Node* buildTree(int* a, int l, int r, OS_Node* parent, Operation* op)
	{
		if (l > r) {
			return nullptr;
		}
		int m = (l + r) / 2;
		OS_Node* root = (OS_Node*)malloc(sizeof(OS_Node));
		root->parent = parent;
		if (op)op->count();
		root->key = a[m];
		if (op)op->count();
		root->size = r - l + 1;
		if (op)op->count();
		root->left = buildTree(a, l, m - 1, root, op);
		if (op)op->count();
		root->right = buildTree(a, m + 1, r, root, op);
		if (op)op->count();
		return root;
	}

	OS_Node* osSelect(OS_Node* root, int i, Operation* op)
	{
		if (root == nullptr) {
			return root;
		}

		int rank = 0;
		if (op)op->count();
		if (root->left != nullptr) {
			rank = root->left->size;
			if (op)op->count();
		}
		if (op)op->count();
		if (rank == i) {
			return root;
		}
		if (op)op->count();
		if (rank > i) {
			return osSelect(root->left, i, op);
		}
		return osSelect(root->right, i - rank - 1, op);
	}

	OS_Node* findMin(OS_Node* root, Operation *op) {
		if (root == nullptr) {
			return nullptr;
		}
		while (root->left != nullptr) {
			root = root->left;
			if (op)op->count();
		}
		return root;
	}

	OS_Node* deleteBST(OS_Node* root, int i, Operation* op) {
		if (root == nullptr) {
			return nullptr;
		}

		if (op)op->count();
		if (root->key > i) {
			root->left = deleteBST(root->left, i, op);
			if (op)op->count();
			return root;
		}

		if (op)op->count();
		if (root->key < i) {
			root->right = deleteBST(root->right, i, op);
			if (op)op->count();
			return root;
		}

		//node found
		if (op)op->count();
		if (root->left == nullptr) {
			OS_Node* temp = root->right;
			if (op)op->count();
			if (op)op->count();
			if (temp != nullptr) {
				temp->parent = root->parent;
				if (op)op->count();
			}
			free(root);
			return temp;
		}

		if (op)op->count();
		if (root->right == nullptr) {
			OS_Node* temp = root->left;
			if (op)op->count();
			if (op)op->count();
			if (temp != nullptr) {
				if (op)op->count();
				temp->parent = root->parent;
			}
			free(root);
			return temp;
		}

		//two children, find inorder successor
		OS_Node* temp = findMin(root->right, op);
		if (op)op->count();
		root->key = temp->key;
		if (op)op->count();
		root->right = deleteBST(root->right, temp->key, op);
		if (op)op->count();
		return root;
	}

	void decAncestors(OS_Node* node, Operation* op) {
		if (node == nullptr) {
			return;
		}
		node->size--;
		if (op)op->count();
		decAncestors(node->parent, op);
	}

	OS_Node* osDelete(OS_Node* root, int i, Operation* op)
	{
		if (root == nullptr ) {
			return nullptr;
		}
		if (i >= root->size || i < 0) {
			return root;
		}

		OS_Node* node = osSelect(root, i, nullptr);//calls it with nullptr so operations are not counted again in the delete series
		//in terms of comparisons(its counted in the select series separately)
		if (node == nullptr) {
			return root;
		}

		if (op)op->count();
		if (node->right != nullptr && node->left != nullptr) {
			if (op)op->count();
			decAncestors(findMin(node->right, op), op);
		}
		else {
			decAncestors(node, op);
		}
		return deleteBST(root, node->key, op);
	}

	void helper(OS_Node* root, int depth) {
		if (root == nullptr) {
			return;
		}
		
		for (int i = 0; i < depth; i++) {
			printf("\t");
		}
		printf("%d, %d\n", root->key, root->size);
		helper(root->left, depth + 1);
		helper(root->right, depth + 1);
	}

	void prettyPrint(OS_Node* root)
	{
		if (root == nullptr) {
			printf("Root required\n");
			return;
		}
		helper(root, 0);
	}

	void freeTree(OS_Node* root) {
		if (root == nullptr) {
			return;
		}
		freeTree(root->left);
		freeTree(root->right);
		free(root);
	}

	void demo(int n)
	{
		int* a = (int*)malloc(sizeof(int) * n);
		FillRandomArray(a, n, 1, 11, true, ASCENDING);
		OS_Node* root=buildTree(a, 0, n - 1);
		printf("tree is:\n");
		prettyPrint(root);

		int i1 = rand() % n;
		int i2 = rand() % n;
		int i3 = rand() % n;
		OS_Node* select1=osSelect(root, i1);
		OS_Node* select2=osSelect(root, i2);
		OS_Node* select3=osSelect(root, i3);
		printf("Selected nodes: the %d-th element is %d, %d-th element is %d and %d-th element is %d.\n", 
			i1+1, select1->key, i2+1, select2->key, i3+1, select3->key);

		printf("Deleting 3 nodes after selection.\n");
		int t = 3;
		while (t-- && root!=nullptr) {
			int i = rand() % root->size;
			OS_Node* node=osSelect(root, i);
			printf("Tree after deletion of node %d, %d-th element:\n", node->key, i + 1);
			root = osDelete(root, i);
			prettyPrint(root);
		}
		freeTree(root);
		free(a);
	}

	void performance()
	{
		int values[10000];
		for (int attempts = 0; attempts < 5; attempts++) {
			FillRandomArray(values , 10000, 1, 10000, true, ASCENDING);
			for (int size = 100; size <= 10000; size+=100) {
				//build
				Operation opBuild = profiler.createOperation("opBuild", size);
				OS_Node* node=buildTree(values, 0, size - 1, nullptr, &opBuild);

				//select and delete
				Operation opSelect = profiler.createOperation("opSelect", size);
				Operation opDelete = profiler.createOperation("opDelete", size);
				while (node != nullptr) {
					int i = rand() % node->size;
					osSelect(node, i, &opSelect);
					node = osDelete(node, i, &opDelete);
				}

				freeTree(node);
			}
		}

		profiler.divideValues("opBuild", 5);
		profiler.divideValues("opSelect", 5);
		profiler.divideValues("opDelete", 5);
		profiler.createGroup("opTotal", "opBuild", "opSelect", "opDelete");
	}

	TEST_CASE("Order Statistics Tree")
	{
		// TODO: Implement unit tests for the Order Statistics Tree
		// Use REQUIRE( [condition] ); to perform checks.

		SECTION("BUILD TREE") {
			int n = 11;
			int* a = (int*)malloc(sizeof(int) * n);
			FillRandomArray(a, n, 1, 11, true, ASCENDING);
			OS_Node* root = buildTree(a, 0, n - 1);
			REQUIRE(root != nullptr);
			REQUIRE(root->size == n);
			freeTree(root);
			free(a);
		}
		SECTION("OS SELECT") {
			int n = 11;
			int* a = (int*)malloc(sizeof(int) * n);
			FillRandomArray(a, n, 1, 11, true, ASCENDING);
			OS_Node* root = buildTree(a, 0, n - 1);
			for (int i = 0; i < n; i++) {
				REQUIRE(osSelect(root, i)->key == i + 1);
			}
			freeTree(root);
			free(a);
        }
		SECTION("OS DELETE") {
			int n = 11;
			int* a = (int*)malloc(sizeof(int) * n);
			FillRandomArray(a, n, 1, 11, true, ASCENDING);
			OS_Node* root = buildTree(a, 0, n - 1);
			for (int i = n; i > 0; i--) {
				REQUIRE(root->size==i);
				root = osDelete(root, 0);
			}
			REQUIRE(root == nullptr);
			freeTree(root);
			free(a);
        }
	}

} // namespace lab07
