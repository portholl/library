#include "FunctionFactory.h"
#include "IdentFunction.h"
#include "ConstFunction.h"
#include "PowerFunction.h"
#include "ExpFunction.h"
#include "PolynomialFunction.h"
#include <stdexcept>

TFunctionPtr FunctionFactory::Create(const std::string& type, const std::vector<double>& params) {
    if (type == "ident") {
        return CreateIdent();
    } else if (type == "const") {
        if (params.empty()) {
            throw std::logic_error("Const function requires value parameter");
        }
        return CreateConst(params[0]);
    } else if (type == "power") {
        if (params.empty()) {
            throw std::logic_error("Power function requires exponent parameter");
        }
        return CreatePower(static_cast<int>(params[0]));
    } else if (type == "exp") {
        return CreateExp();
    } else if (type == "polynomial") {
        return CreatePolynomial(params);
    } else {
        throw std::logic_error("Unknown function type: " + type);
    }
}

TFunctionPtr FunctionFactory::CreateIdent() {
    return std::make_shared<IdentFunction>();
}

TFunctionPtr FunctionFactory::CreateConst(double value) {
    return std::make_shared<ConstFunction>(value);
}

TFunctionPtr FunctionFactory::CreatePower(int exponent) {
    return std::make_shared<PowerFunction>(exponent);
}

TFunctionPtr FunctionFactory::CreateExp() {
    return std::make_shared<ExpFunction>();
}

TFunctionPtr FunctionFactory::CreatePolynomial(const std::vector<double>& coefficients) {
    return std::make_shared<PolynomialFunction>(coefficients);
}