/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
*
* AVERAGE CASE
* Graph 1 - k has fixed values (5,10,100) and n varies from 100 to 10000
* For every fixed k, the total number of operations grows linearly with n; as k is larger the line of the graph goes higher because each
* of the n elements is extracted from the heap, so a heapify is needed => O(logk)
* 
* Graph 2 - n has a fixed value of 10000 and k varies from 10 to 500
* The number of operations grows quickly and then flattens taking the form of a logarithmic function.
* Merging k sorted lists with a min-heap results in a O(nlogk)
* 
*/

#include "merge_lists.h"

#include "catch2.hpp"

#include <iostream>

#define left(i) (2*i+1)
#define right(i) (2*i+2)
#define parent(i) ((i-1)/2)

namespace lab04
{

	NodeT* create_node(int value) 
	{
		NodeT* node = (NodeT*)malloc(sizeof(NodeT));
		node->next = nullptr;
		node->value = value;
		return node;
	}

	ListT* create_list(int* values, int n) 
	{
		ListT* list = (ListT*)malloc(sizeof(ListT));
		list->first = nullptr;
		list->last = nullptr;
		if (values == nullptr) {
			return list;
		}
		else {
			for (int i = 0; i < n;i++) {
				NodeT* node = create_node(values[i]);
				insert_last(list, node);
			}
				return list;
		}
		return NULL;
	}

	NodeT* remove_first(ListT* list) 
	{
		if (is_empty(list) == true) {
			return NULL;
		}
		else {
			NodeT* aux = list->first;
			list->first = list->first->next;
			aux->next = NULL;
			if (is_empty(list)) {
				list->last = NULL;
			}
			return aux;
		}
		return NULL;
	}

	void insert_last(ListT* list, NodeT* node) {
		if (is_empty(list)) {
			list->first = node;
			list->last = node;
		}
		else {
			list->last->next = node;
			list->last = node;
		}
	}

	void print_list(ListT* list)
	{
		if (is_empty(list)) {
			printf("List is empty or NULL.\n");
			return;
		}
		else {
			printf("The contents of the list is: ");
			NodeT* currentNode = list->first;
			while (currentNode != nullptr) {
				printf("%d ", currentNode->value);
				currentNode = currentNode->next;
			}
			printf("\n");
		}
	}

	bool is_empty(ListT* list)
	{
		if (list==nullptr || list->first == nullptr)
			return true;
		else
			return false;
	}

	void destroy_list(ListT** list)
	{
		if (list == nullptr || *list == nullptr) {
			return;
		}
		NodeT* currentNode = (*list)->first;
		while (currentNode != nullptr) {
			NodeT* next = currentNode->next;
			free (currentNode);
			currentNode = next;
		}
		free(*list);
		*list = nullptr;
	}

	ListT** generate_k_sorted_lists(int n, int k)
	{
		ListT** lists = (ListT**)malloc(k * sizeof(ListT*));
		int size = n / k;
		int remainder = n % k;
		for (int i = 0; i < k; i++) {
			int currentSize = 0;
			if (i == k - 1) {
				currentSize = size + remainder;
			}
			else {
				currentSize = size;
			}
			int* values = (int*)malloc(currentSize * sizeof(int));
			if (currentSize > 0 && values != nullptr) {
				values[0] = rand() % 100;
				for (int j = 1; j < currentSize; j++) {
					values[j] = values[j - 1] + rand() % 10 + 1;
				}
			}
			lists[i] = create_list(values, currentSize);
			free(values);
		}
		return lists;
	}

	ListT* merge_2_lists(ListT* list_A, ListT* list_B)
	{
		ListT* res = (ListT*)malloc(sizeof(ListT));
		res->first = nullptr;
		res->last = nullptr;
		int cnt = 0;
		while (is_empty(list_A) == false && is_empty(list_B) == false) {
			NodeT* smallNode = nullptr;	
			if (list_A->first->value <= list_B->first->value) {
				smallNode = remove_first(list_A);
			}
			else {
				smallNode = remove_first(list_B);
			}
			insert_last(res, smallNode);
		}
		while (is_empty(list_A) == false) {
			insert_last(res, remove_first(list_A));
		}
		while (is_empty(list_B) == false) {
			insert_last(res, remove_first(list_B));
		}
		return res;
	}

	void min_heapify(ListT* lists[], int size, int i, Operation *op)
	{
		int smallest = i;
		if (left(i) < size && lists[left(i)]->first->value < lists[smallest]->first->value) {
			smallest = left(i);
		}
		if (op && left(i) < size)op->count();
		if (right(i) < size && lists[right(i)]->first->value < lists[smallest]->first->value) {
			smallest = right(i);
		}
		if (op && right(i) < size)op->count();
		if (smallest != i) {
			ListT* aux = lists[i];
			if (op) op->count();
			lists[i] = lists[smallest];
			if (op) op->count();
			lists[smallest] = aux;
			if (op) op->count();
			min_heapify(lists, size, smallest, op);
		}
	}

	void build_heap_buttomup(ListT* lists[], int size, Operation* op)
	{
		for (int i = size / 2 - 1; i >= 0; i--) {
			min_heapify(lists, size, i, op);
		}
	}

