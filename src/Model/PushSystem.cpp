#include "Model/PushSystem.hpp"
#include "../../include/Model/manager/EntityManager.hpp"

#include "Utils/Helpers.hpp"
#include "Utils/Logger.hpp"
#include "../../include/Model/rules/RuleEngine.hpp"
#include <iostream>

namespace model {

// During push, we only care about hard blocking (e.g., STOP/LOCK via canEnter)
// and not about lethal interactions like SINK/HOT/DEFEAT. Death is resolved
// later in EntityManager::resolveInteractions.
static bool resolveTileEntry(EntityManager &entityManager,
                             Entity *mover,
                             const Position &from,
                             const Position &to) {
  rules::InteractionContext ctx;
  ctx.posA = from;
  ctx.posB = to;
  ctx.moverHasOpen = mover->hasProperty(constants::PropertyType::OPEN);
  ctx.entityManager = &entityManager;

  rules::RuleEngine &engine = rules::getGlobalRuleEngine();

  std::vector<Entity *> occupants = entityManager.getEntitiesAt(to);
  for (std::size_t i = 0; i < occupants.size(); ++i) {
    Entity *e = occupants[i];
    if (e == 0) continue;

    const std::vector<constants::PropertyType> &eProps = e->getProperties();
    for (std::size_t ip = 0; ip < eProps.size(); ++ip) {
      // Only use canEnter to decide if tile blocks movement; lethal effects
      // (SINK, HOT, etc.) are handled in the post-move interaction phase.
      if (!engine.canEnter(eProps[ip], ctx)) {
        return false;
      }
    }
  }

  return true;
}

bool PushSystem::tryPush(EntityManager& entityManager, Entity* pusher, constants::Direction dir) {
  if (!pusher) return false;
  Position from = pusher->getBoardPosition();
  Position target = utils::calculateNextPosition(from, dir);
  if (!entityManager.isInBounds(target)) return false;
  if (!resolveTileEntry(entityManager, pusher, from, target)) return false;

  std::vector<Entity*> pushables = entityManager.collectEntitiesWithComponentAt(target, constants::PropertyType::PUSH);
  if (pushables.empty()) {
    return true;
  }

  if (!canChainPush(entityManager, target, dir)) return false;

  entityManager.moveEntity(pushables[0], dir);
  return true;
}

bool PushSystem::canChainPush(const EntityManager& entityManager, const Position& firstPos, constants::Direction dir) {
  Position current = firstPos;
  while (true) {
    std::vector<Entity*> pushables = entityManager.collectEntitiesWithComponentAt(current, constants::PropertyType::PUSH);
    if (pushables.empty()) return true;
    Position next = utils::calculateNextPosition(current, dir);
    if (!entityManager.isInBounds(next)) return false;

    std::vector<Entity*> occupants = entityManager.getEntitiesAt(next);
    std::size_t i;
    for (i = 0; i < occupants.size(); ++i) {
      Entity *e = occupants[i];
      if (e != 0 && e->hasProperty(constants::PropertyType::YOU)) {
        return canChainPush(entityManager, next, dir);
      }
      if (e != 0 && e->hasProperty(constants::PropertyType::STOP)) {
        return false;
      }
    }

    current = next;
  }
}

}  // namespace model
