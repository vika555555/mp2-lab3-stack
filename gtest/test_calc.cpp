#include "pch.h"

#include "D:\Git\tmp\mp2-lab3-stack\calculator\calc.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <sstream>


TEST(Calculator, default_constructor_creates_empty_calculator) {
	Calculator c;
	EXPECT_EQ(c.get_infix(), "");
	EXPECT_EQ(c.get_postfix(), "");
	EXPECT_EQ(c.post_to_inf(), "");
	EXPECT_THROW(c.CalcPost(), runtime_error);
}

TEST(Calculator, can_use_stream_input_and_output_operators) {
	Calculator c;
	stringstream in("2 + 3 * 4");
	in >> c;

	EXPECT_EQ(c.get_infix(), "2 + 3 * 4");
	EXPECT_EQ(c.get_postfix(), "2 3 4 * + ");
	EXPECT_EQ(c.post_to_inf(), "(2 + (3 * 4))");

	stringstream out;
	out << c;
	EXPECT_FALSE(out.str().empty());
}

TEST(Calculator, can_overwrite_previous_expression) {
	Calculator c;
	c.set_expression("2 + 2");
	EXPECT_NEAR(c.CalcPost(), 4.0, 1e-6);

	c.set_expression("10 * 5");
	EXPECT_EQ(c.get_infix(), "10 * 5");
	EXPECT_NEAR(c.CalcPost(), 50.0, 1e-6);
}


TEST(Calculator, throws_when_missing_closing_brackets) {
	Calculator c;
	EXPECT_THROW(c.set_expression("(2 + 3"), runtime_error);
	EXPECT_THROW(c.set_expression("((2 + 3) * 4"), runtime_error);
	EXPECT_THROW(c.set_expression("sin(x + 1"), runtime_error);
}

TEST(Calculator, throws_when_extra_closing_brackets) {
	Calculator c;
	EXPECT_THROW(c.set_expression("2 + 3)"), runtime_error);
	EXPECT_THROW(c.set_expression("(2 + 3))"), runtime_error);
	EXPECT_THROW(c.set_expression("((2 + 3))) * 4"), runtime_error);
}

TEST(Calculator, throws_on_empty_or_reversed_brackets) {
	Calculator c;
	EXPECT_THROW(c.set_expression("()"), runtime_error);
	EXPECT_THROW(c.set_expression("2 + ()"), runtime_error);
	EXPECT_THROW(c.set_expression("sin()"), runtime_error);
	EXPECT_THROW(c.set_expression(")2 + 3("), runtime_error);
}

TEST(Calculator, throws_on_extra_operands) {
	Calculator c;
	EXPECT_THROW(c.set_expression("2 3 + 4"), runtime_error);
	EXPECT_THROW(c.set_expression("2 + 3 4"), runtime_error);
	EXPECT_THROW(c.set_expression("2 x"), runtime_error);
	EXPECT_THROW(c.set_expression("x 5"), runtime_error);
	EXPECT_THROW(c.set_expression("(2 + 3)(4 + 5)"), runtime_error);
	EXPECT_THROW(c.set_expression("5 sin(x)"), runtime_error);
}

TEST(Calculator, throws_on_extra_or_misplaced_operations) {
	Calculator c;
	EXPECT_THROW(c.set_expression("2 + * 3"), runtime_error);
	EXPECT_THROW(c.set_expression("2 * / 3"), runtime_error);
	EXPECT_THROW(c.set_expression("2 + + 3"), runtime_error);
	EXPECT_THROW(c.set_expression("* 2 + 3"), runtime_error);
	EXPECT_THROW(c.set_expression("/ 5"), runtime_error);
	EXPECT_THROW(c.set_expression("2 + 3 *"), runtime_error);
	EXPECT_THROW(c.set_expression("2 + 3 -"), runtime_error);
	EXPECT_THROW(c.set_expression("sin(2 +)"), runtime_error);
}

TEST(Calculator, throws_on_invalid_syntax_and_unknown_tokens) {
	Calculator c;
	EXPECT_THROW(c.set_expression(""), runtime_error);
	EXPECT_THROW(c.set_expression("    "), runtime_error);
	EXPECT_THROW(c.set_expression("sin x"), runtime_error);
	EXPECT_THROW(c.set_expression("cos"), runtime_error);
	EXPECT_THROW(c.set_expression("2 + abc"), runtime_error);
	EXPECT_THROW(c.set_expression("2 @ 3"), runtime_error);
}

