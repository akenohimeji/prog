#include <catch2/catch_all.hpp>
#include "your_list_header.h" // Укажите путь к вашему файлу со списком

TEST_CASE("List basic operations", "[list]") {
    List list;

    SECTION("Initial state") {
        CHECK(list.Empty() == true);
        CHECK(list.Size() == 0);
    }

    SECTION("PushFront adds elements to the beginning") {
        list.PushFront(10);
        list.PushFront(20);

        CHECK(list.Size() == 2);
        CHECK(list.Empty() == false);
        // Так как PopFront возвращает значение, проверим порядок
        CHECK(list.PopFront() == 20);
        CHECK(list.PopFront() == 10);
    }

    SECTION("PushBack adds elements to the end") {
        list.PushBack(100);
        list.PushBack(200);

        CHECK(list.Size() == 2);
        CHECK(list.PopBack() == 200);
        CHECK(list.PopBack() == 100);
    }

    SECTION("PopFront on empty list throws exception") {
        List emptyList;
        CHECK_THROWS_AS(emptyList.PopFront(), std::runtime_error);
    }

    SECTION("PopBack on empty list throws exception") {
        List emptyList;
        CHECK_THROWS_AS(emptyList.PopBack(), std::runtime_error);
    }
}

TEST_CASE("Complex usage scenario", "[list]") {
    List list;

    // 1. Смешанное добавление
    list.PushBack(1);   // [1]
    list.PushFront(2);  // [2, 1]
    list.PushBack(3);   // [2, 1, 3]
    list.PushFront(4);  // [4, 2, 1, 3]

    CHECK(list.Size() == 4);

    // 2. Проверка извлечения с разных сторон
    CHECK(list.PopFront() == 4); // Осталось [2, 1, 3]
    CHECK(list.PopBack() == 3);  // Осталось [2, 1]

    CHECK(list.Size() == 2);

    // 3. Добавление после частичного удаления
    list.PushBack(10);  // [2, 1, 10]

    CHECK(list.PopFront() == 2);
    CHECK(list.PopFront() == 1);
    CHECK(list.PopFront() == 10);

    // 4. Финальная проверка на пустоту
    CHECK(list.Empty() == true);
    CHECK(list.Size() == 0);
}

TEST_CASE("Clear method", "[list]") {
    List list;
    list.PushBack(1);
    list.PushBack(2);
    list.PushBack(3);

    list.Clear();

    CHECK(list.Size() == 0);
    CHECK(list.Empty() == true);
    CHECK_THROWS_AS(list.PopFront(), std::runtime_error);
}

