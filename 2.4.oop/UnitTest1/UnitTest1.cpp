#include "pch.h"
#include "CppUnitTest.h"
#include "../2.4.oop/Matrix.h"
#include <cmath>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestMatrix
{
    TEST_CLASS(UnitTestMatrix)
    {
    public:

        TEST_METHOD(NormTest)
        {
            Matrix m(2, 2);

            m[0][0] = 1;
            m[0][1] = 2;
            m[1][0] = 3;
            m[1][1] = 4;

            double expected = sqrt(30.0); // sqrt(1^2 + 2^2 + 3^2 + 4^2)
            double actual = m.Norm();

            Assert::IsTrue(abs(actual - expected) < 0.0001);
        }
    };
}