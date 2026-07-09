#include <gtest/gtest.h>
#include <memory>

struct Vec3D
{
    int x{0};
    int y{0};
    int z{0};
};

TEST(MyUniquePointer, MakeSharedPointer)
{
    const auto my_pointer = std::make_shared<Vec3D>();
    my_pointer->x = 42;
    EXPECT_EQ(my_pointer->x, 42);
}
TEST(MyUniquePointer, MakeWeakPointer)
{
    const auto my_pointer = std::make_shared<Vec3D>();
    std::weak_ptr<Vec3D> gw;
    gw = my_pointer;
    EXPECT_EQ(gw->x, 42);
}