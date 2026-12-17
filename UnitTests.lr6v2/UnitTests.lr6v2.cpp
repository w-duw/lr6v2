#include "pch.h"
#include "CppUnitTest.h"
#include "..\lr6v2\lr6v2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    // Тести функції calculate (обчислення y для одного x)
    TEST_CLASS(calculate_Tests)
    {
    public:
        TEST_METHOD(calculate_xMinus1_n2_minus1Returned)
        {
            // i=1: (-1-1+1) + (-1-1+2) = -1 + 0 = -1
            double expected = -1.0;
            double actual = calculate(-1.0, 2);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_xMinus2_n3_minus9Returned)
        {
            // i=1: -2 -1 0 = -3;  i=2: -3 -2 -1 = -6;  y = -9
            double expected = -9.0;
            double actual = calculate(-2.0, 3);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_x2_n3_3Returned)
        {
            // 2/1 + 2/2 = 3
            double expected = 3.0;
            double actual = calculate(2.0, 3);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_x6_n4_11Returned)
        {
            // 6/1 + 6/2 + 6/3 = 6 + 3 + 2 = 11
            double expected = 11.0;
            double actual = calculate(6.0, 4);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_x0_n5_0Returned)
        {
            // x = 0 належить другій гілці (x >= 0): 0/1 + 0/2 + 0/3 + 0/4 = 0
            double expected = 0.0;
            double actual = calculate(0.0, 5);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_x3_n1_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                calculate(3.0, 1);
            });
        }
    };

    // Тести функції checkValidParams (обмеження n >= 2)
    TEST_CLASS(checkValidParams_Tests)
    {
    public:
        TEST_METHOD(checkValidParams_n2_noException)
        {
            checkValidParams(2);   // якщо виняток виникне, тест не пройде
        }

        TEST_METHOD(checkValidParams_n1_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                checkValidParams(1);
            });
        }

        TEST_METHOD(checkValidParams_nMinus5_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                checkValidParams(-5);
            });
        }
    };

    // Тести функції checkValidRange (start <= end, step > 0)
    TEST_CLASS(checkValidRange_Tests)
    {
    public:
        TEST_METHOD(checkValidRange_0_10_step1_noException)
        {
            checkValidRange(0.0, 10.0, 1.0);
        }

        TEST_METHOD(checkValidRange_step0_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                checkValidRange(0.0, 10.0, 0.0);
            });
        }

        TEST_METHOD(checkValidRange_startGreaterThanEnd_exceptionThrown)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                checkValidRange(5.0, 1.0, 1.0);
            });
        }
    };

    // Тести функції calculateRange (обчислення на діапазоні з кроком)
    TEST_CLASS(calculateRange_Tests)
    {
    public:
        TEST_METHOD(calculateRange_minus1_1_step1_n3_3PointsReturned)
        {
            auto results = calculateRange(-1.0, 1.0, 1.0, 3);

            Assert::AreEqual(3, static_cast<int>(results.size()));
            Assert::AreEqual(-3.0, results[0].second, 1e-9);  // x = -1
            Assert::AreEqual(0.0, results[1].second, 1e-9);   // x = 0
            Assert::AreEqual(1.5, results[2].second, 1e-9);   // x = 1: 1/1 + 1/2
        }

        TEST_METHOD(calculateRange_0_1_step0_1_11PointsReturned)
        {
            auto results = calculateRange(0.0, 1.0, 0.1, 2);
            Assert::AreEqual(11, static_cast<int>(results.size()));
        }
    };
}
