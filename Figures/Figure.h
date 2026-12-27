#pragma once
#include "StringConvertible.h"
#include <memory>

class Figure : public StringConvertible
{
public:
	virtual double perimeter() const = 0;
	virtual std::unique_ptr<Figure> clone() const = 0;
	virtual ~Figure() = default;
};

