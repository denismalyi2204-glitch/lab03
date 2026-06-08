#include "formatter_ex.h"
#include "solver.h"
#include <iostream>

int main()
{
    try {
        // Решаем уравнение x^2 - 5x + 6 = 0
        auto [x1, x2] = solve_equation(1, -5, 6);
        
        std::cout << formatter_ex("Equation solved!") << std::endl;
        std::cout << "x1 = " << x1 << ", x2 = " << x2 << std::endl;
    } catch (const std::exception& e) {
        std::cerr << formatter_ex(e.what()) << std::endl;
    }
    
    return 0;
}
