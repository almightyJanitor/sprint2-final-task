#include "calculator.h"

Calculator::Number Calculator::Set(const QString& number)
{
    // решил не использовать
    return number.toDouble();
}

Calculator::Number Calculator::Add(const QString& number1, const QString& number2)
{
    return number1.toDouble() + number2.toDouble();
}

Calculator::Number Calculator::Sub(const QString& number1, const QString& number2)
{
    return number1.toDouble() - number2.toDouble();
}

Calculator::Number Calculator::Mul(const QString& number1, const QString& number2)
{
    return number1.toDouble() * number2.toDouble();
}

Calculator::Number Calculator::Div(const QString& number1, const QString& number2)
{
    const Number divisor = number2.toDouble();

    if (divisor == 0.0) {
        return std::numeric_limits<Number>::infinity();
    }

    return number1.toDouble() / divisor;
}

Calculator::Number Calculator::Pow(const QString& number1, const QString& number2)
{
    return std::pow(number1.toDouble(), number2.toDouble());
}
