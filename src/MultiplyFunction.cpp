#include "MultiplyFunction.h"
#include <stdexcept>
#include <sstream>

MultiplyFunction::MultiplyFunction(TFunctionPtr left, TFunctionPtr right)
    : left_(left), right_(right) {
    ValidateOperands();
}

double MultiplyFunction::operator()(double x) const {
    ValidateOperands();
    // f(x) = left(x) * right(x)
    return (*left_)(x) * (*right_)(x);
}

double MultiplyFunction::GetDerivative(double x) const {
    ValidateOperands();
    // (f*g)' = f'*g + f*g'
    double f = (*left_)(x);
    double g = (*right_)(x);
    double f_prime = left_->GetDerivative(x);
    double g_prime = right_->GetDerivative(x);
    return f_prime * g + f * g_prime;
}

std::string MultiplyFunction::ToString() const {
    ValidateOperands();
    return "(" + left_->ToString() + " * " + right_->ToString() + ")";
}

std::string MultiplyFunction::GetType() const {
    return "multiply";
}

TFunctionPtr MultiplyFunction::GetLeft() const {
    return left_;
}

TFunctionPtr MultiplyFunction::GetRight() const {
    return right_;
}

void MultiplyFunction::ValidateOperands() const {
    if (!left_ || !right_) {
        throw std::logic_error("MultiplyFunction: null operands");
    }
}

TFunctionPtr operator*(TFunctionPtr left, TFunctionPtr right) {
    return std::make_shared<MultiplyFunction>(left, right);
}