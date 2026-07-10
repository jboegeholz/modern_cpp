#include <gtest/gtest.h>
#include <memory>

struct Vec3D
{
    int x_{0};
    int y_{0};
    int z_{0};
};

TEST(MyUniquePointer, MakeSharedPointer)
{
    const auto my_pointer = std::make_shared<Vec3D>();
    my_pointer->x_ = 42;
    EXPECT_EQ(my_pointer->x_, 42);
}

TEST(MyUniquePointer, SharedPointerCount)
{
    const auto my_pointer = std::make_shared<Vec3D>();
    const auto my_pointer_2 = my_pointer;
    EXPECT_EQ(my_pointer_2.use_count(), 2);
}
TEST(MyUniquePointer, WeakPointerLock)
{
    const auto my_pointer = std::make_shared<Vec3D>();
    const std::weak_ptr<Vec3D> gw = my_pointer;
    my_pointer->x_ = 42;
    if (const auto obj = gw.lock())
    {
        EXPECT_EQ(obj->x_, 42);
    }
}

TEST(MyUniquePointer, WeakPointerExpired)
{

    const auto my_pointer = std::make_shared<Vec3D>();
    const std::weak_ptr<Vec3D> gw = my_pointer;
    if (const auto expired = gw.expired())
    {
        EXPECT_EQ(expired, false);
    }

    if (const auto expired = gw.expired())
    {
        EXPECT_EQ(expired, true);
    }
}
