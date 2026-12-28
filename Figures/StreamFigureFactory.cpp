#include "StreamFigureFactory.h"

#include <sstream>
#include <vector>
#include <stdexcept>

#include "Triangle.h"
#include "Circle.h"
#include "Rectangle.h"

StreamFigureFactory::StreamFigureFactory(std::istream& stream) : stream(stream)
{
}

std::unique_ptr<Figure> StreamFigureFactory::create()
{
    std::string line;
    if (!std::getline(this->stream, line)) throw std::out_of_range("End of input reached!");
    std::istringstream stream(line);

    std::string type;
    stream >> type;

    double currentArg;
    std::vector<double> arguments;

    while (stream >> currentArg)
    {
        arguments.push_back(currentArg);
    }

    if (!stream.eof()) throw std::invalid_argument("Invalid non-numeric argument provided!");

    if (type == "triangle")
    {
        if (arguments.size() != 3) throw std::invalid_argument("Invalid amount of arguments for a triangle!");
        return std::make_unique<Triangle>(arguments[0], arguments[1], arguments[2]);
    }
    else if (type == "circle")
    {
        if (arguments.size() != 1) throw std::invalid_argument("Invalid amount of arguments for a circle!");
        return std::make_unique<Circle>(arguments[0]);
    }
    else if (type == "rectangle")
    {
        if (arguments.size() != 2) throw std::invalid_argument("Invalid amount of arguments for a rectangle!");
        return std::make_unique<Rectangle>(arguments[0], arguments[1]);
    }
    else throw std::invalid_argument("No such type of figure exists!");
}
