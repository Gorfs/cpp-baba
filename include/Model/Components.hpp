#ifndef MODEL_COMPONENTS_HPP
#define MODEL_COMPONENTS_HPP

#include "Model/Component.hpp"

namespace model {

class YouComponent : public Component {
 public:
  YouComponent() : Component(constants::PropertyType::YOU) {}

  bool canMove(Entity& owner, int dx, int dy) override {
    (void)owner;
    (void)dx;
    (void)dy;
    return true;  // YOU peut se déplacer librement
  }

  bool shouldDieOnSuperpose(Entity& owner, Entity& other) override {
    (void)owner;
    (void)other;
    return false;  // YOU ne meurt pas par superposition
  }
};

class StopComponent : public Component {
 public:
  StopComponent() : Component(constants::PropertyType::STOP) {}

  bool canMove(Entity& owner, int dx, int dy) override {
    (void)owner;
    (void)dx;
    (void)dy;
    return false;  // STOP bloque le mouvement
  }

  bool shouldDieOnSuperpose(Entity& owner, Entity& other) override {
    (void)owner;
    (void)other;
    return false;
  }
};

class PushComponent : public Component {
 public:
  PushComponent() : Component(constants::PropertyType::PUSH) {}

  bool canMove(Entity& owner, int dx, int dy) override {
    (void)owner;
    (void)dx;
    (void)dy;
    return true;  // PUSH peut bouger (mais via système de push)
  }

  bool shouldDieOnSuperpose(Entity& owner, Entity& other) override {
    (void)owner;
    (void)other;
    return false;
  }
};

class MeltComponent : public Component {
 public:
  MeltComponent() : Component(constants::PropertyType::MELT) {}

  bool canMove(Entity& owner, int dx, int dy) override {
    (void)owner;
    (void)dx;
    (void)dy;
    return true;
  }

  bool shouldDieOnSuperpose(Entity& owner, Entity& other) override;
};

class HotComponent : public Component {
 public:
  HotComponent() : Component(constants::PropertyType::HOT) {}

  bool canMove(Entity& owner, int dx, int dy) override {
    (void)owner;
    (void)dx;
    (void)dy;
    return true;
  }

  bool shouldDieOnSuperpose(Entity& owner, Entity& other) override {
    (void)owner;
    (void)other;
    return false;
  }
};

class SinkComponent : public Component {
 public:
  SinkComponent() : Component(constants::PropertyType::SINK) {}

  bool canMove(Entity& owner, int dx, int dy) override {
    (void)owner;
    (void)dx;
    (void)dy;
    return true;
  }

  bool shouldDieOnSuperpose(Entity& owner, Entity& other) override;
};

}  // namespace model

#endif  // MODEL_COMPONENTS_HPP
