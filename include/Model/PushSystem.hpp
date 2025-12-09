#ifndef MODEL_PUSHSYSTEM_HPP
#define MODEL_PUSHSYSTEM_HPP

#include "store/Entity.hpp"
#include "store/Position.hpp"
#include "manager/EntityManager.hpp"
#include "Utils/Constants.hpp"

namespace model {
class PushSystem {
 public:

  static bool tryPush(EntityManager& entityManager, Entity* pusher, constants::Direction dir);

 private:
  static bool canChainPush(const EntityManager& entityManager, const Position& firstPos, constants::Direction dir);
};

}  // namespace model

#endif  // MODEL_PUSHSYSTEM_HPP
