#pragma once
#include "Figure.h"
class Triangle : public Figure
{
private:
	const double sideA, sideB, sideC;

public:
	Triangle(double, double, double);
	double perimeter() const override;
};

