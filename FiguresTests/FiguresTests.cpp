#include "pch.h"
#include "CppUnitTest.h"

#include "Figure.h"
#include "Triangle.h"
#include "Circle.h"
#include "Rectangle.h"

#include <cmath>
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
    };
}
