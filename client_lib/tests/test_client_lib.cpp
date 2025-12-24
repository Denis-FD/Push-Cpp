// test_client_lib.cpp

#include <gtest/gtest.h>

#include "../src/client_lib.h"

using namespace client_lib;
using namespace std::literals;

TEST(ClientLibTest, clientTypeToString) {
    EXPECT_EQ(clientTypeToString(ClientType::Admin), "admin"sv);
    EXPECT_EQ(clientTypeToString(ClientType::User), "user"sv);
    EXPECT_EQ(clientTypeToString(ClientType::Unknown), "unknown"sv);
}

TEST(ClientLibTest, stringToClientType) {
    EXPECT_EQ(stringToClientType("admin"sv), ClientType::Admin);
    EXPECT_EQ(stringToClientType("user"sv), ClientType::User);
    EXPECT_EQ(stringToClientType("unknown"sv), ClientType::Unknown);
    EXPECT_EQ(stringToClientType("invalid"sv), ClientType::Unknown);
}

TEST(ClientLibTest, AuthorizeClientValidCredentials) {
    auto admin = authorizeClient(ADMIN_TEST_LOGIN, ADMIN_TEST_PASSWORD);
    ASSERT_TRUE(admin.has_value());
    EXPECT_EQ(admin.value(), ClientType::Admin);

    auto user = authorizeClient(USER_TEST_LOGIN, USER_TEST_PASSWORD);
    ASSERT_TRUE(user.has_value());
    EXPECT_EQ(user.value(), ClientType::User);
}

TEST(ClientLibTest, AuthorizeClientInvalidCredentials) {
    auto invalid1 = authorizeClient("wrong", "wrong");
    EXPECT_FALSE(invalid1.has_value());

    auto invalid2 = authorizeClient(ADMIN_TEST_LOGIN, "wrong");
    EXPECT_FALSE(invalid2.has_value());

    auto invalid3 = authorizeClient("", "");
    EXPECT_FALSE(invalid3.has_value());
}
