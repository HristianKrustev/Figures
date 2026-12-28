#pragma once
#include <memory>
#include <string>
#include "Figure.h"

class FigureFactory
{
	

public:
	// virtual std::unique_ptr<Figure> create() = 0;
	// virtual ~FigureFactory() = default;

	std::unique_ptr<Figure> createFrom(const std::string&) const; // make protected?
};

