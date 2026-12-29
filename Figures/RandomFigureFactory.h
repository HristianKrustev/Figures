#pragma once
#include "FigureFactory.h"
#include <random>

class RandomFigureFactory : public FigureFactory
{
private:
	double minValue, maxValue;
	std::mt19937 generator;

public:
	RandomFigureFactory(double minValue = 1.0, double maxValue = 100.0);
	std::unique_ptr<Figure> create() override;
};

