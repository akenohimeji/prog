#include <iostream>
#include <vector>
#include <algorithm>

// 1. Шаблонная функция для простых чисел (скаляров)
template <typename T>
T square(T value) {
    return value * value;
}

// 2. Шаблонная функция для векторов
// Принимает вектор по значению (или можно по ссылке, если нужно изменить оригинал)
template <typename T>
std::vector<T> square(const std::vector<T>& vec) {
    std::vector<T> result;
    result.reserve(vec.size());

    for (const auto& item : vec) {
        // Вызывает первую функцию square для каждого элемента
        result.push_back(square(item));
    }

    return result;
}

// Вспомогательная функция для красивого вывода вектора
template <typename T>
void print_vector(const std::vector<T>& vec) {
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << (i < vec.size() - 1 ? ", " : "");
    }
    std::cout << std::endl;
}

int main() {
    // Тест для числа
    int num = 4;
    std::cout << "[IN]: " << num << std::endl;
    std::cout << "[OUT]: " << square(num) << std::endl;

    // Тест для вектора
    std::vector<int> v = { -1, 4, 8 };
    std::cout << "[IN]: ";
    print_vector(v);

    auto v_squared = square(v);

    std::cout << "[OUT]: ";
    print_vector(v_squared);

    return 0;
}
