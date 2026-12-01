#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdbool.h>

#define TAB_SIZE 17 

typedef struct node {
    int data;
    struct node *next;
} Node;

typedef struct HashTable {
    Node *bucket[TAB_SIZE];
} HashTable;

int hashFunction(int key);
Node* createNode(int data);
HashTable* createHashTable();
void insert(HashTable* table, int key);
bool search(HashTable* table, int key);
bool deleteKey(HashTable* table, int key);
void displayTable(HashTable* table);
void freeHashTable(HashTable* table);

#endif
