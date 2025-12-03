#include "IdentFunction.h"
#include <cmath>

double IdentFunction::operator()(double x) const {
    return x;  // f(x) = x
}

double IdentFunction::GetDerivative(double x) const {
    // f'(x) = 1
    return 1.0;
}

std::string IdentFunction::ToString() const {
    return "x";  // Просто "x"
}

std::string IdentFunction::GetType() const {
    return "ident";
}