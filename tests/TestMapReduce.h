#ifndef TEST_MAP_REDUCE_H
#define TEST_MAP_REDUCE_H

#include "TestRunner.h"
#include "SequenceOperations.h"
#include "ArraySequence.h"

int MultiplyByTwo(int x) { return x * 2; }
bool IsEven(int x) { return x % 2 == 0; }
int Sum(int a, int b) { return a + b; }

void RunMapReduceTests() {
    std::cout << "\n--- СТАРТ ТЕСТОВ MAP-REDUCE ---" << std::endl;

    Sequence<int>* seq = new ArraySequence<int>();
    seq->Append(1)->Append(2)->Append(3)->Append(4);

    Sequence<int>* mapped = Map<int, int>(seq, MultiplyByTwo);
    CheckEqual<int>(2, mapped->Get(0), "MAP: первый элемент умножен на 2",
        "{1, 2, 3, 4}, x * 2",
        "Map не умножил первый элемент. Проверь вызов функции mapper().");
    CheckEqual<int>(8, mapped->Get(3), "MAP: последний элемент умножен на 2",
        "3",
        "Map не дошел до конца массива. Косяк с границами цикла.");

    Sequence<int>* filtered = Where<int>(seq, IsEven);
    CheckEqual<size_t>(2, filtered->GetLength(), "WHERE: оставлены только 2 четных элемента",
        "{1, 2, 3, 4}, x % 2 == 0",
        "Where оставил не то количество элементов. Предикат тупит.");
    CheckEqual<int>(2, filtered->Get(0), "WHERE: первый четный",
        "0",
        "Порядок после Where поехал.");
    CheckEqual<int>(4, filtered->Get(1), "WHERE: второй четный",
        "1",
        "Где-то по дороге Where потерял нужный элемент.");

    int totalSum = Reduce<int, int>(seq, Sum, 0);
    CheckEqual<int>(10, totalSum, "REDUCE: сумма элементов 1+2+3+4 = 10",
        "{1, 2, 3, 4}, 0, a + b",
        "Reduce неправильно посчитал сумму. Аккумулятор не обновляется на каждой итерации?");

    delete seq;
    delete mapped;
    delete filtered;
}

#endif