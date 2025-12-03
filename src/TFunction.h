#pragma once
#include <memory>
#include <string>

class TFunction {
public:
    virtual ~TFunction() = default;
    
    // Вычисление значения функции в точке x
    virtual double operator()(double x) const = 0;
    
    // Вычисление производной функции в точке x
    virtual double GetDerivative(double x) const = 0;
    
    // Строковое представление функции
    virtual std::string ToString() const = 0;
    
    // Получение типа функции (для идентификации)
    virtual std::string GetType() const = 0;
};

using TFunctionPtr = std::shared_ptr<TFunction>;