#include "pch.h"
#include "CppUnitTest.h"

#define _USE_MATH_DEFINES
#include "math.h"

#include "Figure.h"
#include "FigureFactory.h"
#include "Triangle.h"
#include "Circle.h"
#include "Rectangle.h"

#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace FigureUnitTests
{
    TEST_CLASS(TriangleTests)
    {
    public:

        TEST_METHOD(ValidConstructionAndPerimeter)
        {
            Triangle triangle(3.0, 4.0, 5.0);

            Assert::AreEqual(12.0, triangle.perimeter(), 1e-10);
        }

        TEST_METHOD(TriangleToStringReturnsCorrectFormat)
        {
            Triangle triangle(2.0, 3.0, 4.0);

            Assert::AreEqual(std::string("triangle 2 3 4"), triangle.to_string());
        }

        TEST_METHOD(CloneCreatesCorrectTriangleCopy)
        {
            Triangle original(3.0, 4.0, 5.0);

            std::unique_ptr<Figure> copy = original.clone();

            Assert::IsNotNull(copy.get());
            Assert::AreEqual(12.0, copy->perimeter(), 1e-10);
            Assert::AreEqual(std::string("triangle 3 4 5"), copy->to_string());
        }

        TEST_METHOD(RejectsZeroSide)
        {
            Assert::ExpectException<std::invalid_argument>([] {Triangle triangle(0.0, 4.0, 5.0);});
        }

        TEST_METHOD(RejectsNegativeSide)
        {
            Assert::ExpectException<std::invalid_argument>([] {Triangle triangle(-3.0, 4.0, 5.0);});
        }

        TEST_METHOD(RejectsNaNSide)
        {
            constexpr double nan = std::numeric_limits<double>::quiet_NaN();

            Assert::ExpectException<std::invalid_argument>([nan] {Triangle triangle(3.0, nan, 5.0);});
        }

        TEST_METHOD(RejectsInfiniteSide)
        {
            constexpr double inf = std::numeric_limits<double>::infinity();

            Assert::ExpectException<std::invalid_argument>([inf] {Triangle triangle(3.0, 4.0, inf);});
        }

        TEST_METHOD(RejectsInvalidTriangleInequality)
        {
            Assert::ExpectException<std::invalid_argument>([] {Triangle triangle(2.0, 3.0, 6.0);});
        }

        TEST_METHOD(RejectsDegenerateTriangle)
        {
            Assert::ExpectException<std::invalid_argument>([] {Triangle triangle(2.0, 3.0, 5.0);});
        }

        TEST_METHOD(ThrowsOnPerimeterOverflow)
        {
            constexpr double max = std::numeric_limits<double>::max();

            Assert::ExpectException<std::overflow_error>([max] {Triangle triangle(max / 2.0, max / 2.0, max / 2.0);});
        }
    };


    TEST_CLASS(CircleTests)
    {
    public:

        TEST_METHOD(ValidConstructionAndPerimeter)
        {
            Circle circle(1.0);

            const double expected = 2.0 * std::acos(-1.0);

            Assert::AreEqual(expected, circle.perimeter(), 1e-10);
        }

        TEST_METHOD(CircleToStringReturnsCorrectFormat)
        {
            Circle circle(5.0);

            Assert::AreEqual(std::string("circle 5"), circle.to_string());
        }

        TEST_METHOD(CloneCreatesCorrectCircleCopy)
        {
            Circle original(5.0);

            std::unique_ptr<Figure> copy = original.clone();

            Assert::IsNotNull(copy.get());
            Assert::AreEqual(2.0 * M_PI * 5.0, copy->perimeter(), 1e-10);
            Assert::AreEqual(std::string("circle 5"),copy->to_string());
        }

        TEST_METHOD(RejectsZeroRadius)
        {
            Assert::ExpectException<std::invalid_argument>([] {Circle circle(0.0);});
        }

        TEST_METHOD(RejectsNegativeRadius)
        {
            Assert::ExpectException<std::invalid_argument>([] {Circle circle(-1.0);});
        }

        TEST_METHOD(RejectsNaNRadius)
        {
            constexpr double nan = std::numeric_limits<double>::quiet_NaN();

            Assert::ExpectException<std::invalid_argument>([nan] {Circle circle(nan);});
        }

        TEST_METHOD(RejectsInfiniteRadius)
        {
            constexpr double inf = std::numeric_limits<double>::infinity();

            Assert::ExpectException<std::invalid_argument>([inf] {Circle circle(inf);});
        }

        TEST_METHOD(ThrowsOnPerimeterOverflow)
        {
            constexpr double max = std::numeric_limits<double>::max();

            Assert::ExpectException<std::overflow_error>([max] {Circle circle(max);});
        }
    };


    TEST_CLASS(RectangleTests)
    {
    public:

        TEST_METHOD(ValidConstructionAndPerimeter)
        {
            Rectangle rectangle(3.0, 4.0);

            Assert::AreEqual(14.0, rectangle.perimeter(), 1e-10);
        }

        TEST_METHOD(RectangleToStringReturnsCorrectFormat)
        {
            Rectangle rectangle(6.0, 7.0);

            Assert::AreEqual(std::string("rectangle 6 7"), rectangle.to_string());
        }

        TEST_METHOD(CloneCreatesCorrectRectangleCopy)
        {
            Rectangle original(3.0, 4.0);

            std::unique_ptr<Figure> copy = original.clone();

            Assert::IsNotNull(copy.get());
            Assert::AreEqual(14.0, copy->perimeter(), 1e-10);
            Assert::AreEqual(std::string("rectangle 3 4"), copy->to_string());
        }

        TEST_METHOD(RejectsZeroSide)
        {
            Assert::ExpectException<std::invalid_argument>([] {Rectangle rectangle(0.0, 4.0);});
        }

        TEST_METHOD(RejectsNegativeSide)
        {
            Assert::ExpectException<std::invalid_argument>([] {Rectangle rectangle(-3.0, 4.0);});
        }

        TEST_METHOD(RejectsNaNSide)
        {
            constexpr double nan = std::numeric_limits<double>::quiet_NaN();

            Assert::ExpectException<std::invalid_argument>([nan] {Rectangle rectangle(3.0, nan);});
        }

        TEST_METHOD(RejectsInfiniteSide)
        {
            constexpr double inf = std::numeric_limits<double>::infinity();

            Assert::ExpectException<std::invalid_argument>([inf] {Rectangle rectangle(3.0, inf);});
        }

        TEST_METHOD(ThrowsOnPerimeterOverflow)
        {
            constexpr double max = std::numeric_limits<double>::max();

            Assert::ExpectException<std::overflow_error>([max] {Rectangle rectangle(max * 0.75, 1.0);});
        }
    };


    TEST_CLASS(FigurePolymorphismTests)
    {
    public:

        TEST_METHOD(ConcreteFiguresWorkThroughBaseClass)
        {
            std::vector<std::unique_ptr<Figure>> figures;

            figures.push_back(std::make_unique<Triangle>(3.0, 4.0, 5.0));
            figures.push_back(std::make_unique<Circle>(1.0));
            figures.push_back(std::make_unique<Rectangle>(3.0, 4.0));

            Assert::AreEqual(12.0, figures[0]->perimeter(), 1e-10);
            Assert::AreEqual(2.0 * std::acos(-1.0), figures[1]->perimeter(), 1e-10);
            Assert::AreEqual(14.0, figures[2]->perimeter(), 1e-10);
        }

        TEST_METHOD(ConcreteFiguresStringConversion)
        {
            std::vector<std::unique_ptr<Figure>> figures;

            figures.push_back(std::make_unique<Triangle>(3.0, 4.0, 5.0));
            figures.push_back(std::make_unique<Circle>(1.0));
            figures.push_back(std::make_unique<Rectangle>(3.0, 4.0));

            Assert::AreEqual(std::string("triangle 3 4 5"), figures[0]->to_string());
            Assert::AreEqual(std::string("circle 1"), figures[1]->to_string());
            Assert::AreEqual(std::string("rectangle 3 4"), figures[2]->to_string());
        }
    };

    TEST_CLASS(FigurePrototypeTests)
    {
    public:

        TEST_METHOD(CloneWorksPolymorphically)
        {
            std::vector<std::unique_ptr<Figure>> figures;

            figures.push_back(std::make_unique<Triangle>(3.0, 4.0, 5.0));
            figures.push_back(std::make_unique<Circle>(5.0));
            figures.push_back(std::make_unique<Rectangle>(3.0, 4.0));

            for (const auto& figure : figures)
            {
                std::unique_ptr<Figure> copy = figure->clone();

                Assert::IsNotNull(copy.get());
                Assert::AreEqual(figure->perimeter(), copy->perimeter(), 1e-10);
                Assert::AreEqual(figure->to_string(), copy->to_string());
            }
        }

        TEST_METHOD(CloneCreatesSeparateObject)
        {
            std::unique_ptr<Figure> original = std::make_unique<Circle>(5.0);
            std::unique_ptr<Figure> copy = original->clone();

            Assert::IsNotNull(copy.get());
            Assert::IsTrue(original.get() != copy.get());
            Assert::AreEqual(original->to_string(), copy->to_string());
        }
    };

    TEST_CLASS(FigureFactoryTests)
    {
    public:

        TEST_METHOD(CreatesTriangleFromString)
        {
            FigureFactory factory;

            std::unique_ptr<Figure> figure = factory.createFrom("triangle 3 4 5");

            Assert::IsNotNull(figure.get());
            Assert::AreEqual(12.0, figure->perimeter(), 1e-10);
            Assert::AreEqual(std::string("triangle 3 4 5"), figure->to_string());
        }

        TEST_METHOD(CreatesCircleFromString)
        {
            FigureFactory factory;

            std::unique_ptr<Figure> figure = factory.createFrom("circle 5");

            Assert::IsNotNull(figure.get());
            Assert::AreEqual(2.0 * M_PI * 5.0, figure->perimeter(), 1e-10);
            Assert::AreEqual(std::string("circle 5"), figure->to_string());
        }

        TEST_METHOD(CreatesRectangleFromString)
        {
            FigureFactory factory;

            std::unique_ptr<Figure> figure = factory.createFrom("rectangle 4 8");

            Assert::IsNotNull(figure.get());
            Assert::AreEqual(24.0, figure->perimeter(), 1e-10);
            Assert::AreEqual(std::string("rectangle 4 8"), figure->to_string());
        }

        TEST_METHOD(AcceptsAdditionalWhitespace)
        {
            FigureFactory factory;

            std::unique_ptr<Figure> figure = factory.createFrom("  circle    5  ");

            Assert::AreEqual(2.0 * M_PI * 5.0, figure->perimeter(), 1e-10);
        }

        TEST_METHOD(RejectsUnknownFigureType)
        {
            FigureFactory factory;

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("pentagon 5 5 5 5 5"); });
        }

        TEST_METHOD(RejectsEmptyInput)
        {
            FigureFactory factory;

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom(""); });
        }

        TEST_METHOD(RejectsMissingParameters)
        {
            FigureFactory factory;

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("circle"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("rectangle 4"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("triangle 3 4"); });
        }

        TEST_METHOD(RejectsAdditionalParameters)
        {
            FigureFactory factory;

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("circle 5 6"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("rectangle 4 8 10"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("triangle 3 4 5 6"); });
        }

        TEST_METHOD(RejectsNonNumericParameters)
        {
            FigureFactory factory;

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("circle abc"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("rectangle 4 abc"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("triangle 3 xyz 5"); });
        }

        TEST_METHOD(RejectsTrailingNonNumericText)
        {
            FigureFactory factory;

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("circle 5 abc"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("circle 3.5xyz"); });
        }

        TEST_METHOD(PropagatesInvalidFigureParameters)
        {
            FigureFactory factory;

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("circle -3"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("rectangle 0 5"); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.createFrom("triangle 2 3 6"); });
        }
    };
}
