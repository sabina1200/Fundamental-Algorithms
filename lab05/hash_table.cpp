/**
* @author Buta Sabina
* @group 30422
*
* Personal interpretation
*
* There are 5 attempts with 3000 searches per run, 1500 for found elements and 1500 for not found. Deleted slots are marked with
* an id of -1 and insertion may reuse them.
* The effort grows with the filling factor, slowly for found elements (about 2 accesses at 0.8 filling factor and 4 at 0.99)
* and much faster for not found elements(about 5 at 0.8 and 96 at 0.99). Not found searches cost more because they only stop at
* an empty slot while found searches stop when the key is met.
* After deletion, found effort is the same, while the effort for not found elements stays high. 
* Search treats deleted slots as occupied and the table behaves as if it was still almost full.
* 
*/

#include "hash_table.h"
#include "Profiler.h"
#include "catch2.hpp"

#include <iostream>

const int c1 = 5;
const int c2 = 7;

namespace lab05
{
    struct HashTable
    {
        int N;
        Entry** values;
    };

    HashTable* createHashTable(int size)
    {
        HashTable* hashTable = (HashTable*)malloc(sizeof(HashTable));
        hashTable->N = size;
        hashTable->values = (Entry**)malloc(size * sizeof(Entry*));
        for (int i = 0; i < size; i++) {
            hashTable->values[i] = nullptr;
        }
        return hashTable;
    }

	void destroyHashTable(HashTable* table)
    {
        if (table == nullptr) {
            return;
        }
        for (int i = 0; i < table->N; i++) {
            free(table->values[i]);
        }
        free(table->values);
        free(table);
        return;
    }

    int hashFunction(int key, int i, int c1, int c2, int n) {
        return((key + c1 * i + c2 * i * i) % n);
    }

    bool insert(HashTable* table, int id, const char* name)
    {
        if (table == nullptr) {
            return false;
        }

        Entry* e = (Entry*)malloc(sizeof(Entry));
        e->id = id;
        strcpy_s(e->name, 30, name);
        for (int i = 0; i < table->N; i++) {
            int index = hashFunction(id, i, c1, c2, table->N);
            if (table->values[index] == nullptr || table->values[index]->id==-1) {
                if (table->values[index] != nullptr) {
                    free(table->values[index]);
                }
                table->values[index] = e;
                return true;
            }
        }
        free(e);
        return false;
    }

    Entry* search(HashTable* table, int id, int* effort)
    {
        if (table == nullptr) {
            return NULL;
        }

        for (int i = 0; i < table->N; i++) {
            int index = hashFunction(id, i, c1, c2, table->N);
            if (effort != nullptr) {
                (*effort)++;
            }
            if (table->values[index] == nullptr) {
                return NULL;
            }
            else if (table->values[index]->id == id) {
                return table->values[index];
            }
        }
        return NULL;
    }

    bool remove(HashTable* table, int id)
    {
        if (table == nullptr) {
            return false;
        }

        for (int i = 0; i < table->N; i++) {
            int index = hashFunction(id, i, c1, c2, table->N);
            if (table->values[index] == nullptr) {
                return false;
            }
            if (table->values[index]->id == id) {
                table->values[index]->id = -1;
                strcpy_s(table->values[index]->name, 30, "");
                return true;
            }
        }
        return false;
    }

    void demo(void)
    {
        int N = 11;
        HashTable* table=createHashTable(N);
        printf("Inserting values 10, 21, 32 in the table.\n");
        bool verify = true;
        if (!insert(table, 10, "nume1") || !insert(table, 21, "nume2") || !insert(table, 32, "nume3")) {
            verify = false;
        }
        if (verify) {
            printf("Successfully inserted all values.\n");
        }
        
        int id = 21;
        Entry* e = search(table, id, nullptr);
        if (e == nullptr) {
            printf("Value 21 was not found.\n");
        }
        else {
            printf("Value 21 with name %s was found.\n", e->name);
        }

        id = 22;
        e = search(table, id, nullptr);
        if (e == nullptr) {
            printf("Value 22 was not found.\n");
        }
        else {
            printf("Value 22 with name %s was found.\n", e->name);
        }

        printf("Removing 21 from the table.\n");
        bool e2 = remove(table, 21);
        if (e2) {
            printf("Successfully removed 21.\n");
        }
        else {
            printf("21 was not removed.\n");
        }
        printf("Searching removed term(21)\n");
        
        id = 21;
        e = search(table, id, nullptr);
        if (e == nullptr) {
            printf("Value 21 was not found.\n");
        }
        else {
            printf("Value 21 with name %s was found.\n", e->name);
        }
        destroyHashTable(table);
    }

