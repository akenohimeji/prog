#include <iostream>
#include <stdexcept> 

template <typename T>
class SimpleVector {
private:
    T* data;
    size_t v_size;
    size_t v_capacity;

    void grow() {
        v_capacity = (v_capacity == 0) ? 1 : v_capacity * 2;
        T* newData = new T[v_capacity];
        for (size_t i = 0; i < v_size; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    SimpleVector() : data(nullptr), v_size(0), v_capacity(0) {}

    ~SimpleVector() {
        delete[] data;
    }

    void push_back(T value) {
        if (v_size == v_capacity) grow();
        data[v_size++] = value;
    }

    T& at(int index) {
        if (index < 0 || static_cast<size_t>(index) >= v_size) {
            throw std::out_of_range("Index out of range!");
        }
        return data[index];
    }

    size_t size() const { return v_size; }
    size_t capacity() const { return v_capacity; }
};

int main() {
    try {
        SimpleVector<int> v;
        v.push_back(10);
        v.push_back(20);

        std::cout << "Size: " << v.size() << ", Capacity: " << v.capacity() << std::endl;
        std::cout << "Element 0: " << v.at(0) << std::endl;
        std::cout << v.at(5) << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Caught error: " << e.what() << std::endl;
    }
    return 0;
}
