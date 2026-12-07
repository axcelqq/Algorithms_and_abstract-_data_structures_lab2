#include "hash_table.h"
#include <iostream>

static size_t hash1(const std::string& key, size_t mod) {
    size_t h = 5381;
    for (char c : key) h = ((h << 5) + h) + c;
    return h % mod;
}

static size_t hash2(const std::string& key, size_t mod) {
    size_t h = 0;
    for (char c : key) h = c + (h << 6) + (h << 16) - h;
    size_t step = h % mod;
    if (step == 0) step = 1;
    return step;
}

static size_t nextPrime(size_t n) {
    while (true) {
        bool isPrime = true;
        if (n <= 1) { n++; continue; }
        if (n == 2) return n;
        if (n % 2 == 0) { n++; continue; }
        for (size_t i = 3; i * i <= n; i += 2) {
            if (n % i == 0) { isPrime = false; break; }
        }
        if (isPrime) return n;
        n++;
    }
}

static void rehash(HashTable& ht) {
    std::cout << "[INFO] Таблица заполнена на 90%. Реструктуризация...\n";
    size_t oldCap = ht.capacity;
    Entry* oldTable = ht.table;
    size_t oldCollisions = ht.collisions;
    
    initTable(ht, oldCap * 2, ht.method);
    ht.collisions = oldCollisions;
    
    for (size_t i = 0; i < oldCap; ++i) {
        if (oldTable[i].state == OCCUPIED) {
            size_t idx = hash1(oldTable[i].key, ht.capacity);
            size_t step = hash2(oldTable[i].key, ht.capacity);
            size_t j = 0;
            
            while (true) {
                size_t pos = (ht.method == 1) ? (idx + j) % ht.capacity : (idx + j * step) % ht.capacity;
                if (ht.table[pos].state == EMPTY) {
                    ht.table[pos].key = oldTable[i].key;
                    ht.table[pos].data = oldTable[i].data; // Переносим указатель
                    ht.table[pos].state = OCCUPIED;
                    ht.size++;
                    break;
                }
                ht.collisions++;
                j++;
            }
        }
    }
    delete[] oldTable;
}

void initTable(HashTable& ht, size_t cap, int method) {
    ht.capacity = nextPrime(cap);
    ht.table = new Entry[ht.capacity];
    for (size_t i = 0; i < ht.capacity; ++i) {
        ht.table[i].state = EMPTY;
        ht.table[i].data = nullptr; // Инициализируем
    }
    ht.size = 0;
    ht.method = method;
    ht.collisions = 0;
}

void insert(HashTable& ht, const std::string& key, void* data) {
    if ((ht.size + 1) * 10 >= ht.capacity * 9) {
        rehash(ht);
    }

    size_t idx = hash1(key, ht.capacity);
    size_t step = hash2(key, ht.capacity);
    size_t i = 0;

    while (true) {
        size_t pos = (ht.method == 1) ? (idx + i) % ht.capacity : (idx + i * step) % ht.capacity;

        if (ht.table[pos].state == EMPTY || ht.table[pos].state == DELETED) {
            ht.table[pos].key = key;
            ht.table[pos].data = data;
            ht.table[pos].state = OCCUPIED;
            ht.size++;
            return;
        }
        if (ht.table[pos].state == OCCUPIED && ht.table[pos].key == key) {
            ht.table[pos].data = data; // Обновляем данные
            return; 
        }
        ht.collisions++;
        i++;
    }
}

Entry* findEntry(const HashTable& ht, const std::string& key) {
    size_t idx = hash1(key, ht.capacity);
    size_t step = hash2(key, ht.capacity);
    size_t i = 0;

    while (i <= ht.capacity) {
        size_t pos = (ht.method == 1) ? (idx + i) % ht.capacity : (idx + i * step) % ht.capacity;

        if (ht.table[pos].state == EMPTY) return nullptr;
        if (ht.table[pos].state == OCCUPIED && ht.table[pos].key == key) {
            return &ht.table[pos];
        }
        i++;
    }
    return nullptr;
}

bool search(const HashTable& ht, const std::string& key) {
    return findEntry(ht, key) != nullptr;
}

void removeKey(HashTable& ht, const std::string& key) {
    size_t idx = hash1(key, ht.capacity);
    size_t step = hash2(key, ht.capacity);
    size_t i = 0;

    while (i <= ht.capacity) {
        size_t pos = (ht.method == 1) ? (idx + i) % ht.capacity : (idx + i * step) % ht.capacity;

        if (ht.table[pos].state == EMPTY) return;
        if (ht.table[pos].state == OCCUPIED && ht.table[pos].key == key) {
            ht.table[pos].state = DELETED;
            ht.table[pos].data = nullptr;
            ht.size--;
            return;
        }
        i++;
    }
}

void destroyTable(HashTable& ht) {
    delete[] ht.table;
    ht.table = nullptr;
    ht.capacity = 0;
    ht.size = 0;
}