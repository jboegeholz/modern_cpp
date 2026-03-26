#include <gtest/gtest.h>

class HeavyData
{
public:
    HeavyData() = default;

    HeavyData(const HeavyData&)
    {
        std::cout << "copy\n";
    }

    HeavyData(HeavyData&&) noexcept
    {
        std::cout << "move\n";
    }
};


TEST(TEST_STUFF, StdPrintExtrapolation)
{
    std::vector<HeavyData> v;
    for (int i = 0; i < 5; ++i)
    {
        v.push_back(HeavyData());
    }
}
