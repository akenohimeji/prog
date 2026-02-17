#include <iostream>
#include <vector>
#include <algorithm> // для std::for_each

// Класс-функтор
class DivisibleByThreeCounter {
private:
    int sum = 0;
    int count = 0;

public:
    // Оператор, который вызывается для каждого элемента
    void operator()(int n) {
        if (n % 3 == 0) {
            sum += n;
            count++;
        }
    }

    int get_sum() const { return sum; }
    int get_count() const { return count; }
};

int main() {
    std::vector<int> numbers = { 4, 1, 3, 6, 25, 54 };

    // Используем std::for_each и передаем наш функтор
    // std::for_each возвращает измененную копию функтора
    DivisibleByThreeCounter counter = std::for_each(numbers.begin(), numbers.end(), DivisibleByThreeCounter());

    std::cout << "[IN]: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "[OUT]: get_sum() = " << counter.get_sum() << std::endl;
    std::cout << "[OUT]: get_count() = " << counter.get_count() << std::endl;

    return 0;
}

