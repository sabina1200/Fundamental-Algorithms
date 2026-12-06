/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
* 
* BuildHeap
* AVERAGE CASE
* Both bottomup and topdown grow linearly with n and have a complexity of O(n). However, bottomup is more efficient because it starts
* to heapify from the last node that is not a leaf up to the root rather than inserting elements one by one from top to bottom.
* WORST CASE
* On an ascending sorted input, bottomup maintains the O(n) complexity, while the topdown building method has now a complexity of
* O(nlog(n)) because every single element has to swim all the way up from the leaves up to the root.
* 
* Iterative and recursive sorting methods
* The two curves overlap eachother and have a complexity of O(n^2) in terms of assignments and comparisons.
* In terms of time complexity, the recursive method is significantly slower.
*/

#include "heap.h"

#include "catch2.hpp"

#include <iostream>

#define left(i) (2*i+1)
#define right(i) (2*i+2)
#define parent(i) ((i-1)/2)


namespace lab02
{
    void swim(int* values, int n, int i, Operation* opAsg, Operation* opCmp) {
        while (i>0 && values[i]>values[parent(i)]) {
            if (opCmp)opCmp->count();
            int aux=values[i];
            if (opAsg) opAsg->count();
            values[i] = values[parent(i)];
            if (opAsg) opAsg->count();
            values[parent(i)] = aux;
            if (opAsg) opAsg->count();
            i = parent(i);
        }
        if (opCmp && i > 0) opCmp->count();
    }

