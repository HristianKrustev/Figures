#include "Triangle.h"
#include <limits>    
#include <cmath>
#include <stdexcept>
#include <sstream>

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

Triangle::Triangle(const Triangle& other) : sideA(other.sideA), sideB(other.sideB), sideC(other.sideC)
{
}

std::unique_ptr<Figure> Triangle::clone() const
{
	return std::make_unique<Triangle>(*this);
}

double Triangle::perimeter() const
{
	return sideA + sideB + sideC;
}

std::string Triangle::to_string() const
{
	std::ostringstream output;
	output << "triangle " << sideA << ' ' << sideB << ' ' << sideC;
	return output.str();
}
