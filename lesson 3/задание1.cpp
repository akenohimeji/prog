#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>

int main() {
    std::string text;
    std::getline(std::cin, text);

    // 1. Считаем вхождения каждого символа
    std::map<char, int> freqMap;
    for (char ch : text) {
        freqMap[ch]++;
    }

    // 2. Переносим данные в вектор для сортировки
    std::vector<std::pair<char, int>> freqVec(freqMap.begin(), freqMap.end());

    // 3. Сортируем по убыванию частоты
    std::sort(freqVec.begin(), freqVec.end(), [](const auto& a, const auto& b) {
        return b.second < a.second; // Сортировка по значению (frequency)
        });

    // 4. Выводим результат
    for (const auto& pair : freqVec) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }

    return 0;
}
