#include <gtest/gtest.h>

#include "authSession.h"

int main(int argc, char** argv)
{
    AuthSession::configureAuth();
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
