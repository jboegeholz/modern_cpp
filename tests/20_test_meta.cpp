#include <gtest/gtest.h>
#include <meta>


enum class Color { Red, Green, Blue };
TEST(MetaTest, Identifier)
{
    constexpr auto color_ref = ^^Color;  // reflection of Color
    std::cout << std::meta::identifier_of(color_ref) << "\n";  // prints "Color"

    constexpr auto enumerators = std::meta::enumerators_of(color_ref);
    std::cout << std::meta::identifier_of(enumerators[0]) << "\n";  // prints "Red"
}