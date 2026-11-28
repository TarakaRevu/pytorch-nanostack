#include <gtest/gtest.h>
#include <vector>

#include "nanostack/ops.hpp"

TEST(OpsTest, SumBufferBasic) {
    std::vector<float> buf = {1.0f, 2.5f, 3.5f, -1.0f};
    EXPECT_DOUBLE_EQ(nanostack::sum_buffer(buf), 6.0);
}

TEST(OpsTest, SumBufferEmpty) {
    std::vector<float> empty;
    EXPECT_DOUBLE_EQ(nanostack::sum_buffer(empty), 0.0);
}