#pragma once
#include "TFunction.h"
#include <memory>
#include <vector>
#include <string>

class FunctionFactory {
public:
    // Создает функцию указанного типа с заданными параметрами
    static TFunctionPtr Create(const std::string& type, const std::vector<double>& params = {});
    
    static TFunctionPtr CreateIdent();
    static TFunctionPtr CreateConst(double value);
    static TFunctionPtr CreatePower(int exponent);
    static TFunctionPtr CreateExp();
    static TFunctionPtr CreatePolynomial(const std::vector<double>& coefficients);
    
private:
    FunctionFactory() = delete;
};