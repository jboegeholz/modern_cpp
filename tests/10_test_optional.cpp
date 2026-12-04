#include <expected>
#include <iostream>
#include <string>
#include <optional>
#include <cerrno>
#include <cstdlib>
#include <gtest/gtest.h>

TEST(AtofTest, Atof)
{
    const std::string s = "42.75";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 42.75);
}

TEST(AtofTest, AtofNoNumber)
{
    const std::string s = "abc";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 0.0);
}

TEST(AtofTest, AtofTruncated)
{
    const std::string s = "3,14";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 3.0);
}

TEST(AtofTest, atofLeadingWhitespace)
{
    const std::string s = " 42.75";
    const double val = std::atof(s.c_str());
    EXPECT_FLOAT_EQ(val, 42.75);
}




TEST(Strtod, Strtod)
{
    const std::string s = "3.14";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3.14);
    EXPECT_STREQ(endptr, "");
}

TEST(Strtod, Strtof)
{
    const std::string s = "3.14";
    char * endptr = nullptr;
    const float val = std::strtof(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3.14f);
    EXPECT_STREQ(endptr, "");
}

TEST(Strtod, StrtodLeadinWhitespace)
{
    const std::string s = " 3.14";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3.14);
    EXPECT_STREQ(endptr, "");
}

TEST(Strtod, StrtodTruncate)
{
    const std::string s = "3,14";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_FLOAT_EQ(val, 3);
    EXPECT_STREQ(endptr, ",14");

}

TEST(Strtod, StrtodNoNumber)
{
    const std::string s = "abc";
    char * endptr = nullptr;
    const double val = std::strtod(s.c_str(), &endptr);
    EXPECT_STREQ(endptr, s.c_str());
}

TEST(Strtod, StrtodHugeVal)
{
    const std::string s = "1e500";
    errno = 0;
    char * endptr = nullptr;
    std::strtod(s.c_str(), &endptr);
    EXPECT_EQ(errno, ERANGE);
    EXPECT_STREQ(endptr, "");
}

TEST(FromChars, FromChars)
{
    const std::string s = "3.14";
    double result{};
    auto [ptr, ec]  = std::from_chars(s.data(), s.data() + s.size(), result);
    EXPECT_TRUE(ec == std::errc());
    EXPECT_FLOAT_EQ(result, 3.14);
    EXPECT_STREQ(ptr, "");
}

TEST(FromChars, FromCharsNoNumber)
{
    const std::string s = "abc";
    double result{};
    auto [ptr, ec]  = std::from_chars(s.data(), s.data() + s.size(), result);
    EXPECT_TRUE(ec == std::errc::invalid_argument);
    EXPECT_FLOAT_EQ(result, 0.0);
    EXPECT_STREQ(ptr, "abc");

}
TEST(OptionalTest, OptionalTestValid)
{
    const std::optional<double> result = 42.0;
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(result.value(), 42.0);
}

TEST(OptionalTest, OptionalTestInvalid)
{
    const std::optional<double> result = std::nullopt;
    EXPECT_FALSE(result);
}
static std::optional<double> to_double(std::string_view s) {
    double value{};
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || ptr != s.data() + s.size())
        return std::nullopt;            // Parse error, Out-of-Range or excess chars
    return value;
}

TEST(OptionalTest, FromcharsWithOptional)
{
    const std::string s = "3.14";
    const auto result  = to_double(s);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(result.value(), 3.14);
}

TEST(OptionalTest, FromcharsWithOptionalInvalid)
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
TEST(ExpectedTest, ExpectedTest)
{
    const auto result = divide(10, 2);
    EXPECT_EQ(5, result.value());
    const auto result2 = divide(10, 0);
    EXPECT_EQ(result2, std::unexpected("Division by zero is not allowed."));
}

