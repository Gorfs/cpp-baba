#ifndef MODEL_PUSHSYSTEM_HPP
#define MODEL_PUSHSYSTEM_HPP

#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Utils/Constants.hpp"
#include "Model/EntityManager.hpp"

namespace model {
class PushSystem {
 public:
  /**
   * @brief Attempts to push entities in the given direction.
   * 
   * @param entityManager The entity manager.
   * @param pusher The entity initiating the push.
   * @param dir The direction of the push.
   * @return true if the push was successful (or nothing to push), false if blocked.
   */
  static bool tryPush(EntityManager& entityManager, Entity* pusher, constants::Direction dir);

 private:
  static bool canChainPush(const EntityManager& entityManager, const Position& firstPos, constants::Direction dir);
};

}  // namespace model

#endif  // MODEL_PUSHSYSTEM_HPP
