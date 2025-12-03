#include "TFunction.h"
#include "FunctionFactory.h"
#include "RootFinder.h"
#include <iostream>
#include <vector>
#include "SumFunction.h"
#include "SubtractFunction.h"
#include "MultiplyFunction.h"
#include "DivideFunction.h"

int main() {
    try {
        std::vector<TFunctionPtr> cont;
        auto f = FunctionFactory::Create("power", {2}); 
        cont.push_back(f);
        auto g = FunctionFactory::Create("polynomial", {7, 0, 3, 15});
        cont.push_back(g);
        
        for (const auto& ptr : cont) {
            std::cout << ptr->ToString() << " for x = 10 is " << (*ptr)(10) << std::endl;
        }
        
        auto p = f + g;
        std::cout << "Derivative of (x^2 + (7 + 3*x^2 + 15*x^3)) at x=1: " 
                  << p->GetDerivative(1) << std::endl;
        
        std::cout << "\n=== Additional Examples ===" << std::endl;
        
        auto ident = FunctionFactory::Create("ident");
        auto constant = FunctionFactory::Create("const", {5.0});
        auto exp_func = FunctionFactory::Create("exp");
        
        std::cout << "ident(3) = " << (*ident)(3) << std::endl;
        std::cout << "constant(100) = " << (*constant)(100) << std::endl;
        std::cout << "exp(1) = " << (*exp_func)(1) << std::endl;
        
        auto complex_expr = (f + constant) * (ident - exp_func);
        std::cout << "Complex expression at x=2: " << (*complex_expr)(2) << std::endl;
        std::cout << "Its derivative at x=2: " << complex_expr->GetDerivative(2) << std::endl;
        
        std::cout << "\n=== Root Finding Example ===" << std::endl;
        auto quadratic = FunctionFactory::Create("polynomial", {-4, 0, 1});
        double root = RootFinder::FindRoot(quadratic, 1.0, 100);
        std::cout << "Root of x^2 - 4 = 0 is approximately: " << root << std::endl;
        
        std::cout << "\n=== Exception Handling ===" << std::endl;
        try {
            auto invalid = FunctionFactory::Create("unknown_type");
        } catch (const std::logic_error& e) {
            std::cout << "Caught expected error: " << e.what() << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}