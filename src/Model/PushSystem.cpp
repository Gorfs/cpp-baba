#include "Model/PushSystem.hpp"
#include "Model/EntityManager.hpp"

#include "Utils/Helpers.hpp"
#include "Utils/Logger.hpp"
#include <iostream>

namespace model {

bool PushSystem::tryPush(EntityManager& entityManager, Entity* pusher, constants::Direction dir) {
  if (!pusher) return false;
  Position target = utils::calculateNextPosition(pusher->getBoardPosition(), dir);
  if (!entityManager.isInBounds(target)) return false;
  
  if (entityManager.collectEntitiesWithComponentAt(target, constants::PropertyType::PUSH).empty()) return true;  // nothing to push
  
  if (!canChainPush(entityManager, target, dir)) return false;

  std::vector<std::vector<Entity*>> segments;
  Position currentPosition = target;
  while (true) {
    std::vector<Entity*> segment = entityManager.collectEntitiesWithComponentAt(currentPosition, constants::PropertyType::PUSH);
    if (segment.empty()) break;
    if (entityManager.positionHasEntityType(currentPosition, constants::PropertyType::YOU)) break;
    segments.push_back(segment);
    currentPosition = utils::calculateNextPosition(currentPosition, dir);
  }
  entityManager.moveEntity(segments[0][0], dir);
  return true;
}

bool PushSystem::canChainPush(const EntityManager& entityManager, const Position& firstPos, constants::Direction dir) {
  Position current = firstPos;
  while (true) {
    std::vector<Entity*> pushables = entityManager.collectEntitiesWithComponentAt(current, constants::PropertyType::PUSH);
    if (pushables.empty()) return true;  // end of chain -> space beyond is free
    Position next = utils::calculateNextPosition(current, dir);
    if (!entityManager.isInBounds(next)) return false;
    // If any STOP (non-player) entity at next position -> cannot push
    for (Entity* e : entityManager.getEntitiesAt(next)) {
      if (e && e->isPlayerControlled()){
        return canChainPush(entityManager, next, dir);
      }  
      if (e && e->blocksMovement()) {
        if (e->hasProperty(constants::LOCK)) {
          for (Entity* entity : pushables) {
            if (entity->hasProperty(constants::PropertyType::OPEN)) return true;
          }
        }
        return false;
      }
    }
    current = next;
  }
}

}  // namespace model
