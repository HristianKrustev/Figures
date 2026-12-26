#include "Triangle.h"
#include <limits>    
#include <cmath>
#include <stdexcept>

constexpr double MAX_VAL = std::numeric_limits<double>::max();

Triangle::Triangle(double sideA, double sideB, double sideC) : sideA(sideA), sideB(sideB), sideC(sideC)
{
	if (!std::isfinite(sideA) || !std::isfinite(sideB) || !std::isfinite(sideC) ||
		sideA <= 0 || sideB <= 0 || sideC <= 0)
		throw std::invalid_argument("Triangle sides must be positive numbers!");
	if (sideA > MAX_VAL - sideB || sideC > MAX_VAL - sideA - sideB)
		throw std::overflow_error("Perimeter exceeds double's capacity!");
	if (sideA + sideB <= sideC || sideA + sideC <= sideB || sideB + sideC <= sideA)
		throw std::invalid_argument("Invalid triangle!");
}

double Triangle::perimeter() const
{
	return sideA + sideB + sideC;
}
