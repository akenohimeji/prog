// 1. Сначала настройки Catch2
#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include <stdexcept>

// 2. Твой код списка (вставляем прямо сюда)
struct ListNode {
    int value;
    ListNode* prev;
    ListNode* next;
    ListNode(int value, ListNode* prev = nullptr, ListNode* next = nullptr)
        : value(value), prev(prev), next(next) {
        if (prev != nullptr) prev->next = this;
        if (next != nullptr) next->prev = this;
    }
};

class List {
public:
    List() : m_head(new ListNode(0)), m_size(0), m_tail(new ListNode(0, m_head)) {}
    virtual ~List() { Clear(); delete m_head; delete m_tail; }

    bool Empty() { return m_size == 0; }
    unsigned long Size() { return m_size; }

    void PushFront(int value) { new ListNode(value, m_head, m_head->next); ++m_size; }
    void PushBack(int value) { new ListNode(value, m_tail->prev, m_tail); ++m_size; }

    int PopFront() {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_head->next->next);
        int ret = node->value;
        delete node;
        return ret;
    }

    int PopBack() {
        if (Empty()) throw std::runtime_error("list is empty");
        auto node = extractPrev(m_tail);
        int ret = node->value;
        delete node;
        return ret;
    }

    void Clear() {
        auto current = m_head->next;
        while (current != m_tail) {
            current = current->next;
            delete extractPrev(current);
        }
    }

private:
    ListNode* extractPrev(ListNode* node) {
        auto target = node->prev;
        target->prev->next = target->next;
        target->next->prev = target->prev;
        --m_size;
        return target;
    }
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
};

// 3. Сами тесты
TEST_CASE("Testing List: Empty, Size, Clear", "[list]") {
    List list;

    SECTION("New list is empty") {
        REQUIRE(list.Empty() == true);
        REQUIRE(list.Size() == 0);
    }

    SECTION("Adding elements changes size") {
        list.PushBack(10);
        list.PushBack(20);
        list.PushFront(5);
        REQUIRE(list.Size() == 3);
        REQUIRE(list.Empty() == false);
    }

    SECTION("Clear makes list empty") {
        list.PushBack(1);
        list.PushBack(2);
        list.Clear();
        REQUIRE(list.Size() == 0);
        REQUIRE(list.Empty() == true);
    }
}
