#include "multiway.h"

#include "catch2.hpp"
#include <iostream>

/*
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
*
* Traversals for binary tree are inorder for both iterative and recursive versions.
* recursive: left call, print the key, right call (left,root,right) => O(n); memory used will be O(h) where h is the height of the tree
* iterative: directions are used, where d=1 (arrived from parent), d=2 (returned from left subtree), d=3 (returned from right subtree);
* the key is printed when entering state 2 since it is inorder => O(n)
* 
* Transformations and pretty prints
* The root will be printed first after which each level under it is indented by one more tab.
* R1:
* Nodes are labelled from one so the nodes at position i will have the key i+1. No tree is built, a walk through the parent array keeps
* a current node and the depth along with the position where the search resumes. it steps back when to the parent when the node doesnt have
* anymore children.
* R2:
* Each node has a key, a size and an array of children
* When printing recursion takes place over the child array, depth+1 for each child
* R3:
* Each node has a key, a first child and a next sibling pointer.
* Recursion takes place over the sibling chain when printing; firstChild is a level down (depth+1), nextSibling stays on the same one
* 
* T1:
* The n nodes are created, after which children of each node are counted so that we can allocate constant memory for every child with its exact
* size. Then the arrays are filled, size is reset to 0. Counting is used to prevent reallocating that would give n^2 for worst case when there are
* n-1 children to the root. => time complexity O(n) since every pass is a loop over n.
* 
* T2:
* each R2 node is transformed using a recursive call: creating the R3 node, setting the firstChild pointer to null; other
* children are linked through nextSibling pointer to the last node of the chain. Time O(n).
* 
*/

namespace lab06
{
    struct MultiWayTreeNode
    {
        int key;
        MultiWayTreeNode** childNodes;
        int size;
    };

    struct BinaryTreeNode
    {
        int key;
        BinaryTreeNode* firstChild;
        BinaryTreeNode* nextSibling;
    };

    void recursiveTraversal(TreeNode* root)
    {   
        if (root == nullptr) {
            return;
        }
        recursiveTraversal(root->left);
        printf("%d ", root->key);
        recursiveTraversal(root->right);
    }

    void iterativeTraversal(TreeNode* root)
    {
        if (root == nullptr) {
            return;
        }
        TreeNode* node = root;
        int d = 1;
        do {
            if (d == 1) {
                if (node->left != nullptr) {
                    node = node->left;
                }
                else {
                    d = 2;
                }
            }
            if (d == 2) {
                printf("%d ", node->key);
                if (node->right != nullptr) {
                    node = node->right;
                    d = 1;
                }
                else {
                    d = 3;
                }
            }
            if (d == 3) {
                if (node->parent != nullptr) {
                    if (node == node->parent->left) {
                        d = 2;
                    }
                    node = node->parent;
                }
            }
        } while (node!=root || d!=3);
    }

    void prettyPrintR1(const int* parentArray, int n)
    {
        int root = -1;
        for (int i = 0; i < n; i++) {
            if (parentArray[i] == -1) {
                printf("%d\n", i + 1);
                root = i;
                break;
            }
        }
        if (root == -1) {
            printf("Root node is required.\n");
            return;
        }

        int depth = 0;
        int search = 0;
        int currentParent = root;
        while (currentParent != -1) {
            int nextChild = -1;
            for (int i = search; i < n; i++) {
                if (parentArray[i] - 1 == currentParent) {
                    nextChild = i;
                    break;
                }
            }
            if (nextChild != -1) {
                depth++;
                for (int j = 0; j < depth; j++) {
                    printf("\t");
                }
                printf("%d\n", nextChild + 1);
                currentParent = nextChild;
                search = 0;
            }
            else {
                search = currentParent + 1;
                if (parentArray[currentParent] == -1) {
                    currentParent = -1;
                }
                else {
                    currentParent = parentArray[currentParent] - 1;
                }
                depth--;
            }
        }
    }

    void helperR2(MultiWayTreeNode* node, int depth)
    {
        if (node == nullptr) {
            return;
        }
        for (int i = 0; i < depth; i++) {
            printf("\t");
        }
        printf("%d\n", node->key);

        for (int i = 0; i < node->size; i++) {
            helperR2(node->childNodes[i], depth + 1);
        }
    }

