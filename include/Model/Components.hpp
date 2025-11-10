// behavior-specific property components (no per-frame update)
#ifndef MODEL_COMPONENTS_HPP
#define MODEL_COMPONENTS_HPP

#include "Model/Component.hpp"

namespace model {

class YouComponent : public Component {
public:
    config::PropertyType property() const { return config::PropertyType::YOU; }
    // YOU does not alter movement directly, controller handles input
};

class StopComponent : public Component {
public:
    config::PropertyType property() const { return config::PropertyType::STOP; }
    bool canMove(Entity& owner, int dx, int dy) override { (void)owner; (void)dx; (void)dy; return false; }
};

class PushComponent : public Component {
public:
    config::PropertyType property() const { return config::PropertyType::PUSH; }
};

class MeltComponent : public Component {
public:
    config::PropertyType property() const { return config::PropertyType::MELT; }
    bool onSuperPose(Entity& owner, Entity& other) override; // if other is HOT -> owner removed
};

class HotComponent : public Component {
public:
    config::PropertyType property() const { return config::PropertyType::HOT; }
};

class SinkComponent : public Component {
public:
    config::PropertyType property() const { return config::PropertyType::SINK; }
    bool onSuperPose(Entity& owner, Entity& other) override; // both should be removed
};

} // namespace model

#endif // MODEL_COMPONENTS_HPP