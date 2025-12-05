#include <gtest/gtest.h>
#include <iostream>

int main(int argc, char** argv)
{
    std::cout << "Starting AuthSession Unit Tests..." << std::endl;
    testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    std::cout << "Test run complete with result: " << result << std::endl;
    return result;
}