    void prettyPrintR2(MultiWayTreeNode* root)
    {
        if (root == nullptr) {
            printf("Root node is required.\n");
            return;
        }
        helperR2(root, 0);
    }

    void helperR3(BinaryTreeNode* node, int depth) {
        if (node == nullptr) {
            return;
        }

        for (int i = 0; i < depth; i++) {
            printf("\t");
        }

        printf("%d\n", node->key);

        helperR3(node->firstChild, depth + 1);
        helperR3(node->nextSibling, depth);
    }

    void prettyPrintR3(BinaryTreeNode* root)
    {
        if (root == nullptr) {
            printf("Root node is required.\n");
            return;
        }

        helperR3(root, 0);
    }

    MultiWayTreeNode* transformR1toR2(const int* parentArray, int n)
    {
        MultiWayTreeNode** nodes = (MultiWayTreeNode**)malloc(sizeof(MultiWayTreeNode*)*n);
        for (int i = 0; i < n; i++) {
            nodes[i] = (MultiWayTreeNode*)malloc(sizeof(MultiWayTreeNode));
            nodes[i]->size = 0;
            nodes[i]->key = i + 1;
            nodes[i]->childNodes = nullptr;
        }

        for (int i = 0; i < n; i++) {
            if (parentArray[i] != -1) {
                nodes[parentArray[i] - 1]->size++;
            }
        }

        for (int i = 0; i < n; i++) {
            if (nodes[i]->size > 0) {
                nodes[i]->childNodes = (MultiWayTreeNode**)malloc(sizeof(MultiWayTreeNode*) * nodes[i]->size);
                nodes[i]->size = 0;
            }
        }

        MultiWayTreeNode* root = nullptr;
        for (int i = 0; i < n; i++) {
            if (parentArray[i] != -1) {
                MultiWayTreeNode* parent = nodes[parentArray[i] - 1];
                parent->childNodes[parent->size++] = nodes[i];
            }
            else {
                root = nodes[i];
            }
        }
        free(nodes);
        return root;
    }

    BinaryTreeNode* transformR2toR3(MultiWayTreeNode* root)
    {
        if (root == nullptr) {
            return nullptr;
        }

        BinaryTreeNode* node = (BinaryTreeNode*)malloc(sizeof(BinaryTreeNode));
        node->key = root->key;
        node->firstChild = nullptr;
        node->nextSibling = nullptr;

        if (root->size == 0) {
            return node;
        }
        else {
            node->firstChild = transformR2toR3(root->childNodes[0]);
            BinaryTreeNode* prev = node->firstChild;

            for (int i = 1; i < root->size; i++) {
                prev->nextSibling = transformR2toR3(root->childNodes[i]);
                prev = prev->nextSibling;
            }
        }
        return node;
    }

    TEST_CASE("Tree Representations and Transformations")
    {
        // The example from the readme: Π = {2, 7, 5, 2, 7, 7, −1, 5, 2}
        const int parentArray[] = { 2, 7, 5, 2, 7, 7, -1, 5, 2 };
        const int n = sizeof(parentArray) / sizeof(parentArray[0]);

        SECTION("Transformation R1 to R2 and Pretty Print R2") {
            MultiWayTreeNode* r2 = transformR1toR2(parentArray, n);
            REQUIRE(r2 != nullptr);
            REQUIRE(r2->key == 7);
            REQUIRE(r2->size == 3);
            REQUIRE(r2->childNodes[0]->key == 2);
            REQUIRE(r2->childNodes[0]->size == 3);
        }

        SECTION("Transformation R2 to R3 and Pretty Print R3") {
            MultiWayTreeNode* r2 = transformR1toR2(parentArray, n);
            BinaryTreeNode* r3 = transformR2toR3(r2);
            REQUIRE(r3 != nullptr);
            REQUIRE(r3->firstChild != nullptr);
            REQUIRE(r3->firstChild->key == 2);
            REQUIRE(r3->key == 7);
            REQUIRE(r3->nextSibling == nullptr);
            REQUIRE(r3->firstChild->nextSibling->key == 5);
        }
    }

} // namespace lab06
