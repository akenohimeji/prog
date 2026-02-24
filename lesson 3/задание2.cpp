#include <iostream>
#include <set>
#include <functional> 

int main() {
    int n;
    if (!(std::cin >> n)) return 0;

    std::set<int, std::greater<int>> unique_numbers;

    for (int i = 0; i < n; ++i) {
        int val;
        if (std::cin >> val) {
            unique_numbers.insert(val);
        }
    }

    for (int num : unique_numbers) {
        std::cout << num << "\n";
    }

    return 0;
}
