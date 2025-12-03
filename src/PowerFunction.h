#pragma once
#include "TFunction.h"

// Степенная функция: f(x) = x^n, где n - целая степень
class PowerFunction : public TFunction {
private:
    int power_;

public:
    explicit PowerFunction(int power);
    
    double operator()(double x) const override;
    double GetDerivative(double x) const override;
    std::string ToString() const override;
    std::string GetType() const override;
    
    // получение показателя степени
    int GetPower() const;
};