    void heapify(int* values, int n, int i, Operation* opAsg, Operation* opCmp) {
        int largest = i;
        if (left(i) < n && values[left(i)] > values[largest]) {
            largest = left(i);
        }
        if(opCmp && left(i)<n)opCmp->count();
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

    void iterativeSort(int* values, int n, Operation* opAsg, Operation* opCmp)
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

    void recursiveSort(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        if (n <= 1) {
            return;
        }
        recursiveSort(values, n - 1, opAsg, opCmp);
        int buffer = values[n-1];
        if (opAsg) opAsg->count();
        int i = n - 2;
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

    void buildHeap_BottomUp(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        for (int i = n / 2 - 1; i >= 0; i--) {
            heapify(values, n, i, opAsg, opCmp);
        }
    }

    void buildHeap_TopDown(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        for (int i = 1; i < n; i++) { // element 0 has no parent
            swim(values, n, i, opAsg, opCmp);
        }
    }

    void heapSort(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        buildHeap_BottomUp(values, n, opAsg, opCmp);
        while (n > 1) {
            int aux = values[0];
            if (opAsg) opAsg->count();
            values[0] = values[n-1];
            if (opAsg) opAsg->count();
            values[n-1] = aux;
            if (opAsg) opAsg->count();
            n--;
            heapify(values, n, 0, opAsg, opCmp);
        }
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

        //bottomup build heap
        printf("\n");
        printf("Bottomup build heap array is:\n");
        buildHeap_BottomUp(values, size);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        CopyArray(values, values_original, size);
        printf("\n");
        //topdown build heap
        printf("\n");
        printf("Topdown build heap array is:\n");
        buildHeap_TopDown(values, size);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        CopyArray(values, values_original, size);
        printf("\n");
        //iterative sort
        printf("\n");
        printf("Iteratively sorted array is:\n");
        iterativeSort(values, size);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        printf("\n");
        CopyArray(values, values_original, size);

        //recursive sort
        printf("\n");
        printf("Recursively sorted array is:\n");
        recursiveSort(values, size);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        printf("\n");
        CopyArray(values, values_original, size);

        //heap sort
        printf("\n");
        printf("Heap sorted array is:\n");
        heapSort(values, size);
        for (int i = 0; i < size; i++) {
            printf("%d ", values[i]);
        }
        printf("\n");

        free(values);
        free(values_original);
    }

    TEST_CASE("Heap methods")
    {
        // TODO: Write your unit tests here
        // Use REQUIRE( [condition] ); to perform checks
        // You can use the FillRandomArray to generate input data
        // and the IsSorted method to test the result of your sorting function.
        // For example:
           int data[100];
           FillRandomArray(data, 100);
           iterativeSort(data, 100);
           REQUIRE( IsSorted(data, 100) );

           FillRandomArray(data, 100);
           recursiveSort(data, 100);
           REQUIRE(IsSorted(data, 100));

           FillRandomArray(data, 100);
           heapSort(data, 100);
           REQUIRE(IsSorted(data, 100));
    }

    void performance(Profiler& profiler, AnalysisCase whichCase)
    {
        int values[10000];
        int valuesOriginal[10000];
        if (whichCase == AVERAGE) {
            for (int attempts = 0; attempts < 5; attempts++) {
                for (int size = 100; size <= 10000; size += 100) {
                    FillRandomArray(valuesOriginal, size, 10, 50000, false, UNSORTED);

                    //bottom-up build heap
                    CopyArray(values, valuesOriginal, size);
                    Operation opAsgBu = profiler.createOperation("buAsg", size);
                    Operation opCmpBu = profiler.createOperation("buCmp", size);
                    buildHeap_BottomUp(values, size, &opAsgBu, &opCmpBu);

                    //top-down build heap
                    CopyArray(values, valuesOriginal, size);
                    Operation opAsgTd = profiler.createOperation("tdAsg", size);
                    Operation opCmpTd = profiler.createOperation("tdCmp", size);
                    buildHeap_TopDown(values, size, &opAsgTd, &opCmpTd);
                }
            }

            profiler.divideValues("buAsg", 5);
            profiler.divideValues("buCmp", 5);
            profiler.addSeries("buOp", "buAsg", "buCmp");

            profiler.divideValues("tdAsg", 5);
            profiler.divideValues("tdCmp", 5);
            profiler.addSeries("tdOp", "tdAsg", "tdCmp");

            profiler.createGroup("BuildHeap_Average", "buOp", "tdOp");

        }
        else if (whichCase == BEST) {
        }
        else {
            for (int size = 100; size <= 10000; size += 100) {

                FillRandomArray(valuesOriginal, size, 10, 50000, false, DESCENDING);

                //iterative sort
                CopyArray(values, valuesOriginal, size);
                Operation opAsgIt = profiler.createOperation("itAsg", size);
                Operation opCmpIt = profiler.createOperation("itCmp", size);
                iterativeSort(values, size, &opAsgIt, &opCmpIt);

                //recursive sort
                CopyArray(values, valuesOriginal, size);
                Operation opAsgRec = profiler.createOperation("recAsg", size);
                Operation opCmpRec = profiler.createOperation("recCmp", size);
                recursiveSort(values, size, &opAsgRec, &opCmpRec);

                FillRandomArray(valuesOriginal, size, 10, 50000, false, ASCENDING);

                //bottom-up build heap
                CopyArray(values, valuesOriginal, size);
                Operation opAsgBU = profiler.createOperation("buAsg", size);
                Operation opCmpBU = profiler.createOperation("buCmp", size);
                buildHeap_BottomUp(values, size, &opAsgBU, &opCmpBU);

                //top-down build heap
                CopyArray(values, valuesOriginal, size);
                Operation opAsgTD = profiler.createOperation("tdAsg", size);
                Operation opCmpTD = profiler.createOperation("tdCmp", size);
                buildHeap_TopDown(values, size, &opAsgTD, &opCmpTD);

            }
            profiler.addSeries("itOp", "itAsg", "itCmp");
            profiler.addSeries("recOp", "recAsg", "recCmp");

            profiler.createGroup("Total_Operations", "itOp", "recOp");

            profiler.addSeries("buOp", "buAsg", "buCmp");
            profiler.addSeries("tdOp", "tdAsg", "tdCmp");
            profiler.createGroup("BuildHeap_Worst", "buOp", "tdOp");
        }
    }

    void benchmark(Profiler& profiler, AnalysisCase whichCase)
    {
        int nr_tests = 100;
        int copy[10000];
        int array_original[10000];
        for (int size = 100; size <= 1000; size+=100) {
            FillRandomArray(array_original, size, 10, 50000, false, DESCENDING);
            profiler.startTimer("iterative", size);
            for (int test = 0; test < nr_tests; test++) {
                CopyArray(copy,array_original,size);
                iterativeSort(copy, size);
            }
            profiler.stopTimer("iterative", size);

            profiler.startTimer("recursive", size);
            for (int test = 0; test < nr_tests; test++) {
                CopyArray(copy, array_original,size);
                recursiveSort(copy, size);
            }
            profiler.stopTimer("recursive", size);

        }
        profiler.createGroup("Time_Comparison", "iterative", "recursive");
        profiler.showReport();
    }

} // namespace lab02
