#include <optional>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

static_assert(__cplusplus >= 201703L, "This test requires C++17");

TEST(Smoke, SupportsCpp17AndMockExpectations)
{
    testing::MockFunction<std::optional<int>()> reader;
    EXPECT_CALL(reader, Call()).WillOnce(testing::Return(std::optional<int>{42}));
    EXPECT_EQ(reader.Call(), std::optional<int>{42});
}
