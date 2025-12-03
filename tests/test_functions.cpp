#include <gtest/gtest.h>
#include "FunctionFactory.h"
#include "SumFunction.h"
#include "SubtractFunction.h"
#include "MultiplyFunction.h"
#include "DivideFunction.h"
#include "RootFinder.h"

TEST(BasicFunctionsTest, IdentFunction) {
    auto f = FunctionFactory::Create("ident");
    EXPECT_DOUBLE_EQ(4.0, (*f)(4.0));
    EXPECT_DOUBLE_EQ(1.0, f->GetDerivative(4.0));
    EXPECT_EQ("x", f->ToString());
}

TEST(BasicFunctionsTest, ConstFunction) {
    auto f = FunctionFactory::Create("const", {3.14});
    EXPECT_DOUBLE_EQ(3.14, (*f)(10.0));
    EXPECT_DOUBLE_EQ(0.0, f->GetDerivative(5.0));
}

TEST(BasicFunctionsTest, PowerFunction) {
    auto f = FunctionFactory::Create("power", {3});
    EXPECT_DOUBLE_EQ(8.0, (*f)(2.0));  
    EXPECT_DOUBLE_EQ(12.0, f->GetDerivative(2.0));  // 3*2^2 = 12
    EXPECT_EQ("x^3", f->ToString());
}

TEST(BasicFunctionsTest, ExpFunction) {
    auto f = FunctionFactory::Create("exp");
    EXPECT_DOUBLE_EQ(std::exp(1.0), (*f)(1.0));
    EXPECT_DOUBLE_EQ(std::exp(2.0), f->GetDerivative(2.0));
}

TEST(BasicFunctionsTest, PolynomialFunction) {
    auto f = FunctionFactory::Create("polynomial", {1, 2, 3}); // 1 + 2x + 3x^2
    EXPECT_DOUBLE_EQ(1 + 4 + 12, (*f)(2.0));  // 1 + 2*2 + 3*4 = 17
    EXPECT_DOUBLE_EQ(2 + 12, f->GetDerivative(2.0));  // 2 + 6*2 = 14
}

TEST(FactoryTest, UnsupportedTypeThrows) {
    EXPECT_THROW(FunctionFactory::Create("unknown", {1.0}), std::logic_error);
}

TEST(ArithmeticOperationsTest, SumFunction) {
    auto f = FunctionFactory::Create("ident"); // x
    auto g = FunctionFactory::Create("const", {5.0}); // 5
    auto h = f + g; // x + 5
    
    EXPECT_DOUBLE_EQ((*h)(3.0), 8.0);
    EXPECT_DOUBLE_EQ(h->GetDerivative(3.0), 1.0);
}

TEST(ArithmeticOperationsTest, SubtractFunction) {
    auto f = FunctionFactory::Create("power", {2}); // x^2
    auto g = FunctionFactory::Create("ident"); // x
    auto h = f - g; // x^2 - x
    
    EXPECT_DOUBLE_EQ((*h)(3.0), 6.0); // 9 - 3
    EXPECT_DOUBLE_EQ(h->GetDerivative(3.0), 5.0); // 2*3 - 1
}

TEST(ArithmeticOperationsTest, MultiplyFunction) {
    auto f = FunctionFactory::Create("ident"); // x
    auto g = FunctionFactory::Create("const", {3.0}); // 3
    auto h = f * g; // 3x
    
    EXPECT_DOUBLE_EQ((*h)(4.0), 12.0);
    EXPECT_DOUBLE_EQ(h->GetDerivative(4.0), 3.0);
}

TEST(ArithmeticOperationsTest, DivideFunction) {
    auto f = FunctionFactory::Create("power", {2}); // x^2
    auto g = FunctionFactory::Create("ident"); // x
    auto h = f / g; // x^2 / x = x
    
    EXPECT_DOUBLE_EQ((*h)(4.0), 4.0);
    EXPECT_DOUBLE_EQ(h->GetDerivative(4.0), 1.0);
}

TEST(ArithmeticOperationsTest, LogicErrorThrow) {
    auto f = FunctionFactory::Create("ident");
    
    EXPECT_THROW(f + "abc", std::logic_error);
    EXPECT_THROW(f - 123, std::logic_error);
    EXPECT_THROW(f * 3.14, std::logic_error);
    EXPECT_THROW(f / std::vector<int>{}, std::logic_error);
    EXPECT_THROW("abc" + f, std::logic_error);
}

TEST(ComplexExpressionsTest, Mix_1) {
    auto x = FunctionFactory::Create("ident");
    auto c = FunctionFactory::Create("const", {2.0});
    auto expr = (x + c) * (x - c); // (x+2)(x-2) = x^2 - 4
    
    EXPECT_DOUBLE_EQ((*expr)(3.0), 5.0); // 9 - 4
    EXPECT_DOUBLE_EQ(expr->GetDerivative(3.0), 6.0); // 2*3
}

TEST(DerivativeTest, Mix_2) {
    auto f = FunctionFactory::Create("power", {2}); // x^2
    auto g = FunctionFactory::Create("ident"); // x
    auto h = f * g; // x^3
    
    EXPECT_DOUBLE_EQ(h->GetDerivative(2.0), 12.0); // 3*4
}

TEST(RootFindingTest, PolynomialEquation_1) {
    // f(x) = 2x - 6, root at x = 3
    auto f = FunctionFactory::Create("polynomial", {-6, 2});
    double root = RootFinder::FindRoot(f, 0.0, 100, 0.1);
    EXPECT_NEAR(root, 3.0, 0.001);
}

TEST(RootFindingTest, PolynomialEquation_2) {
    // f(x) = x^2 - 4, roots at x = ±2
    auto x_sq = FunctionFactory::Create("power", {2});
    auto four = FunctionFactory::Create("const", {4.0});
    auto f = x_sq - four;
    
    double root = RootFinder::FindRoot(f, 1.5, 100, 0.1);
    EXPECT_NEAR(root, 2.0, 0.001);
    
}
TEST(RootFindingTest, PolynomialEquation_3) {
    auto x_sq = FunctionFactory::Create("polynomial", {-3, 2, 1});
    auto f = x_sq ;
    
    double root = RootFinder::FindRoot(f, -10.0, 1000, 0.1);
    EXPECT_NEAR(root, -3, 0.001);
}

TEST(RootFindingTest, PolynomialEquation_4) {
    auto x_sq = FunctionFactory::Create("polynomial", {-3, 2, 1});
    auto f = x_sq ;

    double root = RootFinder::FindRoot(f, 10.0, 1000, 0.1);
    EXPECT_NEAR(root, 1, 0.001);
}

TEST(ToStringTest, BasicFunctionsFormat) {
    auto ident = FunctionFactory::Create("ident", {});
    EXPECT_EQ(ident->ToString(), "x");
    
    auto power = FunctionFactory::Create("power", {2});
    EXPECT_EQ(power->ToString(), "x^2");
    
    auto exp_func = FunctionFactory::Create("exp", {0.0});
    EXPECT_EQ(exp_func->ToString(), "exp(x)");

    auto const_func = FunctionFactory::Create("const", {0.0});
    EXPECT_EQ(const_func->ToString(), "0.000000");
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}