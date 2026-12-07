#include "set.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <sstream>

int main(int argc, char* argv[]) {
    std::string filePath;
    std::string query;

    // разбор аргументов командной строки
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--file") == 0 && i + 1 < argc) {
            filePath = argv[++i];
        } else if (std::strcmp(argv[i], "--query") == 0 && i + 1 < argc) {
            query = argv[++i];
        }
    }

    if (filePath.empty() || query.empty()) {
        std::cerr << "Использование: " << argv[0] << " --file <путь> --query \"<запрос>\"\n";
        return 1;
    }

    Set s;
    initSet(s);

    // чтение данных из файла (слова разделяются пробелами/переносами строк)
    std::ifstream file(filePath);
    if (file.is_open()) {
        std::string word;
        while (file >> word) {
            setAdd(s, word);
        }
        file.close();
    } else {
        std::cerr << "Не удалось открыть файл: " << filePath << "\n";
        return 1;
    }

    // разбор запроса (например, "SETADD apple")
    std::stringstream ss(query);
    std::string cmd, val;
    ss >> cmd;
    std::getline(ss >> std::ws, val); // Читаем остаток строки как значение

    // выполнение запроса
    if (cmd == "SETADD") {
        setAdd(s, val);
        std::cout << "OK\n";
    } else if (cmd == "SETDEL") {
        setDel(s, val);
        std::cout << "OK\n";
    } else if (cmd == "SET_AT") {
        std::cout << (setAt(s, val) ? "1" : "0") << "\n";
    } else {
        std::cerr << "Неизвестная команда: " << cmd << "\n";
    }

    std::ofstream outFile(filePath);
    if (outFile.is_open()) {
        for (int i = 0; i < s.ht.capacity; ++i) {
            if (s.ht.table[i].state == OCCUPIED) { // Если ячейка занята
                outFile << s.ht.table[i].key << "\n";
            }
        }
        outFile.close();
    }

    destroySet(s);
    return 0;
}