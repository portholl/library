#include "ConstFunction.h"
#include <string>

ConstFunction::ConstFunction(double value) : value_(value) {}

double ConstFunction::operator()(double x) const {
    return value_;
}

double ConstFunction::GetDerivative(double x) const {
    return 0.0;
}

std::string ConstFunction::ToString() const {
    return std::to_string(value_);
}

std::string ConstFunction::GetType() const {
    return "const";
}

double ConstFunction::GetValue() const {
    return value_;
}