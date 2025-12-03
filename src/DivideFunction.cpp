#include "DivideFunction.h"
#include <stdexcept>
#include <sstream>
#include <cmath>

DivideFunction::DivideFunction(TFunctionPtr left, TFunctionPtr right)
    : left_(left), right_(right) {
    ValidateOperands();
}

double DivideFunction::operator()(double x) const {
    ValidateOperands();
    double denominator = (*right_)(x);
    CheckDivisionByZero(denominator);
    return (*left_)(x) / denominator;
}

double DivideFunction::GetDerivative(double x) const {
    ValidateOperands();
    
    // (f/g)' = (f'*g - f*g') / g^2
    double f = (*left_)(x);
    double g = (*right_)(x);
    double f_prime = left_->GetDerivative(x);
    double g_prime = right_->GetDerivative(x);
    
    CheckDivisionByZero(g);
    
    return (f_prime * g - f * g_prime) / (g * g);
}

std::string DivideFunction::ToString() const {
    ValidateOperands();
    return "(" + left_->ToString() + " / " + right_->ToString() + ")";
}

std::string DivideFunction::GetType() const {
    return "divide";
}

TFunctionPtr DivideFunction::GetLeft() const {
    return left_;
}

TFunctionPtr DivideFunction::GetRight() const {
    return right_;
}

void DivideFunction::ValidateOperands() const {
    if (!left_ || !right_) {
        throw std::logic_error("DivideFunction: null operands");
    }
}

void DivideFunction::CheckDivisionByZero(double denominator) const {
    if (std::abs(denominator) < 0) {
        throw std::logic_error("Division by zero");
    }
}

// Реализация перегруженного оператора /
TFunctionPtr operator/(TFunctionPtr left, TFunctionPtr right) {
    return std::make_shared<DivideFunction>(left, right);
}