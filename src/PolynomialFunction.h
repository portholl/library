#pragma once
#include "TFunction.h"
#include <vector>

// f(x) = a0 + a1*x + a2*x^2 + ... + an*x^n
class PolynomialFunction : public TFunction {
private:
    std::vector<double> coefficients_;

public:
    explicit PolynomialFunction(const std::vector<double>& coefficients);
    double operator()(double x) const override;
    double GetDerivative(double x) const override;
    std::string ToString() const override;
    std::string GetType() const override;
    const std::vector<double>& GetCoefficients() const;
    size_t GetDegree() const;
    
private:
    std::string FormatTerm(double coefficient, int power) const;
};