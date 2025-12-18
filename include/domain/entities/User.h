#ifndef DOMAIN_ENTITIES_USER_H
#define DOMAIN_ENTITIES_USER_H

#include "Entity.h"
#include <string>
#include <memory>

namespace domain {
namespace entities {

/**
 * @brief User entity representing a user in the system
 *
 * This is a simple example entity to demonstrate Clean Architecture
 * principles. In a real application, this would contain business logic
 * and validation rules.
 */
class User : public Entity {
private:
    std::string id_;
    std::string name_;
    std::string email_;

public:
    /**
     * @brief Construct a new User entity
     * @param id Unique identifier
     * @param name User's name
     * @param email User's email address
     */
    User(const std::string& id, const std::string& name, const std::string& email);

    /**
     * @brief Get the user's ID
     * @return User ID
     */
    const std::string& getId() const { return id_; }

    /**
     * @brief Get the user's name
     * @return User name
     */
    const std::string& getName() const { return name_; }

    /**
     * @brief Get the user's email
     * @return User email
     */
    const std::string& getEmail() const { return email_; }

    /**
     * @brief Update the user's name
     * @param name New name
     */
    void setName(const std::string& name);

    /**
     * @brief Validate email format
     * @param email Email to validate
     * @return true if valid, false otherwise
     */
    static bool isValidEmail(const std::string& email);

    // Override from Entity
    const char* describe() const override;
};

} // namespace entities
} // namespace domain

#endif // DOMAIN_ENTITIES_USER_H
