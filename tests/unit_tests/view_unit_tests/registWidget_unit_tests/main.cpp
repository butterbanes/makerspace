#include <Wt/Test/WTestEnvironment.h>
#include <gtest/gtest.h>

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);

    // Create a dummy WTestEnvironment so Wt widgets can work
    Wt::Test::WTestEnvironment env;

    return RUN_ALL_TESTS();
}

