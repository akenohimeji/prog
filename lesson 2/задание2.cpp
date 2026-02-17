#include <iostream>
#include <vector>
#include <utility> // Для std::pair

template <typename T>
class Table {
private:
    size_t rows;
    size_t cols;
    std::vector<std::vector<T>> data;

public:
    // Конструктор: создает вектор из N векторов
    Table(size_t num_rows, size_t num_cols)
        : rows(num_rows), cols(num_cols),
        data(num_rows, std::vector<T>(num_cols)) {
    }

    // Оператор для обращения к строке (неконстантный)
    std::vector<T>& operator[](size_t row_index) {
        return data[row_index];
    }

    // Оператор для обращения к строке (константный)
    const std::vector<T>& operator[](size_t row_index) const {
        return data[row_index];
    }

    // Возвращает размер в виде пары (строки, столбцы)
    std::pair<size_t, size_t> Size() const {
        return { rows, cols };
    }
};

int main() {
    // Проверка из вашего условия
    auto test = Table<int>(2, 3);
    test[0][0] = 4;
    std::cout << test[0][0] << std::endl; // Выведет 4

    // Проверка функции Size
    std::pair<size_t, size_t> s = test.Size();
    std::cout << "Rows: " << s.first << ", Cols: " << s.second << std::endl;

    return 0;
}
