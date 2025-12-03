#include "PolynomialFunction.h"
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>

PolynomialFunction::PolynomialFunction(const std::vector<double>& coefficients) 
    : coefficients_(coefficients) {}

double PolynomialFunction::operator()(double x) const {
    double result = 0.0;
    double x_power = 1.0;  // x^0 = 1
    
    for (double coeff : coefficients_) {
        result += coeff * x_power;
        x_power *= x;
    }
    
    return result;
}

double PolynomialFunction::GetDerivative(double x) const {
    if (coefficients_.size() <= 1) {
        return 0.0; 
    }
    
    double result = 0.0;
    double x_power = 1.0;  // x^0 = 1
    
    // f'(x) = a1 + 2*a2*x + 3*a3*x^2 + ... + n*an*x^(n-1)
    for (size_t i = 1; i < coefficients_.size(); ++i) {
        result += coefficients_[i] * i * x_power;
        x_power *= x;
    }
    
    return result;
}

std::string PolynomialFunction::ToString() const {
    if (coefficients_.empty()) {
        return "0";
    }
    
    std::stringstream ss;
    bool first_term = true;
    
    for (int i = 0; i < coefficients_.size(); ++i) {
        double coeff = coefficients_[i];
        
        // Пропускаем нулевые коэффициенты
        if (coeff == 0.0) {
            continue;
        }
        
        if (!first_term) {
            ss << (coeff >= 0 ? " + " : " - ");
        } else {
            if (coeff < 0) {
                ss << "-";
            }
            first_term = false;
        }
        
        ss << FormatTerm(std::abs(coeff), i);
    }
    
    if (first_term) {
        return "0";
    }
    
    return ss.str();
}

std::string PolynomialFunction::GetType() const {
    return "polynomial";
}

const std::vector<double>& PolynomialFunction::GetCoefficients() const {
    return coefficients_;
}

size_t PolynomialFunction::GetDegree() const {
    if (coefficients_.empty()) {
        return 0;
    }
    return coefficients_.size() - 1;
}

std::string PolynomialFunction::FormatTerm(double coefficient, int power) const {
    std::stringstream ss;
    
    if (power == 0) {
        ss << std::fixed << std::setprecision(2) << coefficient;
    } else if (power == 1) {
        // Линейный член
        if (coefficient != 1.0) {
            ss << coefficient << "*";
        }
        ss << "x";
    } else {
        // Степенной член
        if (coefficient != 1.0) {
            ss << coefficient << "*";
        }
        ss << "x^" << power;
    }
    
    return ss.str();
}