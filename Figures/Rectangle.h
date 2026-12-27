#pragma once
#include "Figure.h"
class Rectangle : public Figure
{
private:
	const double sideA, sideB;

public:
	Rectangle(double, double);
	Rectangle(const Rectangle&);
	std::unique_ptr<Figure> clone() const override;

	double perimeter() const override;
	std::string to_string() const override;
};

