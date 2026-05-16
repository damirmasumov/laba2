#ifndef TEST_LINKED_LIST_H
#define TEST_LINKED_LIST_H

#include "TestRunner.h"
#include "LinkedList.h"
#include <stdexcept>

void RunLinkedListTests() {
    std::cout << "\n--- СТАРТ ТЕСТОВ LINKED LIST ---" << std::endl;

    LinkedList<int> list;
    CheckEqual<size_t>(0, list.GetLength(), "LinkedList: пустой список при создании",
        "",
        "У пустого списка size не 0. Забыл обнулить в конструкторе?");

    list.Append(10);
    list.Append(20);
    CheckEqual<size_t>(2, list.GetLength(), "LinkedList (Append): проверка длины",
        "10, 20",
        "size не вырос после Append.");
    CheckEqual<int>(10, list.GetFirst(), "LinkedList (Append): первый элемент",
        "10, 20",
        "head смотрит не туда. Косяк с добавлением самого первого элемента.");
    CheckEqual<int>(20, list.GetLast(), "LinkedList (Append): последний элемент",
        "10, 20",
        "tail не обновился. Новый узел должен был стать хвостом.");

    list.Prepend(5);
    CheckEqual<int>(5, list.GetFirst(), "LinkedList (Prepend): новая голова",
        "5",
        "Prepend не сдвинул head на новый узел.");
    CheckEqual<int>(10, list.Get(1), "LinkedList (Prepend): старая голова сдвинулась",
        "1",
        "Связь порвалась. Новый узел не указывает на старый head через next.");

    list.InsertAt(15, 2);
    CheckEqual<int>(15, list.Get(2), "LinkedList (InsertAt): элемент в середине",
        "15, 2",
        "InsertAt порвал список. Сначала newNode->next, и только потом current->next!");
    CheckEqual<size_t>(4, list.GetLength(), "LinkedList (InsertAt): итоговая длина",
        "15, 2",
        "size не обновился после вставки в середину.");

    LinkedList<int>* concatList = list.Concat(&list);
    CheckEqual<size_t>(8, concatList->GetLength(), "LinkedList (Concat): склеивание с самим собой",
        "4, 4",
        "Concat склеил криво, итоговая длина не сходится.");
    CheckEqual<int>(5, concatList->Get(4), "LinkedList (Concat): начало приклеенной части",
        "4",
        "Данные во второй половине битые. Проверь цикл склейки.");
    delete concatList;

    bool caught = false;
    try {
        list.Get(100);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    CheckTrue(caught, "LinkedList: исключение при неверном индексе",
        "100",
        "Get пробил дно списка и улетел в nullptr без исключения.");
}

#endif