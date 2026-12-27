#pragma once
#include "Figure.h"
class Triangle : public Figure
{
private:
	const double sideA, sideB, sideC;

public:
	Triangle(double, double, double);
	Triangle(const Triangle&);
	std::unique_ptr<Figure> clone() const override;

	double perimeter() const override;
	std::string to_string() const override;
};

