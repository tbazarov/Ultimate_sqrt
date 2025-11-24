#include <iostream>
#include <vector>
#include <list>
#include <map>
#include "ultimate_sqrt.hpp"

int main() 
{
    auto result = ultimate_sqrt(25);
    std::cout << "sqrt(25) = " << result << std::endl;

    std::vector<double> v = {4.0, 9.0, 16.0};
    auto sqrt_v = ultimate_sqrt(v);
    for (auto x : sqrt_v) std::cout << x << " ";
    std::cout << std::endl;

    return 0;
}