	ListT* merge_k_lists(ListT* lists[], int size, Operation* op)
	{
		ListT* res = (ListT*)malloc(sizeof(ListT));
		res->first = nullptr;
		res->last = nullptr;
		ListT** heap = (ListT**)malloc(size * sizeof(ListT*));
		int cnt = 0;
		for (int i = 0; i < size; i++) {
			if (is_empty(lists[i])==false) {
				heap[cnt++] = lists[i];
				if(op)op->count();
			}
		}
		build_heap_buttomup(heap, cnt, op);
		while (cnt > 0) {
			ListT* minList = heap[0];
			NodeT* node = remove_first(minList);
			insert_last(res, node);
			if (op)op->count();
			if (is_empty(minList)) {
				heap[0] = heap[cnt - 1];
				if (op)op->count();
				cnt--;
			}
			if (cnt > 0) {
				min_heapify(heap, cnt, 0, op);
			}
		}
		free(heap);
		return res;
	}

	bool IsListSorted(ListT* list) {
		if (is_empty(list)) {
			return false;
		}
		NodeT* current = list->first;
		while (current->next != NULL) {
			if (current->value > current->next->value) {
				return false;
			}
			current = current->next;
		}
		return true;
	}

    void demonstrate(int n, int k)
    {
        //generation of k sorted lists and the merging of first 2
		ListT** lists2 = generate_k_sorted_lists(n, k);
		printf("The %d generated lists are:\n", k);
		for (int i = 0; i < k; i++) {
			print_list(lists2[i]);
		}
		ListT* result2 = merge_2_lists(lists2[0], lists2[1]);
		printf("After merging:\n");
		print_list(result2);
		printf("\n");
		destroy_list(&result2);
		for (int i = 0; i < k; i++) {
			destroy_list(&lists2[i]);
		}
		free(lists2);

		//merging the k sorted generated lists
		printf("The %d lists before merging are: \n", k);
		ListT** lists = generate_k_sorted_lists(n, k);
		for (int i = 0; i < k; i++) {
			print_list(lists[i]);
		}
		ListT* results = merge_k_lists(lists, k, nullptr);
		printf("After merging:\n");
		print_list(results);
		destroy_list(&results);
		for (int i = 0; i < k; i++) {
			destroy_list(&lists[i]);
		}
		free(lists);
    }

    TEST_CASE("Merge lists")
    {
		//merging 2 randomly sorted lists
		ListT** lists2 = generate_k_sorted_lists(10, 2);
		ListT* sorted_list2 = merge_2_lists(lists2[0], lists2[1]);
		REQUIRE(IsListSorted(sorted_list2)==true);
		destroy_list(&lists2[0]);
		destroy_list(&lists2[1]);
		free(lists2);

		//merging k lists
		ListT** lists = generate_k_sorted_lists(1000, 100);
		ListT* sorted_list = merge_k_lists(lists, 100, nullptr);
		REQUIRE(IsListSorted(sorted_list)==true);
		destroy_list(&sorted_list);
		destroy_list(&sorted_list2);
		for (int i = 0; i < 100; i++) {
			destroy_list(&lists[i]);
		}
		free(lists);

    }

    void performance(Profiler& profiler, ListsCase whichCase)
    {
		if (whichCase == AVERAGE) {
			for (int attempts = 0; attempts < 5; attempts++) {
				int k_values[] = {5, 10, 100};
					for (int n = 100; n <= 10000; n += 100) {
						ListT** lists = generate_k_sorted_lists(n, k_values[0]);
						Operation op1 = profiler.createOperation("op_k1", n);
						ListT* sorted_list=merge_k_lists(lists, k_values[0], &op1);
						destroy_list(&sorted_list);
						for (int i = 0; i < k_values[0]; i++) {
							destroy_list(&lists[i]);
						}
						free(lists);
					}
					for (int n = 100; n <= 10000; n += 100) {
						ListT** lists = generate_k_sorted_lists(n, k_values[1]);
						Operation op2 = profiler.createOperation("op_k2", n);
						ListT* sorted_list = merge_k_lists(lists, k_values[1], &op2);
						destroy_list(&sorted_list);
						for (int i = 0; i < k_values[1]; i++) {
							destroy_list(&lists[i]);
						}
						free(lists);
					}
					for (int n = 100; n <= 10000; n += 100) {
						ListT** lists = generate_k_sorted_lists(n, k_values[2]);
						Operation op3 = profiler.createOperation("op_k3", n);
						ListT* sorted_list = merge_k_lists(lists, k_values[2], &op3);
						destroy_list(&sorted_list);
						for (int i = 0; i < k_values[2]; i++) {
							destroy_list(&lists[i]);
						}
						free(lists);
					}
			}
			profiler.divideValues("op_k1", 5);
			profiler.divideValues("op_k2", 5);
			profiler.divideValues("op_k3", 5);
			profiler.createGroup("operations_k", "op_k1", "op_k2", "op_k3");

			for (int attempts = 0; attempts < 5; attempts++) {
				int n = 10000;
				for (int k = 10; k <= 500; k+=10) {
					ListT** lists = generate_k_sorted_lists(n, k);
					Operation op = profiler.createOperation("op_n", k);
					ListT* sorted_list = merge_k_lists(lists, k, &op);
					destroy_list(&sorted_list);
					for (int i = 0; i < k; i++) {
						destroy_list(&lists[i]);
					}
					free(lists);
				}
			}
			profiler.divideValues("op_n", 5);
			profiler.createGroup("operations_n", "op_n");
		}
    }

} // namespace lab04
