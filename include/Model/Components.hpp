// behavior-specific property components (no per-frame update)
#ifndef MODEL_COMPONENTS_HPP
#define MODEL_COMPONENTS_HPP

#include "Model/Component.hpp"

namespace model {

class YouComponent : public Component {
 public:
  YouComponent() : Component(constants::PropertyType::YOU) {}
  // YOU does not alter movement directly; controller handles input
};

class StopComponent : public Component {
 public:
  StopComponent() : Component(constants::PropertyType::STOP) {}
  bool canMove(Entity& owner, int dx, int dy) override {
    (void)owner;
    (void)dx;
    (void)dy;
    return false;
  }
};

class PushComponent : public Component {
 public:
  PushComponent() : Component(constants::PropertyType::PUSH) {}
  // PUSH is passive; movement system checks for presence
};

class MeltComponent : public Component {
 public:
  MeltComponent() : Component(constants::PropertyType::MELT) {}
  bool shouldDieOnSuperpose(Entity& owner, Entity& other)
      override;  // if other has HOT -> owner removed
};

class HotComponent : public Component {
 public:
  HotComponent() : Component(constants::PropertyType::HOT) {}
};

class SinkComponent : public Component {
 public:
  SinkComponent() : Component(constants::PropertyType::SINK) {}
  bool shouldDieOnSuperpose(Entity& owner,
                            Entity& other) override;  // both should be removed
};

}  // namespace model

#endif  // MODEL_COMPONENTS_HPP
