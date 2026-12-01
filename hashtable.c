#include <stdio.h>
#include <stdlib.h>
#include "hashtable.h"

int hashFunction(int key) {
    return key % TAB_SIZE;
}

// Create a new node
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Initialize the hash table
HashTable* createHashTable() {
    HashTable* table = (HashTable*)malloc(sizeof(HashTable));
    if (table == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    for (int i = 0; i < TAB_SIZE; i++) {
        table->bucket[i] = NULL;
    }
    return table;
}

// Insert a positive integer key (separate chaining / open hashing)
void insert(HashTable* table, int key) {
    if (table == NULL || key <= 0) return;

    int index = hashFunction(key);
    Node* newNode = createNode(key);
    if (newNode == NULL) return;

    newNode->next = table->bucket[index];
    table->bucket[index] = newNode;
}

// Search for a key in the hash table
bool search(HashTable* table, int key) {
    if (table == NULL || key <= 0) return false;

    int index = hashFunction(key);
    Node* current = table->bucket[index];

    while (current != NULL) {
        if (current->data == key) {
            return true;
        }
        current = current->next;
    }
    return false;
}

// Delete a key from the hash table
bool deleteKey(HashTable* table, int key) {
    if (table == NULL || key <= 0) return false;

    int index = hashFunction(key);
    Node* current = table->bucket[index];
    Node* prev = NULL;

    while (current != NULL) {
        if (current->data == key) {
            if (prev == NULL) {
                table->bucket[index] = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

// Display the contents of all buckets
void displayTable(HashTable* table) {
    if (table == NULL) return;

    for (int i = 0; i < TAB_SIZE; i++) {
        printf("Bucket[%2d]: ", i);
        Node* current = table->bucket[i];
        while (current != NULL) {
            printf("%d -> ", current->data);
            current = current->next;
        }
        printf("NULL\n");
    }
}

// Free all dynamically allocated memory
void freeHashTable(HashTable* table) {
    if (table == NULL) return;

    for (int i = 0; i < TAB_SIZE; i++) {
        Node* current = table->bucket[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(table);
}
