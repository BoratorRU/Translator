#include <iostream>
#include <string>
#include <locale.h>
#include <windows.h>
#include "translator.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);

    std::cout << "=== Транслятор арифметических выражений ===\n";

    //Пример из задания
    std::string sample = "1.34+(2+4.56*(3-3))";
    try {
        std::cout << "Пример: " << sample << " = " << evaluate(sample) << "\n\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n\n";
    }

    //Ввод своих выражений
    std::cout << "Введите выражение (или exit для выхода):\n";
    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        if (input == "exit") break;
        if (input.empty()) continue;

        try {
            std::cout << "Ответ: " << evaluate(input) << "\n";
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }
    }

    return 0;
}
