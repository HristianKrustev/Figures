#include "pch.h"
#include "CppUnitTest.h"

#define _USE_MATH_DEFINES
#include "math.h"

#include "Figure.h"
#include "FigureFactory.h"
#include "StreamFigureFactory.h"
#include "Triangle.h"
#include "Circle.h"
#include "Rectangle.h"

#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>
#include <string>
#include <sstream>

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

    TEST_CLASS(StreamFigureFactoryTests)
    {
    public:

        TEST_METHOD(CreatesTriangleFromStream)
        {
            std::istringstream input("triangle 3 4 5");
            StreamFigureFactory factory(input);

            std::unique_ptr<Figure> figure = factory.create();

            Assert::IsNotNull(figure.get());
            Assert::AreEqual(12.0, figure->perimeter(), 1e-10);
            Assert::AreEqual(std::string("triangle 3 4 5"), figure->to_string());
        }

        TEST_METHOD(CreatesCircleFromStream)
        {
            std::istringstream input("circle 5");
            StreamFigureFactory factory(input);

            std::unique_ptr<Figure> figure = factory.create();

            Assert::IsNotNull(figure.get());
            Assert::AreEqual(2.0 * M_PI * 5.0, figure->perimeter(), 1e-10);
            Assert::AreEqual(std::string("circle 5"), figure->to_string());
        }

        TEST_METHOD(CreatesRectangleFromStream)
        {
            std::istringstream input("rectangle 4 8");
            StreamFigureFactory factory(input);

            std::unique_ptr<Figure> figure = factory.create();

            Assert::IsNotNull(figure.get());
            Assert::AreEqual(24.0, figure->perimeter(), 1e-10);
            Assert::AreEqual(std::string("rectangle 4 8"), figure->to_string());
        }

        TEST_METHOD(CreatesFiguresSequentiallyFromStream)
        {
            std::istringstream input(
                "triangle 3 4 5\n"
                "circle 5\n"
                "rectangle 4 8\n"
            );

            StreamFigureFactory factory(input);

            std::unique_ptr<Figure> triangle = factory.create();
            std::unique_ptr<Figure> circle = factory.create();
            std::unique_ptr<Figure> rectangle = factory.create();

            Assert::AreEqual(12.0, triangle->perimeter(), 1e-10);
            Assert::AreEqual(2.0 * M_PI * 5.0, circle->perimeter(), 1e-10);
            Assert::AreEqual(24.0, rectangle->perimeter(), 1e-10);
        }

        TEST_METHOD(CreatesFiguresThroughBaseClassInterface)
        {
            std::istringstream input("circle 5");
            StreamFigureFactory streamFactory(input);
            FigureFactory& factory = streamFactory;

            std::unique_ptr<Figure> figure = factory.create();

            Assert::IsNotNull(figure.get());
            Assert::AreEqual(2.0 * M_PI * 5.0, figure->perimeter(), 1e-10);
        }

        TEST_METHOD(AcceptsDecimalParameters)
        {
            std::istringstream input(
                "circle 2.5\n"
                "rectangle 2.5 3.5"
            );

            StreamFigureFactory factory(input);

            std::unique_ptr<Figure> circle = factory.create();
            std::unique_ptr<Figure> rectangle = factory.create();

            Assert::AreEqual(2.0 * M_PI * 2.5, circle->perimeter(), 1e-10);
            Assert::AreEqual(12.0, rectangle->perimeter(), 1e-10);
        }

        TEST_METHOD(ThrowsWhenStreamIsEmpty)
        {
            std::istringstream input("");
            StreamFigureFactory factory(input);

            Assert::ExpectException<std::out_of_range>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsWhenEndOfStreamIsReached)
        {
            std::istringstream input("circle 5");
            StreamFigureFactory factory(input);

            factory.create();

            Assert::ExpectException<std::out_of_range>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsOnEmptyLine)
        {
            std::istringstream input("\n");
            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsOnWhitespaceOnlyLine)
        {
            std::istringstream input("    \t   \n");
            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsOnUnknownFigureType)
        {
            std::istringstream input("pentagon 5 5 5 5 5");
            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsOnMissingParameters)
        {
            std::istringstream input(
                "circle\n"
                "rectangle 4\n"
                "triangle 3 4"
            );
            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsOnAdditionalParameters)
        {
            std::istringstream input(
                "circle 5 6\n"
                "rectangle 4 8 10\n"
                "triangle 3 4 5 6"
            );

            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsOnNonNumericParameters)
        {
            std::istringstream input(
                "circle abc\n"
                "rectangle 4 abc\n"
                "triangle 3 xyz 5"
            );

            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(ThrowsOnTrailingNonNumericText)
        {
            std::istringstream input(
                "circle 5 abc\n"
                "circle 3.5xyz"
            );

            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(PropagatesInvalidFigureParameters)
        {
            std::istringstream input(
                "circle -3\n"
                "rectangle 0 5\n"
                "triangle 2 3 6"
            );

            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
            Assert::ExpectException<std::invalid_argument>([&factory]() { factory.create(); });
        }

        TEST_METHOD(CanContinueReadingAfterInvalidLine)
        {
            std::istringstream input(
                "circle abc\n"
                "rectangle 3 4"
            );

            StreamFigureFactory factory(input);

            Assert::ExpectException<std::invalid_argument>([&]() { factory.create(); });
            std::unique_ptr<Figure> figure = factory.create();
            Assert::AreEqual(14.0, figure->perimeter(), 1e-10);
        }
    };
}
