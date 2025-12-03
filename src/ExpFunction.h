#pragma once
#include "TFunction.h"
//f(x) = e^x
class ExpFunction : public TFunction {
public:
    ExpFunction() = default;
    
    double operator()(double x) const override;
    double GetDerivative(double x) const override;
    std::string ToString() const override;
    std::string GetType() const override;
};