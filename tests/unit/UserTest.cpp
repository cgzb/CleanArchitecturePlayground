#include "domain/entities/User.h"
#include <gtest/gtest.h>
#include <stdexcept>

using namespace domain::entities;

class UserTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Common setup for tests
    }
};

TEST_F(UserTest, ConstructorCreatesValidUser) {
    User user("123", "John Doe", "john@example.com");

    EXPECT_EQ("123", user.getId());
    EXPECT_EQ("John Doe", user.getName());
    EXPECT_EQ("john@example.com", user.getEmail());
}

TEST_F(UserTest, ConstructorThrowsOnEmptyId) {
    EXPECT_THROW(
        User("", "John Doe", "john@example.com"),
        std::invalid_argument
    );
}

TEST_F(UserTest, ConstructorThrowsOnEmptyName) {
    EXPECT_THROW(
        User("123", "", "john@example.com"),
        std::invalid_argument
    );
}

TEST_F(UserTest, ConstructorThrowsOnInvalidEmail) {
    EXPECT_THROW(
        User("123", "John Doe", "invalid-email"),
        std::invalid_argument
    );
}

TEST_F(UserTest, SetNameUpdatesName) {
    User user("123", "John Doe", "john@example.com");
    user.setName("Jane Smith");

    EXPECT_EQ("Jane Smith", user.getName());
}

TEST_F(UserTest, SetNameThrowsOnEmptyName) {
    User user("123", "John Doe", "john@example.com");

    EXPECT_THROW(user.setName(""), std::invalid_argument);
}

TEST_F(UserTest, EmailValidationAcceptsValidEmails) {
    EXPECT_TRUE(User::isValidEmail("test@example.com"));
    EXPECT_TRUE(User::isValidEmail("user.name@example.co.uk"));
    EXPECT_TRUE(User::isValidEmail("user+tag@example.com"));
}

TEST_F(UserTest, EmailValidationRejectsInvalidEmails) {
    EXPECT_FALSE(User::isValidEmail(""));
    EXPECT_FALSE(User::isValidEmail("invalid"));
    EXPECT_FALSE(User::isValidEmail("@example.com"));
    EXPECT_FALSE(User::isValidEmail("user@"));
    EXPECT_FALSE(User::isValidEmail("user@example"));
}

TEST_F(UserTest, DescribeReturnsCorrectFormat) {
    User user("123", "John Doe", "john@example.com");
    std::string description = user.describe();

    EXPECT_TRUE(description.find("John Doe") != std::string::npos);
    EXPECT_TRUE(description.find("john@example.com") != std::string::npos);
}
