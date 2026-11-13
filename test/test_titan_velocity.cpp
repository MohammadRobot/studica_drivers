#include "titan_velocity.hpp"

#include <gtest/gtest.h>
#include <limits>

namespace protocol = studica_driver::titan_protocol;

TEST(TitanVelocity, PreservesSignedHundredthsOfRpm)
{
    int32_t encoded = 0;
    ASSERT_TRUE(protocol::encode_velocity_rpm(12.345f, encoded));
    EXPECT_EQ(encoded, 1235);
    ASSERT_TRUE(protocol::encode_velocity_rpm(-12.345f, encoded));
    EXPECT_EQ(encoded, -1235);
    ASSERT_TRUE(protocol::encode_velocity_rpm(0.0f, encoded));
    EXPECT_EQ(encoded, 0);
}

TEST(TitanVelocity, AvoidsOverflowAtFloatScalingBoundary)
{
    int32_t encoded = 0;
    ASSERT_TRUE(protocol::encode_velocity_rpm(21474836.0f, encoded));
    EXPECT_EQ(encoded, 2147483600);
    ASSERT_TRUE(protocol::encode_velocity_rpm(-21474836.0f, encoded));
    EXPECT_EQ(encoded, -2147483600);
    EXPECT_FALSE(protocol::encode_velocity_rpm(21474838.0f, encoded));
    EXPECT_FALSE(protocol::encode_velocity_rpm(-21474838.0f, encoded));
    EXPECT_FALSE(protocol::encode_velocity_rpm(std::numeric_limits<float>::infinity(), encoded));
    EXPECT_FALSE(protocol::encode_velocity_rpm(std::numeric_limits<float>::quiet_NaN(), encoded));
}
