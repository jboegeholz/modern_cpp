#include <expected>
#include <iostream>
#include <string>
#include <optional>
#include <cerrno>
#include <cstdlib>
#include <math.h>
#include <gtest/gtest.h>

TEST(OPTIONALTEST, ATOF)
{
    const std::string s = "42.75";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 42.75);
}

TEST(OPTIONALTEST, ATOF_LEADING_WS)
{
    const std::string s = " 42.75";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 42.75);
}

TEST(OPTIONALTEST, ATOF_NO_NUMBER)
{
    const std::string s = "abc";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 0.0);
}

TEST(OPTIONALTEST, ATOF_TRUNCATE)
{
    const std::string s = "3,14";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 3.0);
}

TEST(OPTIONALTEST, STRTOD)
{
    const std::string s = "3.14";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3.14);
    EXPECT_STREQ(endptr, "");
}

TEST(OPTIONALTEST, STRTOF)
{
    const std::string s = "3.14";
    char * endptr = nullptr;
    const float val = std::strtof(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3.14f);
    EXPECT_STREQ(endptr, "");
}

TEST(OPTIONALTEST, STRTOD_LEADING_WS)
{
    const std::string s = " 3.14";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3.14);
    EXPECT_STREQ(endptr, "");
}

TEST(OPTIONALTEST, STRTOD_TRUNCATE)
{
    const std::string s = "3,14";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3);
    EXPECT_STREQ(endptr, ",14");

}

TEST(OPTIONALTEST, STRTOD_INVALID)
{
    const std::string s = "abc";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_STREQ(endptr, "abc");
}
TEST(OPTIONALTEST, STRTOD_HUGE_VAL)
{
    const std::string s = "1e500";
    errno = 0;
    char * endptr = nullptr;
    std::strtod(s.c_str(), &endptr);
    EXPECT_EQ(errno, ERANGE);
}

TEST(OPTIONALTEST, FROMCHARS)
{
    const std::string s = "3,14";
    double result{};
    auto [ptr, ec]  = std::from_chars(s.data(), s.data() + s.size(), result);
    EXPECT_TRUE(ec == std::errc());
    EXPECT_FLOAT_EQ(result, 3.0);
}

TEST(OPTIONALTEST, FROMCHARS_INVALID)
{
    const std::string s = "abs";
    double result{};
    auto [ptr, ec]  = std::from_chars(s.data(), s.data() + s.size(), result);
    EXPECT_TRUE(ec == std::errc::invalid_argument);
    EXPECT_FLOAT_EQ(result, 0.0);

}

static std::optional<double> to_double(std::string_view s) {
    double value{};
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || ptr != s.data() + s.size())
        return std::nullopt;            // Parse error, Out-of-Range or excess chars
    return value;
}

TEST(OPTIONALTEST, FROMCHARS_WITH_OPTIONAL)
{
    const std::string s = "3.14";
    const auto result  = to_double(s);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(result.value(), 3.14);
}

TEST(OPTIONALTEST, FROMCHARS_WITH_OPTIONAL_INVALID)
{
    const std::string s = "abc";
    const auto result  = to_double(s);
    EXPECT_FALSE(result);
}
std::expected<int, std::string> divide(const int dividend, const int divisor)
{
    if (divisor == 0) {
        return std::unexpected("Division by zero is not allowed.");
    }
    return dividend / divisor;
}
TEST(OPTIONALTEST, ExpectedTest)
{
    const auto result = divide(10, 2);
    EXPECT_EQ(5, result.value());
    const auto result2 = divide(10, 0);
    EXPECT_EQ(result2, std::unexpected("Division by zero is not allowed."));
}