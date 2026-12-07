#include "lru_cache.h"
#include <string>

// двусвязный список 
static void unlinkNode(LRUCache& c, LRUNode* node) {
    if (node->prev) node->prev->next = node->next;
    else c.head = node->next;

    if (node->next) node->next->prev = node->prev;
    else c.tail = node->prev;
}

static void addToFront(LRUCache& c, LRUNode* node) {
    node->prev = nullptr;
    node->next = c.head;

    if (c.head) c.head->prev = node;
    c.head = node;

    if (!c.tail) c.tail = node;
}

static void moveToFront(LRUCache& c, LRUNode* node) {
    if (c.head == node) return;
    unlinkNode(c, node);
    addToFront(c, node);
}

// публичные функции
void initCache(LRUCache& c, int capacity) {
    c.capacity = capacity > 0 ? capacity : 1;
    c.size = 0;
    c.head = nullptr;
    c.tail = nullptr;
    initTable(c.ht, c.capacity * 4 + 10, 1); 
}

int get(LRUCache& c, int key) {
    std::string sKey = std::to_string(key);
    Entry* entry = findEntry(c.ht, sKey); // <-- Здесь используется findEntry
    
    if (!entry) return -1;

    LRUNode* node = static_cast<LRUNode*>(entry->data);
    moveToFront(c, node);
    return node->value;
}

void put(LRUCache& c, int key, int value) {
    std::string sKey = std::to_string(key);
    Entry* entry = findEntry(c.ht, sKey); // <-- Здесь тоже

    if (entry) {
        LRUNode* node = static_cast<LRUNode*>(entry->data);
        node->value = value;
        moveToFront(c, node);
        return;
    }

    if (c.size >= c.capacity) {
        LRUNode* old = c.tail;
        if (old) {
            std::string sOldKey = std::to_string(old->key);
            removeKey(c.ht, sOldKey);
            unlinkNode(c, old);
            delete old;
            c.size--;
        }
    }

    LRUNode* newNode = new LRUNode{key, value, nullptr, nullptr};
    addToFront(c, newNode);
    insert(c.ht, sKey, static_cast<void*>(newNode)); 
    c.size++;
}

void destroyCache(LRUCache& c) {
    LRUNode* cur = c.head;
    while (cur) {
        LRUNode* next = cur->next;
        delete cur;
        cur = next;
    }
    destroyTable(c.ht);
}