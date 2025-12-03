#include "ExpFunction.h"
#include <cmath>
#include <string>

double ExpFunction::operator()(double x) const {
    return std::exp(x);
}

double ExpFunction::GetDerivative(double x) const {
    // (e^x)' = e^x
    return std::exp(x);
}

std::string ExpFunction::ToString() const {
    return "exp(x)";
}

std::string ExpFunction::GetType() const {
    return "exp";
}