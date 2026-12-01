#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "hashtable.c"

#define NUM_KEYS 120      // More than 100 keys
#define NUM_SEARCHES 15   // More than 10 searches
#define NUM_DELETES 5     // Number of delete tests

int main() {
    srand((unsigned int)time(NULL));
    HashTable* table = createHashTable();
    if (table == NULL) return 1;

    int keys[NUM_KEYS];
    int passedTests = 0;
    int totalTests = 0;

    // 1. Randomly generate and insert > 100 positive integer keys
    printf("--- Inserting %d Random Keys ---\n", NUM_KEYS);
    for (int i = 0; i < NUM_KEYS; i++) {
        keys[i] = (rand() % (RAND_MAX - 1)) + 1;
        insert(table, keys[i]);

        // Verify the key is actually in the table after insertion
        totalTests++;
        if (search(table, keys[i])) {
            passedTests++;
        }
    }

    displayTable(table);

    // 2. Randomly search > 10 keys
    printf("\n--- Searching %d Random Keys ---\n", NUM_SEARCHES);
    for (int i = 0; i < NUM_SEARCHES; i++) {
        int target;
        bool expected;

        if (i % 2 == 0) {
            // Pick a key we know was inserted (should be FOUND)
            target = keys[rand() % NUM_KEYS];
            expected = true;
        } else {
            // Pick a random key (check if it happens to exist in keys[])
            target = (rand() % (RAND_MAX - 1)) + 1;
            expected = false;
            for (int j = 0; j < NUM_KEYS; j++) {
                if (keys[j] == target) {
                    expected = true;
                    break;
                }
            }
        }

        bool actual = search(table, target);
        totalTests++;
        if (actual == expected) {
            passedTests++;
            printf("Search %10d: %s [PASS]\n", target, actual ? "FOUND" : "NOT FOUND");
        } else {
            printf("Search %10d: %s [FAIL]\n", target, actual ? "FOUND" : "NOT FOUND");
        }
    }

    // 3. Test delete function
    printf("\n--- Testing Delete Function ---\n");
    for (int i = 0; i < NUM_DELETES; i++) {
        int toDelete = keys[i];
        bool deleted = deleteKey(table, toDelete);
        bool stillPresent = search(table, toDelete);

        totalTests++;
        if (deleted && !stillPresent) {
            passedTests++;
            printf("Delete %10d: Deleted & Verified Gone [PASS]\n", toDelete);
        } else {
            printf("Delete %10d: Delete failed or still found [FAIL]\n", toDelete);
        }
    }

    // Final Summary
    printf("\n==============================\n");
    printf("TEST SUMMARY: %d / %d PASSED\n", passedTests, totalTests);
    if (passedTests == totalTests) {
        printf("STATUS: ALL TESTS SUCCESSFUL!\n");
    } else {
        printf("STATUS: %d TEST(S) FAILED.\n", totalTests - passedTests);
    }
    printf("==============================\n");

    freeHashTable(table);
    return 0;
}
