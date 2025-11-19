#pragma once

#include <QString>
#include <cmath>
#include <limits>

class Calculator
{
public:
    using Number = double;

    enum class Operation
    {
        NO_OPERATION,
        MULTIPLICATION,
        DIVISION,
        SUBSTRACTION,
        ADDITION,
        POWER
    };

    static Number Set(const QString& number);//принял решение не использовать;
    static Number Add(const QString& number1, const QString& number2);
    static Number Sub(const QString& number1, const QString& number2);
    static Number Mul(const QString& number1, const QString& number2);
    static Number Div(const QString& number1, const QString& number2);
    static Number Pow(const QString& number1, const QString& number2);
};
