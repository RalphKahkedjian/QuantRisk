#include <gtest/gtest.h>
#include <quantrisk/Version.hpp>

TEST(Version, IsNotEmpty) {
    EXPECT_FALSE(quantrisk::version().empty());
}
