#include <gtest/gtest.h>
#include "../src/server.h"
#include "fake_client.h"
#include "test_dispatcher.h"

TEST(PushDispatcherTest, PushIsDeliveredToClient)
{
    FakeClient client;
    TestDispatcher dispatcher(client);

    auto push = std::make_shared<IPush>(
        Type1,
        Notification,
        "Hello test"
    );

    dispatcher.Post(push);

    ASSERT_EQ(client.receivedCount(), 1);
    ASSERT_EQ(client.lastPush()->payload, "Hello test");
}

TEST(PushDispatcherTest, NullPushIsIgnored)
{
    FakeClient client;
    TestDispatcher dispatcher(client);

    dispatcher.Post(nullptr);

    ASSERT_EQ(client.receivedCount(), 0);
}

TEST(PushDispatcherTest, MultiplePushesAreDelivered)
{
    FakeClient client;
    TestDispatcher dispatcher(client);

    dispatcher.Post(std::make_shared<IPush>(Type1, Notification, "One"));
    dispatcher.Post(std::make_shared<IPush>(Type2, Warning, "Two"));
    dispatcher.Post(std::make_shared<IPush>(Type1, Alert, "Three"));

    ASSERT_EQ(client.receivedCount(), 3);
    ASSERT_EQ(client.lastPush()->payload, "Three");
}

int main(int argc, char **argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  // ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}