    void evaluateSearch(int size)
    {
        // TODO: Implement the evaluation for multiple fill factors as described in the readme.
        float alfa[] = {0.80, 0.85, 0.90, 0.95, 0.99};
        int* a = (int*)malloc((size+1500)*sizeof(int));
        printf("Filling factor | Avg Found | Max Found | Avg Not Found | Max Not Found\n");
        printf("----------------------------------------------------------------------\n");
        for (int k = 0; k < 5; k++) {
            int effortFound = 0, effortNotFound = 0, maxFound = 0, maxNotFound = 0;
            for (int attempts = 0; attempts < 5; attempts++) {
                FillRandomArray(a, size + 1500, 10, 50000, true, UNSORTED);
                HashTable* table = createHashTable(size);
                int N = (int)(size * alfa[k]);
                for (int i = 0; i < N; i++) {
                    insert(table, a[i], "evaluation");
                }
                for (int i = 0; i < 1500; i++) {
                    int index = rand() % N;
                    int id = a[index];
                    int effort = 0;
                    search(table, id, &effort);
                    effortFound += effort;
                    if (effort > maxFound) {
                        maxFound = effort;
                    }
                }
                for (int i = 0; i < 1500; i++) {
                    int index = size + i;
                    int effort = 0;
                    int id = a[index];
                    search(table, id, &effort);
                    effortNotFound += effort;
                    if (effort > maxNotFound) {
                        maxNotFound = effort;
                    }
                }
                destroyHashTable(table);
            }
            double avgFound = (double)effortFound / 7500;
            double avgNotFound = (double)effortNotFound / 7500;
            printf("%f\t| %f\t| %d\t| %f\t| %d\n", alfa[k], avgFound, maxFound, avgNotFound, maxNotFound);
        }
        free(a);
    }

    void evaluateSearchAfterDeletion(int size)
    {
        // TODO: Implement the evaluation after deletion as described in the readme.
        float alfa[] = { 0.80, 0.85, 0.90, 0.95, 0.99 };
        int* a = (int*)malloc((size + 1500) * sizeof(int));
        printf("Filling factor | Avg Found | Max Found | Avg Not Found | Max Not Found\n");
        printf("----------------------------------------------------------------------\n");
        int effortFound = 0, effortNotFound = 0, maxFound = 0, maxNotFound = 0;

        for (int attempts = 0; attempts < 5; attempts++) {
            FillRandomArray(a, size + 1500, 10, 50000, true, UNSORTED);
            HashTable* table = createHashTable(size);
            int N_start = (int)(size * alfa[4]);
            int N_end = (int)(size * alfa[0]);
            for (int i = 0; i < N_start; i++) {
                insert(table, a[i], "removal");
            }
            for (int i = N_end; i < N_start; i++) {
                remove(table, a[i]);
            }
            for (int i = 0; i < 1500; i++) {
                int index = rand() % N_end;
                int id = a[index];
                int effort = 0;
                search(table, id, &effort);
                effortFound += effort;
                if (effort > maxFound) {
                    maxFound = effort;
                }
            }
            for (int i = 0; i < 1500; i++) {
                int index = size + i;
                int effort = 0;
                int id = a[index];
                search(table, id, &effort);
                effortNotFound += effort;
                if (effort > maxNotFound) {
                    maxNotFound = effort;
                }
            }
            destroyHashTable(table);
        }

        double avgFound = (double)effortFound / 7500.0;
        double avgNotFound = (double)effortNotFound / 7500.0;
        printf("0.8 \t| %f\t| %d\t| %f\t| %d\n", avgFound, maxFound, avgNotFound, maxNotFound);

        free(a);
    }


    TEST_CASE("Hash Table Operations")
    {

        SECTION("Create and Destroy") {
            int N = 11;
            HashTable* table = createHashTable(N);
            REQUIRE(table != nullptr);
            for (int i = 0; i < N; i++) {
                REQUIRE(table->values[i] == nullptr);
            }
            destroyHashTable(table);
        }

        SECTION("Insert, Search, and Remove") {
            int N = 11;
            HashTable* table = createHashTable(N);
            bool verify = true;
            if (!insert(table, 10, "nume1") || !insert(table, 21, "nume2") || !insert(table, 32, "nume3")) {
                verify = false;
            }
            REQUIRE(verify == true);

            int id = 21;
            Entry* e = search(table, id, nullptr);
            REQUIRE(e != nullptr);

            id = 22;
            e = search(table, id, nullptr);
            REQUIRE(e == nullptr);

            bool e2=remove(table, 21);
            REQUIRE(e2 == true);

            destroyHashTable(table);
        }
    }

} // namespace lab05
