#include "RootFinder.h"
#include <cmath>
#include <iostream> 
double RootFinder::FindRoot(TFunctionPtr func, double initial_guess, 
                           int max_iterations, double step_size) {
    double x = initial_guess;
    
    for (int i = 0; i < max_iterations; ++i) {
        double value = (*func)(x);      // f(x)
        double derivative = func->GetDerivative(x);  // f'(x)
        
        // Проверяем, не нашли ли мы уже корень (f(x) ≈ 0)
        if (std::abs(value) < 1e-12) {
            std::cout << "Converged after " << i << " iterations" << std::endl;
            break;
        }
        if (std::abs(derivative) > 1e-12) { // Избегаем деления на 0
            x = x - step_size * (value / derivative);
        } else {
            std::cout << "Zero derivative encountered after " << i << " iterations" << std::endl;
            break; // Производная слишком мала
        }
    }
    return x;
}