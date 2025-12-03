#include "PowerFunction.h"
#include <cmath>
#include <string>

PowerFunction::PowerFunction(int power) : power_(power) {}

double PowerFunction::operator()(double x) const {
    return std::pow(x, power_);
}

double PowerFunction::GetDerivative(double x) const {
    // (x^n)' = n * x^(n-1)
    if (power_ == 0) {
        return 0.0;
    }
    return power_ * std::pow(x, power_ - 1);
}

std::string PowerFunction::ToString() const {
    return "x^" + std::to_string(power_);
}

std::string PowerFunction::GetType() const {
    return "power";
}

int PowerFunction::GetPower() const {
    return power_;
}