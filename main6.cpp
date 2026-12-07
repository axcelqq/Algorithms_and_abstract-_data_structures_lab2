#include "hash_table.h"
#include <iostream>
#include <chrono>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;
using namespace std::chrono;

// функция для тестирования хеш-таблицы
void runEmpiricalTest(int capacity, int N) {
    // 1. линейное пробирование
    cout << "1. Линейное пробирование:\n";
    HashTable ht1;
    initTable(ht1, capacity, 1);

    auto start = high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        insert(ht1, "Key_" + to_string(i));
    }
    auto end = high_resolution_clock::now();
    auto insert_time = duration_cast<microseconds>(end - start).count();

    start = high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        search(ht1, "Key_" + to_string(i));
    }
    end = high_resolution_clock::now();
    auto search_time = duration_cast<microseconds>(end - start).count();

    cout << "   - Вставка:   " << insert_time << " мкс\n";
    cout << "   - Поиск:    " << search_time << " мкс\n";
    cout << "   - Коллизии: " << ht1.collisions << "\n\n";
    destroyTable(ht1);

    // 2. двойное хеширование
    cout << "2. Двойное хеширование:\n";
    HashTable ht2;
    initTable(ht2, capacity, 2);

    start = high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        insert(ht2, "Key_" + to_string(i));
    }
    end = high_resolution_clock::now();
    insert_time = duration_cast<microseconds>(end - start).count();

    start = high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        search(ht2, "Key_" + to_string(i));
    }
    end = high_resolution_clock::now();
    search_time = duration_cast<microseconds>(end - start).count();

    cout << "   - Вставка:   " << insert_time << " мкс\n";
    cout << "   - Поиск:    " << search_time << " мкс\n";
    cout << "   - Коллизии: " << ht2.collisions << "\n\n";
    destroyTable(ht2);
}

// Задание 6.2: Самая длинная подстрока без повторяющихся символов
void longestSubstring() {
    cout << "Подзадание 6.2: Самая длинная подстрока\n";
    cout << "Введите строку: ";
    string s;
    cin >> s;

    unordered_set<char> window;
    int max_len = 0;
    int left = 0;
    int start_idx = 0;

    for (int right = 0; right < s.length(); ++right) {
        while (window.count(s[right])) {
            window.erase(s[left]);
            left++;
        }
        window.insert(s[right]);
        
        if (right - left + 1 > max_len) {
            max_len = right - left + 1;
            start_idx = left;
        }
    }

    cout << "Вывод: " << max_len << " (" << s.substr(start_idx, max_len) << ")\n";
}

int main() {
    cout << " Подзадание 6.1: Эмпирический тест хеш-таблиц\n";
    int capacity, N;
    
    cout << "Введите размер хеш-таблицы: ";
    cin >> capacity;
    cout << "Введите количество элементов N ): ";
    cin >> N;
    cout << "\n";

    runEmpiricalTest(capacity, N);
    longestSubstring();

    return 0;
}