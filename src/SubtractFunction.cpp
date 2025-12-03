#include "SubtractFunction.h"
#include <stdexcept>
#include <sstream>

SubtractFunction::SubtractFunction(TFunctionPtr left, TFunctionPtr right)
    : left_(left), right_(right) {
    ValidateOperands();
}

double SubtractFunction::operator()(double x) const {
    ValidateOperands();
    return (*left_)(x) - (*right_)(x);
}

double SubtractFunction::GetDerivative(double x) const {
    ValidateOperands();
    // (f - g)' = f' - g'
    return left_->GetDerivative(x) - right_->GetDerivative(x);
}

std::string SubtractFunction::ToString() const {
    ValidateOperands();
    return "(" + left_->ToString() + " - " + right_->ToString() + ")";
}

std::string SubtractFunction::GetType() const {
    return "subtract";
}

TFunctionPtr SubtractFunction::GetLeft() const {
    return left_;
}

TFunctionPtr SubtractFunction::GetRight() const {
    return right_;
}

void SubtractFunction::ValidateOperands() const {
    if (!left_ || !right_) {
        throw std::logic_error("SubtractFunction: null operands");
    }
}

TFunctionPtr operator-(TFunctionPtr left, TFunctionPtr right) {
    return std::make_shared<SubtractFunction>(left, right);
}