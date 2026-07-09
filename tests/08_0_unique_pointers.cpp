#include <gtest/gtest.h>
#include <memory>

struct Vec3D
{
    Vec3D() = default;
    Vec3D(const int x, const int y, const int z)
    {
        x_ = x;
        y_ = y;
        z_ = z;
    }
    int x_{0};
    int y_{0};
    int z_{0};
};

TEST(MyUniquePointer, OldSchoolPointer)
{
    Vec3D* my_pointer = new Vec3D;
    my_pointer->x_ = 42;
    EXPECT_EQ(my_pointer->x_, 42);
    delete my_pointer;
    my_pointer = nullptr;
    EXPECT_EQ(my_pointer, nullptr);
}
void double_delete()
{
    auto* my_pointer = new Vec3D;
    delete my_pointer;
    delete my_pointer;
}
TEST(MyUniquePointer, OldSchoolPointerDoubleDelete)
{
    EXPECT_DEATH(double_delete(), ".*");
}

TEST(MyUniquePointer, UniquePointer)
{
    std::unique_ptr<Vec3D> my_pointer(new Vec3D);
    my_pointer->x_ = 42;
    EXPECT_EQ(my_pointer->x_, 42);
}
TEST(MyUniquePointer, UniquePointerFromPointer)
{
    auto old_school_pointer = new Vec3D;
    std::unique_ptr<Vec3D> my_pointer(old_school_pointer);
    my_pointer->x_ = 42;
    EXPECT_EQ(my_pointer->x_, 42);
}
TEST(MyUniquePointer, MakeUniquePointer)
{
    auto my_pointer = std::make_unique<Vec3D>();
    my_pointer->x_ = 42;
    EXPECT_EQ(my_pointer->x_, 42);
}
TEST(MyUniquePointer, MakeUniquePointerWithCTor)
{
    auto my_pointer = std::make_unique<Vec3D>(42, 8, 15);
    EXPECT_EQ(my_pointer->x_, 42);
}

void double_unique_ptr()
{
    auto* p = new int(10);
    const std::unique_ptr<int> ptr1{p};
    const std::unique_ptr<int> ptr2{p};
}

TEST(MyUniquePointer, DoubleUniquePointer)
{
    EXPECT_DEATH(double_unique_ptr(), ".*");
}
TEST(MyUniquePointer, Release)
{
    auto p = std::make_unique<int>(10);
    const int* raw = p.release();
    EXPECT_EQ(*raw, 10);
    EXPECT_EQ(p, nullptr);
}