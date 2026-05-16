#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

#include <iostream>
#include <string>

extern int testsPassed;
extern int testsFailed;

template <typename T>
void CheckEqual(const T& expected, const T& actual, const std::string& testName, const std::string& inputContext = "", const std::string& hint = "") {
    if (expected == actual) {
        std::cout << "[ OK ] " << testName << std::endl;
        testsPassed++;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        if (!inputContext.empty()) {
            std::cout << "       -> Что ввели: " << inputContext << std::endl;
        }
        std::cout << "       -> Ожидалось: " << expected << std::endl;
        std::cout << "       -> Получено:  " << actual << std::endl;
        if (!hint.empty()) {
            std::cout << "       -> Подсказка: " << hint << std::endl;
        }
        std::cout << "       ----------------------------------------" << std::endl;
        testsFailed++;
    }
}

void CheckTrue(bool condition, const std::string& testName, const std::string& inputContext = "", const std::string& hint = "") {
    if (condition) {
        std::cout << "[ OK ] " << testName << std::endl;
        testsPassed++;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        if (!inputContext.empty()) {
            std::cout << "       -> Что ввели: " << inputContext << std::endl;
        }
        if (!hint.empty()) {
            std::cout << "       -> Подсказка: " << hint << std::endl;
        }
        std::cout << "       ----------------------------------------" << std::endl;
        testsFailed++;
    }
}

#endif