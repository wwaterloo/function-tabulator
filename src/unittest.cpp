#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TESTING
#include "C:/Users/Nestors/source/repos/Laboratory work 2 x Wireframe/Laboratory work 2 x Wireframe.cpp"

    using namespace Microsoft::VisualStudio::CppUnitTestFramework;

    namespace unittest
    {
        TEST_CLASS(Calculate_Tests)
        {
        public:
            // TC-01
            TEST_METHOD(calculate_xMinus2_n2_returnsMinus21)
            {
                Assert::AreEqual(-21.0, calculate(-2.0, 2), 1e-6);
            }

            // TC-02
            TEST_METHOD(calculate_xMinus1_n3_returnsMinus18)
            {
                Assert::AreEqual(-18.0, calculate(-1.0, 3), 1e-6);
            }

            // TC-03
            TEST_METHOD(calculate_xMinus0_5_n2_returnsMinus10_5)
            {
                Assert::AreEqual(-10.5, calculate(-0.5, 2), 1e-6);
            }

            // TC-04
            TEST_METHOD(calculate_xMinus1_n2_returnsMinus15)
            {
                Assert::AreEqual(-15.0, calculate(-1.0, 2), 1e-6);
            }

            // TC-05
            TEST_METHOD(calculate_x0_n2_throwsDivisionByZero)
            {
                try {
                    calculate(0.0, 2);
                    Assert::Fail(L"Expected exception for x = 0");
                }
                catch (const char*) {
                    Assert::IsTrue(true);
                }
            }

            // TC-06
            TEST_METHOD(calculate_x1_n2_returns1)
            {
                Assert::AreEqual(1.0, calculate(1.0, 2), 1e-6);
            }

            // TC-07
            TEST_METHOD(calculate_x2_n2_returnsMinus8_5)
            {
                Assert::AreEqual(-8.5, calculate(2.0, 2), 1e-6);
            }

            // TC-08
            TEST_METHOD(calculate_x0_5_n2_returns21_5)
            {
                Assert::AreEqual(21.5, calculate(0.5, 2), 1e-6);
            }

            // TC-09
            TEST_METHOD(calculate_x1_n2_intentionalFail)
            {
                Assert::AreEqual(1.0, calculate(1.0, 2), 1e-6);
            }
        };

        TEST_CLASS(CheckValidParams_Tests)
        {
        public:
            // TC-10
            TEST_METHOD(checkValidParams_validData_noException)
            {
                try {
                    checkValidParams(-10, 10, 1, 2);
                    Assert::IsTrue(true);
                }
                catch (...) {
                    Assert::Fail(L"Unexpected exception");
                }
            }

            // TC-11
            TEST_METHOD(checkValidParams_exactBounds_noException)
            {
                try {
                    checkValidParams(-1000.0, 1000.0, 10.0, 2);
                    Assert::IsTrue(true);
                }
                catch (...) {
                    Assert::Fail(L"Unexpected exception at exact bounds");
                }
            }

            // TC-12
            TEST_METHOD(checkValidParams_aTooSmall_throwsException)
            {
                try {
                    checkValidParams(-1001, 10, 1, 2);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-13
            TEST_METHOD(checkValidParams_bTooLarge_throwsException)
            {
                try {
                    checkValidParams(0, 1001, 1, 2);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-14
            TEST_METHOD(checkValidParams_aGreaterThanB_throwsException)
            {
                try {
                    checkValidParams(5, 2, 1, 2);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-15
            TEST_METHOD(checkValidParams_hZero_throwsException)
            {
                try {
                    checkValidParams(0, 5, 0, 2);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-16
            TEST_METHOD(checkValidParams_hNegative_throwsException)
            {
                try {
                    checkValidParams(0, 5, -1, 2);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-17
            TEST_METHOD(checkValidParams_tooManySteps_throwsException)
            {
                try {
                    checkValidParams(0, 100, 0.05, 2);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-18
            TEST_METHOD(checkValidParams_nLessThan2_throwsException)
            {
                try {
                    checkValidParams(0, 5, 1, 1);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-19
            TEST_METHOD(checkValidParams_nNotInteger_throwsException)
            {
                try {
                    checkValidParams(0, 5, 1, 2.5);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-20
            TEST_METHOD(checkValidParams_nTooLarge_throwsException)
            {
                try {
                    checkValidParams(0, 5, 1, 1001);
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-21
            TEST_METHOD(checkValidInput_false_throwsIncorrectInput)
            {
                try {
                    checkValidInput(false);
                    Assert::Fail(L"Expected exception");
                }
                catch (const char* ex) {
                    Assert::AreEqual("Incorrect input", ex);
                }
            }
        };

        TEST_CLASS(MenuAndInput_Tests)
        {
        public:
            // TC-22
            TEST_METHOD(menuChoice_valid2_returns2)
            {
                Assert::AreEqual(2, validate_menu_choice("2"));
            }

            // TC-23
            TEST_METHOD(menuChoice_valid3_returns3)
            {
                Assert::AreEqual(3, validate_menu_choice("3"));
            }

            // TC-24
            TEST_METHOD(menuChoice_outOfRange5_throwsException)
            {
                try {
                    validate_menu_choice("5");
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }

            // TC-25
            TEST_METHOD(menuChoice_letters_throwsException)
            {
                try {
                    validate_menu_choice("abc");
                    Assert::Fail();
                }
                catch (const char*) { Assert::IsTrue(true); }
            }
        };
    }