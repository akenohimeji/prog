#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

int main() {
    std::vector<int> vec;
    int temp;

    std::cout << "[IN]: ";
    while (std::cin >> temp) {
        vec.push_back(temp);
        if (std::cin.peek() == '\n') break;
    }

    // Алгоритм удаления дубликатов
    std::sort(vec.begin(), vec.end());
    auto last = std::unique(vec.begin(), vec.end());
    vec.erase(last, vec.end());

    std::cout << "[OUT]: ";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << (i == vec.size() - 1 ? "" : " ");
    }
    std::cout << std::endl;

    return 0;
}
