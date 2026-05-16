#include <iostream>
#include "TestRunner.h"
#include "TestDynamicArray.h"
#include "TestLinkedList.h"
#include "TestSequences.h"
#include "TestMapReduce.h"

int testsPassed = 0;
int testsFailed = 0;

int main() {
    RunDynamicArrayTests();
    RunLinkedListTests();
    RunSequencesTests();
    RunMapReduceTests();

    std::cout << "\n========================================" << std::endl;
    std::cout << "Успешно пройдено: " << testsPassed << std::endl;
    std::cout << "Провалено: " << testsFailed << std::endl;
    std::cout << "========================================" << std::endl;

    return testsFailed == 0 ? 0 : 1;
}