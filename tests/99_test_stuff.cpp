#include <gtest/gtest.h>
#include <iostream>
#include <vector>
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

TEST(TEST_STUFF, UniformInitialization)
{
    std::vector<int> v1(5,10);
    std::vector<int> v2{5,10};
    std::cout << v1.size() << "  " << v2.size();

}
TEST(TEST_STUFF, Pointer)
{
    int * pAge = new int(42);


    std::cout << "Pointer pAge has heap adress: " << pAge << " and value of: " << *pAge << "\n";
    std::cout << "Pointer pAge has stack adress: " << &pAge << " and value of: " << *pAge;

}

struct MyClass
{
    MyClass()
    {
        age = 42;
    }
    int age;
};

TEST(TEST_STUFF, PointerToClass)
{
    const auto pAge = new MyClass();


    std::cout << "Pointer pAge has heap adress: " << pAge << " and value of: " << pAge->age << "\n";
    std::cout << "Pointer pAge has stack adress: " << &pAge << " and value of: " << pAge->age;
    delete pAge;
}

TEST(TEST_STUFF, UniquePointerToClass)
{
    const auto pAge = std::make_unique<MyClass>();


    std::cout << "Pointer pAge has heap adress: " << pAge << " and value of: " << pAge->age << "\n";
    std::cout << "Pointer pAge has stack adress: " << &pAge << " and value of: " << pAge->age;

}