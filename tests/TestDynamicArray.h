#ifndef TEST_DYNAMIC_ARRAY_H
#define TEST_DYNAMIC_ARRAY_H

#include "TestRunner.h"
#include "DynamicArray.h"
#include <stdexcept>

void RunDynamicArrayTests() {
    std::cout << "\n--- СТАРТ ТЕСТОВ DYNAMIC ARRAY ---" << std::endl;

    DynamicArray<int> emptyArr(0);
    CheckEqual<size_t>(0, emptyArr.GetSize(), "Создание массива нулевого размера",
        "0",
        "Не работает создание с size=0. Либо память криво выделяется, либо size забыли обнулить.");

    int cArray[] = {1, 2, 3, 4, 5};
    DynamicArray<int> arrFromC(cArray, 5);
    CheckEqual<size_t>(5, arrFromC.GetSize(), "Создание из C-массива: проверка размера",
        "{1, 2, 3, 4, 5}, 5",
        "Размер не совпадает с count. Глянь конструктор из массива.");
    CheckEqual<int>(1, arrFromC.Get(0), "Создание из C-массива: первый элемент",
        "0",
        "Нулевой элемент не совпал. Цикл копирования косячит.");
    CheckEqual<int>(5, arrFromC.Get(4), "Создание из C-массива: последний элемент",
        "4",
        "Последний элемент не скопировался. Проверь условие в цикле (наверное надо i < count).");

    DynamicArray<int> copiedArr(arrFromC);
    CheckEqual<size_t>(5, copiedArr.GetSize(), "Копирующий конструктор: проверка размера",
        "{1, 2, 3, 4, 5}",
        "В копии размер отвалился.");
    CheckEqual<int>(3, copiedArr.Get(2), "Копирующий конструктор: проверка данных",
        "2",
        "Данные в копии сломались.");
    
    copiedArr.Set(0, 999);
    CheckEqual<int>(1, arrFromC.Get(0), "Глубокое копирование: оригинал не изменился",
        "0, 999",
        "АХТУНГ: Поверхностное копирование! Указатели просто скопировались без new. Оригинал задет.");

    DynamicArray<int> resizeArr(3);
    resizeArr.Set(0, 10); resizeArr.Set(1, 20); resizeArr.Set(2, 30);
    
    resizeArr.Resize(5);
    CheckEqual<size_t>(5, resizeArr.GetSize(), "Resize (увеличение): новый размер",
        "5",
        "После Resize размер не обновился в переменной size.");
    CheckEqual<int>(10, resizeArr.Get(0), "Resize (увеличение): старые данные на месте",
        "0",
        "Resize затер старые данные. Забыл скопировать их во временный массив перед delete[]?");
    CheckEqual<int>(0, resizeArr.Get(4), "Resize (увеличение): новые ячейки по умолчанию",
        "4",
        "В новых ячейках мусор. Надо забивать их нулями при расширении.");

    resizeArr.Resize(2);
    CheckEqual<size_t>(2, resizeArr.GetSize(), "Resize (уменьшение): новый размер",
        "2",
        "Уменьшение массива не сработало, size старый.");
    CheckEqual<int>(20, resizeArr.Get(1), "Resize (уменьшение): оставшиеся данные корректны",
        "1",
        "При усечении нужные данные потерлись. Проверь limit в цикле копирования.");
    
    bool outOfRangeCaught = false;
    try {
        resizeArr.Get(5);
    } catch (const std::out_of_range&) {
        outOfRangeCaught = true;
    }
    CheckTrue(outOfRangeCaught, "Исключение: Get с индексом больше размера",
        "5",
        "Дыра: Get не кинул out_of_range при выходе за индекс. Привет, Segfault.");
}

#endif