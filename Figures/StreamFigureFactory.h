#pragma once
#include "FigureFactory.h"
#include <string>
#include <istream>

class StreamFigureFactory : public FigureFactory
{
private: 
	std::istream& stream;

public: 
	StreamFigureFactory(std::istream&);
	std::unique_ptr<Figure> create() override;
};

