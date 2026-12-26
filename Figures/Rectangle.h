#pragma once
#include "Figure.h"
class Rectangle : public Figure
{
private:
	const double sideA, sideB;

public:
	Rectangle(double, double);
	double perimeter() const override;
};

