/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
* 
* DETERMINATION OF THE THRESHOLD
* The size was fixed at the start in order to vary the threshold from 1 to 100. Both the operations graph and the execution time graph
* show the minimum to be at approximately 20. => threshold is selected to be 20 for the implementation of hybridized quicksort.
* 
* QUICKSORT
* Average case
* the pivot divides the array into aprox. proportional halves => O(NlogN)
* 
* Best case
* We construct the array in which the pivot lands in the middle of the array, splitting the problem repeatedly into 2 => O(NlogN) complexity
* 
* Worst case
* the array is descending in the worst case, the pivot being the last element => array is split into two unbalanced arrays with dimensions of
* n-1 and 0. => O(N^2)
* 
* QuickSort vs HeapSort (average case)
* both algorithms have complexities of O(NlogN) yet quickSort is a bit faster in terms of operations since heapSort swaps what is already ordered.
* 
* QuickSort vs HybridizedQS
* In terms of running time, hybridizedQS is a bit faster than the normal quickSort because insertionSort handles small arrays more efficiently thanks to
* insertion sort;
* In terms of operations, hybridizedQS is also a bit faster than quickSort, because redundant partitioning and swaps on tiny arrays are avoided with
* insertionSort.
*/

#include "quick_sort.h"

#include "catch2.hpp"

#include <iostream>

#define left(i) (2*i+1)
#define right(i) (2*i+2)
#define parent(i) ((i-1)/2)

namespace lab03
{
    void heapify(int* values, int n, int i, Operation* opAsg, Operation* opCmp) {
        int largest = i;
        if (left(i) < n && values[left(i)] > values[largest]) {
            largest = left(i);
        }
        if (opCmp && left(i) < n)opCmp->count();
        if (right(i) < n && values[right(i)] > values[largest]) {
            largest = right(i);
        }
        if (opCmp && right(i) < n)opCmp->count();
        if (largest != i) {
            int aux = values[i];
            if (opAsg) opAsg->count();
            values[i] = values[largest];
            if (opAsg) opAsg->count();
            values[largest] = aux;
            if (opAsg) opAsg->count();
            heapify(values, n, largest, opAsg, opCmp);
        }
    }

    void buildHeap_BottomUp(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        for (int i = n / 2 - 1; i >= 0; i--) {
            heapify(values, n, i, opAsg, opCmp);
        }
    }

    void heapSort(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        buildHeap_BottomUp(values, n, opAsg, opCmp);
        while (n > 1) {
            int aux = values[0];
            if (opAsg) opAsg->count();
            values[0] = values[n - 1];
            if (opAsg) opAsg->count();
            values[n - 1] = aux;
            if (opAsg) opAsg->count();
            n--;
            heapify(values, n, 0, opAsg, opCmp);
        }
    }

    void insertionSort(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        for (int j = 1; j < n; j++) {
            int buffer = values[j];
            if (opAsg) opAsg->count();
            int i = j - 1;
            while (i >= 0 && values[i] > buffer) {
                if (opCmp)opCmp->count();
                values[i + 1] = values[i];
                if (opAsg) opAsg->count();
                i = i - 1;
            }
            if (opCmp && i >= 0) opCmp->count();
            values[i + 1] = buffer;
            if (opAsg) opAsg->count();
        }
    }

    int partition(int* values, int n, int l, int r, Operation* opAsg, Operation* opCmp) {
        int pivot = values[r];
        if (opAsg)opAsg->count();
        int i = l - 1;
        for (int j = l; j <= r - 1; j++) {
            if (opCmp)opCmp->count();
            if (values[j] <= pivot) {
                i++;
                int aux = values[j];
                if (opAsg)opAsg->count();
                values[j] = values[i];
                if (opAsg)opAsg->count();
                values[i] = aux;
                if (opAsg)opAsg->count();
            }
        }
        int aux = values[r];
        if (opAsg)opAsg->count();
        values[r] = values[i+1];
        if (opAsg)opAsg->count();
        values[i+1] = aux;
        if (opAsg)opAsg->count();
        return (i + 1);
    }

    void quickSort(int* values, int n, int l, int r, Operation* opAsg, Operation* opCmp)
    {
        if (l >= r) {
            return;
        }
        int i = partition(values, n, l, r, opAsg, opCmp);
        quickSort(values, n, l, i - 1, opAsg, opCmp);
        quickSort(values, n, i + 1, r, opAsg, opCmp);
    }

    void hybridizedQuickSort(int* values, int n, int l, int r, int T, Operation* opAsg, Operation* opCmp)
    {
        if (r-l+1 <= T) {
            insertionSort(values+l, r-l+1, opAsg, opCmp);
            return;
        }
        int i = partition(values, n, l, r, opAsg, opCmp);
        hybridizedQuickSort(values, n, l, i - 1, T, opAsg, opCmp);
        hybridizedQuickSort(values, n, i + 1, r, T, opAsg, opCmp);
    }

