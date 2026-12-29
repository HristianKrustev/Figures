#include "RandomFigureFactory.h"

#include <cmath>
#include <stdexcept>

#include "Triangle.h"
#include "Circle.h"
#include "Rectangle.h"

RandomFigureFactory::RandomFigureFactory(double minValue, double maxValue) : minValue(minValue), maxValue(maxValue), generator(std::random_device{}())
{
	if (!std::isfinite(minValue) || !std::isfinite(maxValue) ||
		minValue <= 0 || maxValue <= 0)
		throw std::invalid_argument("Figure argument range numbers must be positive numbers!");
	if (minValue > maxValue) throw std::invalid_argument("Maximum must be larger than minimum!");
}

std::unique_ptr<Figure> RandomFigureFactory::create()
{
    std::uniform_int_distribution<int> distInt(1, 3);
    int type = distInt(generator);
    
    std::uniform_real_distribution<double> distReal(minValue, maxValue);

    if (type == 1)
    {
        double sideA = distReal(generator), sideB = distReal(generator);
        double tempMin = (std::abs(sideA - sideB) < minValue) ? minValue : std::abs(sideA - sideB),
            tempMax = (sideA + sideB > maxValue) ? maxValue : sideA + sideB;
        std::uniform_real_distribution<double> tempDist(tempMin, tempMax);
        double sideC = tempDist(generator);
        return std::make_unique<Triangle>(sideA, sideB, sideC);
    }
    else if (type == 2)
    {
        double radius = distReal(generator);
        return std::make_unique<Circle>(radius);
    }
    else if (type == 3)
    {
        double sideA = distReal(generator), sideB = distReal(generator);
        return std::make_unique<Rectangle>(sideA, sideB);
    }
    throw std::invalid_argument("No such type of figure exists!");
}
