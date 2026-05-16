#ifndef TEST_SEQUENCES_H
#define TEST_SEQUENCES_H

#include "TestRunner.h"
#include "ArraySequence.h"
#include "ImmutableArraySequence.h"

void RunSequencesTests() {
    std::cout << "\n--- СТАРТ ТЕСТОВ SEQUENCES ---" << std::endl;

    Sequence<int>* mutSeq = new ArraySequence<int>();
    mutSeq->Append(1)->Append(2)->Append(3); 
    CheckEqual<size_t>(3, mutSeq->GetLength(), "Mutable Sequence: добавление элементов",
        "1, 2, 3",
        "Обертка ArraySequence почему-то не прокинула Append в базовый массив.");
    CheckEqual<int>(2, mutSeq->Get(1), "Mutable Sequence: чтение данных",
        "1",
        "Get вернул какую-то дичь через интерфейс.");
    
    Sequence<int>* immutSeq = new ImmutableArraySequence<int>();
    Sequence<int>* newImmutSeq = immutSeq->Append(42);
    
    CheckEqual<size_t>(0, immutSeq->GetLength(), "Immutable Sequence: ОРИГИНАЛ остался пустым",
        "42",
        "Immutable сломан! Оригинал изменился. Append должен делать копию, а не трогать this.");
    CheckEqual<size_t>(1, newImmutSeq->GetLength(), "Immutable Sequence: КОПИЯ получила элемент",
        "42",
        "Новая копия не выросла в размере после добавления.");
    CheckEqual<int>(42, newImmutSeq->Get(0), "Immutable Sequence: данные в копии верны",
        "0",
        "Данные в новой копии не сохранились.");

    delete mutSeq;
    delete immutSeq;
    delete newImmutSeq;
}

#endif