    int quickSelect(int* values, int n, int l, int r, int k, Operation* opAsg, Operation* opCmp)
    {
        if (k > 0 && k <= r - l + 1) {
            int index = partition(values, n, l, r, opAsg, opCmp);
            if (index - l == k - 1) {
                return values[index];
            }
            if (index - l > k - 1) {
                return quickSelect(values, n, l, index - 1, k, opAsg, opCmp);
            }
            return quickSelect(values, n, index + 1, r, k - index + l - 1, opAsg, opCmp);
        }
		return 0;
    }

    void constr(int* values, int n, int l, int r, Operation* opAsg, Operation* opCmp) {
        if (l >= r) {
            return;
        }
        int mid = l + (r - l) / 2;
        constr(values, n, l, mid - 1, opAsg, opCmp);
        constr(values, n, mid + 1, r, opAsg, opCmp);
        int aux = values[mid];
        if (opAsg)opAsg->count();
        values[mid] = values[r];
        if (opAsg)opAsg->count();
        values[r] = aux;
        if (opAsg)opAsg->count();

    }

    void demonstrate(int size)
    {
        int* values = (int*)malloc(size * sizeof(int));
        int* values_original = (int*)malloc(size * sizeof(int));
        FillRandomArray(values_original, size, 0, 50, false, UNSORTED);
        printf("Initial array is:\n");
        for (int i = 0; i < size; i++) {
            printf("%d ", values_original[i]);
        }
        CopyArray(values, values_original, size);
        printf("\n");

        //heapSort
        printf("\n");
        printf("Array sorted using heapSort is:\n");
        heapSort(values, size);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        CopyArray(values, values_original, size);
        printf("\n");

        //quickSort
        printf("\n");
        printf("Array sorted using quickSort is:\n");
        quickSort(values, size, 0, size-1);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        CopyArray(values, values_original, size);
        printf("\n");

        //hybridizedQuickSort
        int T = 20;
        printf("\n");
        printf("Array sorted using hybridized quickSort is:\n");
        hybridizedQuickSort(values, size, 0, size - 1, T);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        CopyArray(values, values_original, size);
        printf("\n");

        //quickSelect
        printf("\n");
        int k = (rand() % size) + 1;
        printf("%d-th smallest element is: %d\n", k, quickSelect(values, size, 0, size-1, k));
        printf("\n");
    }

    TEST_CASE("Quick sort")
    {
           int data[100];
           
           //heapsort
           FillRandomArray(data, 100);
           heapSort(data, 100);
           REQUIRE(IsSorted(data, 100));

           //quickSort
           FillRandomArray(data, 100);
           quickSort(data, 100, 0, 99);
           REQUIRE( IsSorted(data, 100) );

           //hybridizedQuickSort
           int T = 20;
           FillRandomArray(data, 100);
           hybridizedQuickSort(data, 100, 0, 99, T);
           REQUIRE(IsSorted(data, 100));

           //quickSelect
           int k = (rand() % 100) + 1;//indexed from 1 so we add 1
           FillRandomArray(data, 100);
           int element=quickSelect(data,100,0,99,k);
           quickSort(data, 100, 0, 99);
           REQUIRE(element == data[k-1]);
    }

