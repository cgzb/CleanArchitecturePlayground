#include "domain/entities/User.h"
#include <regex>
#include <stdexcept>

namespace domain {
namespace entities {

User::User(const std::string& id, const std::string& name, const std::string& email)
    : id_(id), name_(name), email_(email) {
    if (id_.empty()) {
        throw std::invalid_argument("User ID cannot be empty");
    }
    if (name_.empty()) {
        throw std::invalid_argument("User name cannot be empty");
    }
    if (!isValidEmail(email_)) {
        throw std::invalid_argument("Invalid email format");
    }
}

void User::setName(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("User name cannot be empty");
    }
    name_ = name;
}

bool User::isValidEmail(const std::string& email) {
    // Simple email validation regex
    const std::regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return std::regex_match(email, pattern);
}

const char* User::describe() const {
    static std::string description;
    description = "User: " + name_ + " (" + email_ + ")";
    return description.c_str();
}

} // namespace entities
} // namespace domain
