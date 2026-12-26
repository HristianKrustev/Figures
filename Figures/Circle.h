#pragma once
#include "Figure.h"
class Circle : public Figure
{
private:
	const double radius;

public:
	Circle(double);
	double perimeter() const override;
};