    void performance(Profiler& profiler, AnalysisCase whichCase, bool verify_threshold)
    {
        int values[10000];
        int valuesOriginal[10000];
        if (whichCase == AVERAGE) {
            if (verify_threshold == true) {
                //in order to find the threshold
                int size = 10000;
                for (int attempts = 0; attempts < 5; attempts++) {
                    FillRandomArray(valuesOriginal, size, 10, 50000, false, UNSORTED);
                    for (int T = 1; T <= 100; T += 1) {
                        CopyArray(values, valuesOriginal, size);
                        Operation opAsgHQSthreshold = profiler.createOperation("hqsAsg_threshold", T);
                        Operation opCmpHQSthreshold = profiler.createOperation("hqsCmp_threshold", T);
                        hybridizedQuickSort(values, size, 0, size - 1, T, &opAsgHQSthreshold, &opCmpHQSthreshold);
                    }
                }
                    profiler.divideValues("hqsAsg_threshold", 5);
                    profiler.divideValues("hqsCmp_threshold", 5);
                    profiler.addSeries("threshold_op", "hqsAsg_threshold", "hqsCmp_threshold");
                
            }
            else {
                int T = 20;
                for (int attempts = 0; attempts < 5; attempts++) {
                    for (int size = 100; size <= 10000; size += 100) {
                        FillRandomArray(valuesOriginal, size, 10, 50000, false, UNSORTED);

                        //quickSort
                        CopyArray(values, valuesOriginal, size);
                        Operation opAsgQS = profiler.createOperation("qsAsg", size);
                        Operation opCmpQS = profiler.createOperation("qsCmp", size);
                        quickSort(values, size, 0, size - 1, &opAsgQS, &opCmpQS);

                        //hybridizedQuickSort
                        CopyArray(values, valuesOriginal, size);
                        Operation opAsgHQS = profiler.createOperation("hqsAsg", size);
                        Operation opCmpHQS = profiler.createOperation("hqsCmp", size);
                        hybridizedQuickSort(values, size, 0, size-1, T, &opAsgHQS, &opCmpHQS);

                        //heapSort
                        CopyArray(values, valuesOriginal, size);
                        Operation opAsgH = profiler.createOperation("hAsg", size);
                        Operation opCmpH = profiler.createOperation("hCmp", size);
                        heapSort(values, size, &opAsgH, &opCmpH);
                    }
                }

                profiler.divideValues("qsAsg", 5);
                profiler.divideValues("qsCmp", 5);
                profiler.addSeries("qsOp", "qsAsg", "qsCmp");

                profiler.divideValues("hqsAsg", 5);
                profiler.divideValues("hqsCmp", 5);
                profiler.addSeries("hqsOp", "hqsAsg", "hqsCmp"); 

                profiler.divideValues("hAsg", 5);
                profiler.divideValues("hCmp", 5);
                profiler.addSeries("hOp", "hAsg", "hqsCmp");

                profiler.createGroup("operations_quickSort_avg", "qsOp");
                profiler.createGroup("operations_heapSort_quickSort_avg", "qsOp", "hOp");
                profiler.createGroup("operations_quickSort_hybridizedQuickSort_avg", "qsOp", "hqsOp");
            }
        }
        else if (whichCase == BEST) {
            int T = 20;
            for (int size = 100; size <= 10000; size += 100) {
                FillRandomArray(valuesOriginal, size, 10, 50000, false, ASCENDING);
                //quickSort
                CopyArray(values, valuesOriginal, size);
                Operation opAsgQS = profiler.createOperation("qsAsg", size);
                Operation opCmpQS = profiler.createOperation("qsCmp", size);
                constr(values, size, 0, size - 1, &opAsgQS, &opCmpQS);//constructing the array for the best case
                quickSort(values, size, 0, size - 1, &opAsgQS, &opCmpQS);
            }
            profiler.addSeries("quickSortOp_best", "qsAsg", "qsCmp");

        }
        else {
            for (int size = 100; size <= 10000; size += 100) {
                int T = 20;
                FillRandomArray(valuesOriginal, size, 10, 50000, false, DESCENDING);
                //quickSort
                CopyArray(values, valuesOriginal, size);
                Operation opAsgQS = profiler.createOperation("qsAsg", size);
                Operation opCmpQS = profiler.createOperation("qsCmp", size);
                quickSort(values, size, 0, size-1, &opAsgQS, &opCmpQS);

            }
            profiler.addSeries("quickSortOp_worst", "qsAsg", "qsCmp");
        }
    }

    void benchmark(Profiler& profiler, AnalysisCase whichCase, bool verify_threshold)
    {
        int nr_tests = 100;
        int copy[10000];
        int array_original[10000];
        if (verify_threshold == true) {
            //setting fixed size to measure runtime vor different T thresholds
            int size = 10000;
            FillRandomArray(array_original, size, 10, 50000, false, UNSORTED);
            for (int T = 1; T <= 100; T += 1) {
                profiler.startTimer("hybridized_threshold", T);
                for (int test = 0; test <= nr_tests; test++) {
                    CopyArray(copy, array_original, size);
                    hybridizedQuickSort(copy, size, 0, size - 1, T, nullptr, nullptr);
                }
                profiler.stopTimer("hybridized_threshold", T);
            }
            profiler.showReport();
        }
        else {
            int T = 20;
            nr_tests = 1000;
            for (int size = 1000; size <= 10000; size += 1000) {
                FillRandomArray(array_original, size, 10, 50000, false, UNSORTED);
                profiler.startTimer("quickSort", size);
                for (int test = 0; test < nr_tests; test++) {
                    CopyArray(copy, array_original, size);
                    quickSort(copy, size, 0, size-1, nullptr, nullptr);
                }
                profiler.stopTimer("quickSort", size);

                profiler.startTimer("hybridizedQuickSort", size);
                for (int test = 0; test < nr_tests; test++) {
                    CopyArray(copy, array_original, size);
                    hybridizedQuickSort(copy,size,0,size-1, T, nullptr, nullptr);
                }
                profiler.stopTimer("hybridizedQuickSort", size);

            }
            profiler.createGroup("total_runtime", "quickSort", "hybridizedQuickSort");
            profiler.showReport();
        }
    }

} // namespace lab03
