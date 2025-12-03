#pragma once
#include "TFunction.h"

// Константная функция: f(x) = c, где c - вещественная константа
class ConstFunction : public TFunction {
private:
    double value_;

public:
    explicit ConstFunction(double value);
    double operator()(double x) const override;
    double GetDerivative(double x) const override;
    std::string ToString() const override;
    std::string GetType() const override;
    
    // получение значения константы
    double GetValue() const;
};