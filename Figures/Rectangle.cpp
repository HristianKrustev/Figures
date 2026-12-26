#include "Rectangle.h"
#include <limits>   
#include <cmath>
#include <stdexcept>
#include <catch2/catch_test_macros.hpp>


constexpr double MAX_VAL = std::numeric_limits<double>::max();

Rectangle::Rectangle(double sideA, double sideB) : sideA(sideA), sideB(sideB)
{
	if (!std::isfinite(sideA) || !std::isfinite(sideB) || sideA <= 0 || sideB <= 0) 
		throw std::invalid_argument("Rectangle sides must be positive numbers!");
	if (sideA > MAX_VAL / 2 || sideB > (MAX_VAL / 2) - sideA)
		throw std::overflow_error("Perimeter exceeds double's capacity!");
}

double Rectangle::perimeter() const
{
	return 2 * sideA + 2 * sideB;
}
