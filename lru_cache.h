#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include "hash_table.h"

struct LRUNode {
    int key;
    int value;
    LRUNode* prev;
    LRUNode* next;
};

struct LRUCache {
    int capacity;
    int size;
    LRUNode* head; 
    LRUNode* tail; 
    HashTable ht;
};

void initCache(LRUCache& cache, int capacity);
int get(LRUCache& cache, int key);
void put(LRUCache& cache, int key, int value);
void destroyCache(LRUCache& cache);

#endif