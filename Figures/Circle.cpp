#include "Circle.h"
#define _USE_MATH_DEFINES
#include <limits>    
#include <cmath>
#include <stdexcept>

constexpr double MAX_VAL = std::numeric_limits<double>::max();

Circle::Circle(double radius) : radius(radius)
{
	if (!std::isfinite(radius) || radius <= 0)
		throw std::invalid_argument("Circle radius must be a positive number!");
	if (radius > MAX_VAL / (2 * M_PI))
		throw std::overflow_error("Perimeter exceeds double's capacity!");
}

double Circle::perimeter() const
{
	return 2 * radius * M_PI;
}
