#ifndef DOMAIN_ENTITIES_ENTITY_H
#define DOMAIN_ENTITIES_ENTITY_H

namespace domain {
namespace entities {

/**
 * @brief Base class for all domain entities
 *
 * An entity is an object that has a distinct identity that runs through time
 * and different states. This base class provides common functionality for
 * all entities in the domain layer.
 */
class Entity {
public:
    virtual ~Entity() = default;

    /**
     * @brief Get a human-readable description of the entity
     * @return String description
     */
    virtual const char* describe() const = 0;
};

} // namespace entities
} // namespace domain

#endif // DOMAIN_ENTITIES_ENTITY_H
