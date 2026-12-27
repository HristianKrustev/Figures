#include "Circle.h"
#define _USE_MATH_DEFINES
#include <limits>    
#include <cmath>
#include <stdexcept>
#include <sstream>
#include "math.h"

constexpr double MAX_VAL = std::numeric_limits<double>::max();

Circle::Circle(double radius) : radius(radius)
{
	if (!std::isfinite(radius) || radius <= 0)
		throw std::invalid_argument("Circle radius must be a positive number!");
	if (radius > MAX_VAL / (2 * M_PI))
		throw std::overflow_error("Perimeter exceeds double's capacity!");
}

Circle::Circle(const Circle& other) : radius(other.radius)
{
}

std::unique_ptr<Figure> Circle::clone() const
{
	return std::make_unique<Circle>(*this);
}

double Circle::perimeter() const
{
	return 2 * radius * M_PI;
}

std::string Circle::to_string() const
{
	std::ostringstream output;
	output << "circle " << radius;
	return output.str();
}