TEST(Calculator, handles_equal_priority_addition_and_subtraction) {
	Calculator c;
	c.set_expression("10 - 3 - 2 + 5 - 4");
	EXPECT_NEAR(c.CalcPost(), 6.0, 1e-6);
}

TEST(Calculator, handles_equal_priority_multiplication_and_division) {
	Calculator c;
	c.set_expression("24 / 6 * 2 / 4 * 3");
	EXPECT_NEAR(c.CalcPost(), 6.0, 1e-6);
}

TEST(Calculator, handles_unary_minus_and_right_associative_power) {
	Calculator c;
	c.set_expression("-2^-2");
	EXPECT_NEAR(c.CalcPost(), -0.25, 1e-6);

	c.set_expression("2^3^2");
	EXPECT_NEAR(c.CalcPost(), 512.0, 1e-6);

	c.set_expression("-(-3 + 1) * -4");
	EXPECT_NEAR(c.CalcPost(), -8.0, 1e-6);
}

TEST(Calculator, converts_infix_to_postfix_and_back_to_infix) {
	Calculator c;
	c.set_expression("(2 + 3) * 4 - 5");
	EXPECT_EQ(c.get_postfix(), "2 3 + 4 * 5 - ");
	EXPECT_EQ(c.post_to_inf(), "(((2 + 3) * 4) - 5)");

	c.set_expression("sin(x) + cos(2 * x)");
	EXPECT_EQ(c.get_postfix(), "x sin 2 x * cos + ");
	EXPECT_EQ(c.post_to_inf(), "(sin(x) + cos((2 * x)))");
}

TEST(Calculator, calculates_sine_of_exponent_and_exponent_of_cosine) {
	Calculator c;

	// Синус от экспоненты: sin(exp(x)) и sin(e^x)
	c.set_expression("sin(exp(1))");
	EXPECT_NEAR(c.CalcPost(), sin(exp(1.0)), 1e-6);

	c.set_expression("sin(e^x)");
	EXPECT_NEAR(c.CalcPost(2.0), sin(exp(2.0)), 1e-6);

	// Экспонента в степени косинус 4: e^cos(4) и exp(cos(4))
	c.set_expression("e^cos(4)");
	EXPECT_NEAR(c.CalcPost(), exp(cos(4.0)), 1e-6);

	c.set_expression("exp(cos(4))");
	EXPECT_NEAR(c.CalcPost(), exp(cos(4.0)), 1e-6);
}

TEST(Calculator, calculates_deeply_nested_functions_with_variable_x) {
	Calculator c;
	c.set_expression("sin(cos(tg(x))) + ln(sqrt(x^2 + 1))");
	double x = 0.5;
	double expected = sin(cos(tan(x))) + log(sqrt(x * x + 1.0));
	EXPECT_NEAR(c.CalcPost(x), expected, 1e-6);
}

TEST(Calculator, compares_close_floating_point_results_2_and_1_99999) {
	Calculator c;
	c.set_expression("1 + 0.99999");
	double res = c.CalcPost();

	EXPECT_NEAR(res, 2.0, 1e-4);

	EXPECT_GT(fabs(res - 2.0), 1e-6);

	c.set_expression("sqrt(2)^2");
	EXPECT_NEAR(c.CalcPost(), 2.0, 1e-12);
}

TEST(Calculator, throws_on_math_domain_violations) {
	Calculator c;

	c.set_expression("10 / (x - 3)");
	EXPECT_THROW(c.CalcPost(3.0), runtime_error);

	c.set_expression("sqrt(x - 5)");
	EXPECT_THROW(c.CalcPost(4.9), runtime_error);

	c.set_expression("ln(x)");
	EXPECT_THROW(c.CalcPost(0.0), runtime_error);
	EXPECT_THROW(c.CalcPost(-2.0), runtime_error);

	c.set_expression("tg(pi / 2)");
	EXPECT_THROW(c.CalcPost(), runtime_error);

	c.set_expression("ctg(0)");
	EXPECT_THROW(c.CalcPost(), runtime_error);
}
