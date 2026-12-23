#pragma once
#include <string>
#include <stack>
#include <stdexcept>
#include <cctype>

//Приоритет операций
inline int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0; 
}

//Достаем два числа и знак, считаем и кладем результат обратно
inline void calculateTop(std::stack<double>& nums, std::stack<char>& ops) {
    if (nums.size() < 2) {
        throw std::invalid_argument("Ошибка в выражении, не хватает чисел");
    }
    double b = nums.top(); nums.pop();
    double a = nums.top(); nums.pop();
    char op = ops.top(); ops.pop();

    if (op == '+') nums.push(a + b);
    else if (op == '-') nums.push(a - b);
    else if (op == '*') nums.push(a * b);
    else if (op == '/') {
        if (b == 0.0) throw std::runtime_error("Деление на ноль");
        nums.push(a / b);
    }
}

enum class State {
    WAIT_NUMBER, // ожидаем число или открывающую скобку
	WAIT_OPERATOR // ожидаем оператор или закрывающую скобку
};

//функция подсчета
inline double evaluate(const std::string& expr) {
    std::stack<double> nums; //стек чисел
    std::stack<char> ops;    //стек операций и скобок

    State state = State::WAIT_NUMBER;

    for (size_t i = 0; i < expr.length(); ++i) {
        char ch = expr[i];

        if (ch == ' ') continue; // пропускаем пробелы

        //Если цифра или точка, тогда считываем число целиком
        if (std::isdigit(ch) || ch == '.') {

            if (state != State::WAIT_NUMBER)
                throw std::invalid_argument("Ожидался оператор");

            std::string numStr;
            int dots = 0;
            while (i < expr.length() && (std::isdigit(expr[i]) || expr[i] == '.')) {
                if (expr[i] == '.') dots++;
                numStr += expr[i++];
            }
            if (dots > 1 || numStr == ".") {
                throw std::invalid_argument("Некорректное число");
            }
            nums.push(std::stod(numStr));
			--i; //уменьшаем индекс, так как внешний цикл увеличит его
            state = State::WAIT_OPERATOR;
        }
        //Открывающая скобка
        else if (ch == '(') {

            if (state != State::WAIT_NUMBER)
                throw std::invalid_argument("Ожидался оператор");

            ops.push(ch);
        }
        //Закрывающая скобка
        else if (ch == ')') {
            if (state != State::WAIT_OPERATOR)
                throw std::invalid_argument("Ожидалось число");
            while (!ops.empty() && ops.top() != '(') {
                calculateTop(nums, ops);
            }
            if (ops.empty()) {
                throw std::invalid_argument("Лишняя закрывающая скобка");
            }
			ops.pop(); //убираем открывающую скобку
        }
        //Операторы +, -, *, /
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {

            if (state != State::WAIT_OPERATOR)
                throw std::invalid_argument("Ожидалось число");

            while (!ops.empty() && priority(ops.top()) >= priority(ch)) {
                calculateTop(nums, ops);
            }
            ops.push(ch);
            state = State::WAIT_NUMBER;
        }
        else {
            throw std::invalid_argument("Недопустимый символ");
        }
    }
    if (state != State::WAIT_OPERATOR)
        throw std::invalid_argument("Незавершённое выражение");
    //Досчитываем оставшиеся операции в стеке
    while (!ops.empty()) {
        if (ops.top() == '(') {
            throw std::invalid_argument("Не закрыта скобка");
        }
        calculateTop(nums, ops);
    }

    if (nums.size() != 1) {
        throw std::invalid_argument("Синтаксическая ошибка");
    }
    return nums.top();
}
