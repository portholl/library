#pragma once
#include "TFunction.h"
#include <memory>
#include <stdexcept>
#include <concepts>

class SumFunction : public TFunction {
private:
    TFunctionPtr left_;
    TFunctionPtr right_;
    
public:
    SumFunction(TFunctionPtr left, TFunctionPtr right);
    double operator()(double x) const override;
    double GetDerivative(double x) const override;
    std::string ToString() const override;
    std::string GetType() const override;
    
    TFunctionPtr GetLeft() const;
    TFunctionPtr GetRight() const;
    
private:
    void ValidateOperands() const;
};

TFunctionPtr operator+(TFunctionPtr left, TFunctionPtr right);

template<typename A, typename B>
concept FunctionAndNotFunction = 
        (std::is_same_v<A, TFunctionPtr> && !std::is_same_v<B, TFunctionPtr>) ||
        (!std::is_same_v<A, TFunctionPtr> && std::is_same_v<B, TFunctionPtr>);

template<typename A, typename B>
requires FunctionAndNotFunction<A, B>
TFunctionPtr operator+(const A& lhs, const B& rhs) {
    throw std::logic_error("Unsupported types for arithmetic operation");
}