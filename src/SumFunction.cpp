#include "SumFunction.h"
#include <stdexcept>
#include <sstream>

SumFunction::SumFunction(TFunctionPtr left, TFunctionPtr right)
    : left_(left), right_(right) {
    ValidateOperands();
}

double SumFunction::operator()(double x) const {
    ValidateOperands();
    return (*left_)(x) + (*right_)(x);
}

double SumFunction::GetDerivative(double x) const {
    ValidateOperands();
    // (f + g)' = f' + g'
    return left_->GetDerivative(x) + right_->GetDerivative(x);
}

std::string SumFunction::ToString() const {
    ValidateOperands();
    return "(" + left_->ToString() + " + " + right_->ToString() + ")";
}

std::string SumFunction::GetType() const {
    return "sum";
}

TFunctionPtr SumFunction::GetLeft() const {
    return left_;
}

TFunctionPtr SumFunction::GetRight() const {
    return right_;
}

void SumFunction::ValidateOperands() const {
    if (!left_ || !right_) {
        throw std::logic_error("SumFunction: null operands");
    }
}

TFunctionPtr operator+(TFunctionPtr left, TFunctionPtr right) {
    return std::make_shared<SumFunction>(left, right);
}