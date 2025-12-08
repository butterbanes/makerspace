#include <gtest/gtest.h>
#include <iostream>

#include "../../../../src/model/include/certification.h"

int main(int argc, char** argv)
{
    std::cout << "Starting Certification Unit Tests..." << std::endl;
    testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    std::cout << "Test run complete with result: " << result << std::endl;
    return result;
}
