#pragma once
#include "TFunction.h"
#include "SumFunction.h"
#include <memory>

class DivideFunction : public TFunction {
private:
    TFunctionPtr left_;
    TFunctionPtr right_;
    
public:
    DivideFunction(TFunctionPtr left, TFunctionPtr right);
    double operator()(double x) const override;
    double GetDerivative(double x) const override;
    std::string ToString() const override;
    std::string GetType() const override;
    
    TFunctionPtr GetLeft() const;
    TFunctionPtr GetRight() const;
    
private:
    void ValidateOperands() const;
    void CheckDivisionByZero(double denominator) const;
};

TFunctionPtr operator/(TFunctionPtr left, TFunctionPtr right);

template<typename A, typename B>
requires FunctionAndNotFunction<A, B>
TFunctionPtr operator/(const A& lhs, const B& rhs) {
    throw std::logic_error("Unsupported types for arithmetic operation");
}