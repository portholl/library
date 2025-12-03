#pragma once
#include "TFunction.h"

// Тождественная функция: f(x) = x
class IdentFunction : public TFunction {
public:
    IdentFunction() = default;
    
    double operator()(double x) const override;
    double GetDerivative(double x) const override;
    std::string ToString() const override;
    std::string GetType() const override;
};