#include <gtest/gtest.h>

#include <array>
#include <cstdint>

#include "motor_ctrl/motor_ctrl.h"

namespace {

constexpr std::size_t kCapacity = 4U;

class RingBufTest : public ::testing::Test {
protected:
    void SetUp() override { ASSERT_EQ(motor_ctrl_init(&rb_, storage_.data(), storage_.size()), MOTOR_CTRL_OK); }

    std::array<std::uint8_t, kCapacity> storage_{};
    motor_ctrl_t rb_{};
};

TEST_F(RingBufTest, StartsEmpty)
{
    EXPECT_TRUE(motor_ctrl_is_empty(&rb_));
    EXPECT_FALSE(motor_ctrl_is_full(&rb_));
    EXPECT_EQ(motor_ctrl_count(&rb_), 0U);
}

TEST_F(RingBufTest, PreservesFifoOrder)
{
    for (std::uint8_t v : {10, 20, 30}) {
        ASSERT_EQ(motor_ctrl_push(&rb_, v), MOTOR_CTRL_OK);
    }
    std::uint8_t out = 0U;
    for (std::uint8_t expected : {10, 20, 30}) {
        ASSERT_EQ(motor_ctrl_pop(&rb_, &out), MOTOR_CTRL_OK);
        EXPECT_EQ(out, expected);
    }
    EXPECT_TRUE(motor_ctrl_is_empty(&rb_));
}

TEST_F(RingBufTest, RejectsPushWhenFullWithoutOverwriting)
{
    for (std::uint8_t v = 1U; v <= kCapacity; ++v) {
        ASSERT_EQ(motor_ctrl_push(&rb_, v), MOTOR_CTRL_OK);
    }
    EXPECT_TRUE(motor_ctrl_is_full(&rb_));
    EXPECT_EQ(motor_ctrl_push(&rb_, 99U), MOTOR_CTRL_ERR_FULL);

    std::uint8_t out = 0U;
    ASSERT_EQ(motor_ctrl_peek(&rb_, &out), MOTOR_CTRL_OK);
    EXPECT_EQ(out, 1U) << "oldest element must survive a rejected push";
}

TEST_F(RingBufTest, WrapsAroundTheEndOfStorage)
{
    std::uint8_t out = 0U;
    // Advance head/tail past the end several times.
    for (std::uint8_t round = 0U; round < 3U * kCapacity; ++round) {
        ASSERT_EQ(motor_ctrl_push(&rb_, round), MOTOR_CTRL_OK);
        ASSERT_EQ(motor_ctrl_pop(&rb_, &out), MOTOR_CTRL_OK);
        EXPECT_EQ(out, round);
    }
    EXPECT_TRUE(motor_ctrl_is_empty(&rb_));
}

TEST_F(RingBufTest, PopAndPeekOnEmptyReportError)
{
    std::uint8_t out = 0xAAU;
    EXPECT_EQ(motor_ctrl_pop(&rb_, &out), MOTOR_CTRL_ERR_EMPTY);
    EXPECT_EQ(motor_ctrl_peek(&rb_, &out), MOTOR_CTRL_ERR_EMPTY);
    EXPECT_EQ(out, 0xAAU) << "output must be untouched on error";
}

TEST_F(RingBufTest, ResetDiscardsContent)
{
    ASSERT_EQ(motor_ctrl_push(&rb_, 1U), MOTOR_CTRL_OK);
    motor_ctrl_reset(&rb_);
    EXPECT_TRUE(motor_ctrl_is_empty(&rb_));
}

TEST(RingBufArgs, RejectsInvalidArguments)
{
    motor_ctrl_t rb{};
    std::uint8_t storage[2] = {0U, 0U};
    std::uint8_t out = 0U;
    EXPECT_EQ(motor_ctrl_init(nullptr, storage, 2U), MOTOR_CTRL_ERR_NULL);
    EXPECT_EQ(motor_ctrl_init(&rb, nullptr, 2U), MOTOR_CTRL_ERR_NULL);
    EXPECT_EQ(motor_ctrl_init(&rb, storage, 0U), MOTOR_CTRL_ERR_SIZE);
    EXPECT_EQ(motor_ctrl_push(nullptr, 1U), MOTOR_CTRL_ERR_NULL);
    EXPECT_EQ(motor_ctrl_pop(nullptr, &out), MOTOR_CTRL_ERR_NULL);
    EXPECT_EQ(motor_ctrl_count(nullptr), 0U);
    EXPECT_FALSE(motor_ctrl_is_full(nullptr));
}

}  // namespace
