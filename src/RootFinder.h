#pragma once
#include "TFunction.h"
#include <memory>

class RootFinder {
public:
    static double FindRoot(TFunctionPtr func, double initial_guess, 
                          int max_iterations, double step_size = 0.01);
};