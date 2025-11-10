#ifndef MODEL_COMPONENT_HPP
#define MODEL_COMPONENT_HPP

#include "Config/Constants.hpp"

namespace model {

class Entity; // forward declaration

class Component {
public:
    virtual ~Component() {}

    // identifier (e.g. YOU, PUSH, MELT)
    virtual config::PropertyType property() const = 0;

    // Query if the owner can move by (dx,dy) from its current tile.
    // Return false to block movement, true to allow.
    virtual bool canMove(Entity& owner, int dx, int dy) { (void)owner; (void)dx; (void)dy; return true; }

    // Called when owner collides with another entity occupying the same tile after movement.
    // Return true if the other entity should be removed, false otherwise.
    virtual bool onCollide(Entity& owner, Entity& other) { (void)owner; (void)other; return false; }

    // Some behaviors (like PUSH) act on a blocking entity; this hook runs on the blocker.
    // Return true if the blocker was moved (i.e., movement should continue), false otherwise.
    virtual bool onPushed(Entity& blocker, int dx, int dy) { (void)blocker; (void)dx; (void)dy; return false; }
};

} // namespace model

#endif // MODEL_COMPONENT_HPP
