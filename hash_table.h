#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>

// константы состояний ячейки
const int EMPTY    = 0;
const int OCCUPIED = 1;
const int DELETED  = 2;

// Ячейка хеш-таблицы
struct Entry {
    std::string key;
    int state;
    void* data; // указатель для хранения узла LRU
};

// Сама хеш-таблица
struct HashTable {
    Entry* table;   // массив ячеек
    size_t capacity;    // количество ячеек в шкафу
    size_t size;    // сколько ячеек сейчас реально занято
    int method;          // 1 — линейное пробирование, 2 — двойное хеширование
    size_t collisions;   // количество коллизий при вставке
};

// Прототипы функций
void initTable(HashTable& ht, size_t cap, int method);
void insert(HashTable& ht, const std::string& key, void* data = nullptr); 
bool search(const HashTable& ht, const std::string& key);
void removeKey(HashTable& ht, const std::string& key);
void destroyTable(HashTable& ht);

// функция для получения ячейки (чтобы достать data)
Entry* findEntry(const HashTable& ht, const std::string& key);

#endif