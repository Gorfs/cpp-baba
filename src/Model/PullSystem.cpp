#include "Model/PullSystem.hpp"

#include "Model/store/Position.hpp"
#include "Model/PullSystem.hpp"

namespace model {

Position getPulledPosition(const Position& pullerPos,
                           constants::Direction dir) {
  int x = pullerPos.x();
  int y = pullerPos.y();
  switch (dir) {
    case constants::Direction::Left:
      return Position(x + 1, y);
    case constants::Direction::Right:
      return Position(x - 1, y);
    case constants::Direction::Up:
      return Position(x, y + 1);
    case constants::Direction::Down:
      return Position(x, y - 1);
    default:
      return Position(-1, -1);  // invalid position
  }
}

std::vector<Entity*> getPulledEntites(
    EntityManager& entityManager, const Position& pullerPos,
    constants::Direction dir) {
  Position pulledPos = getPulledPosition(pullerPos, dir);
  std::vector<Entity*> pulledEntities;
  for (Entity* ent : entityManager.getEntitiesAt(pulledPos)) {
    if (ent->hasProperty(constants::PropertyType::PULL)) {
      pulledEntities.push_back(ent);
    }
  }
  return pulledEntities;
}

bool tryPull(EntityManager& entityManager, Entity* puller,
             constants::Direction dir) {
  std::vector<Entity*> entitiesAtPulledPosWithPull =
      getPulledEntites(entityManager, puller->getBoardPosition(), dir);
  if (entitiesAtPulledPosWithPull.empty()) {
    return false;
  }
  if (!entityManager.moveEntity(puller, dir)) {
    return false;
  }
  entityManager.moveEntities(entitiesAtPulledPosWithPull, dir);
  return true;
}

}  // namespace model
