#pragma once
#include "Figure.h"
class Circle : public Figure
{
private:
	const double radius;

public:
	Circle(double);
	Circle(const Circle&);
	std::unique_ptr<Figure> clone() const override;

	double perimeter() const override;
	std::string to_string() const override;
};

