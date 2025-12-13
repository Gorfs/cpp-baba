#include "Model/systems/MoveHandler.hpp"
#include "Model/systems/PullSystem.hpp"
#include "Utils/Helpers.hpp"

namespace model {

bool MoveHandler::canMove(const EntityManager& entityManager, constants::Direction dir) const {
  const std::vector<Entity*>& players = entityManager.getPlayers();

  for (Entity* p : players) {
    if (!p) continue;
    Position target = utils::calculateNextPosition(p->getBoardPosition(), dir);
    if (entityManager.isInBounds(target)) {
      return true;
    }
  }
  return false;
}

bool MoveHandler::executeMove(EntityManager& entityManager,
                               constants::Direction dir,
                               bool pullMode) {
  const std::vector<Entity*>& players = entityManager.getPlayers();

  if (pullMode) {
    // Mode PULL activé
    for (Entity* p : players) {
      if (p) tryPull(entityManager, p, dir);
    }
  } else {
    // Mode normal (PUSH)
    entityManager.moveEntities(players, dir);
  }

  return true;
}

}  // namespace model
