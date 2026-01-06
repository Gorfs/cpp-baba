#include "Model/store/Board.hpp"
#include "Model/rules/RuleEngine.hpp"
#include "Model/manager/EntityManager.hpp"
#include "Model/systems/PushSystem.hpp"
#include "Model/systems/RuleDetector.hpp"
#include "Model/systems/InteractionResolver.hpp"
#include "Utils/Helpers.hpp"
#include "Utils/Logger.hpp"
#include <iostream>


namespace model {

EntityManager::EntityManager(Board& board) : board_(board) {}

EntityManager::~EntityManager() {
  clear();
}

EntityManager::EntityManager(const EntityManager& other) : board_(other.board_) {
  entities_.reserve(other.entities_.size());
  try {
    for (Entity* entity : other.entities_) {
      if (entity) {
        entities_.push_back(new Entity(*entity));
      }
    }

    updateEntityProperties();

  } catch (...) {
    // Exception safety: clean up any entities allocated before exception
    clear();
    throw;
  }
}

EntityManager& EntityManager::operator=(EntityManager other) {
  // Copy-and-swap idiom or similar safe assignment
  // Since 'other' is passed by value, it's a copy. We can swap with it.
  std::swap(entities_, other.entities_);
  std::swap(entitiesToDestroy_, other.entitiesToDestroy_);
  std::swap(players_, other.players_);
  return *this;
}

void EntityManager::addEntity(Entity* entity) {
  if (entity) entities_.push_back(entity);
}

void EntityManager::removeEntity(Entity* entity) {
  for (std::vector<Entity*>::iterator it = entities_.begin(); it != entities_.end(); ++it) {
    if (*it == entity) {
      delete *it;
      entities_.erase(it);
      return;
    }
  }
}

void EntityManager::clear() {
  for (Entity* e : entities_) {
    delete e;
  }
  entities_.clear();
  entitiesToDestroy_.clear();
}

std::vector<Entity*> EntityManager::getEntitiesAt(const Position& pos) const {
  std::vector<Entity*> result;
  for (Entity* e : entities_) {
    if (e && e->getBoardPosition() == pos) {
      result.push_back(e);
    }
  }
  return result;
}

bool EntityManager::isInBounds(const Position& pos) const {
    return board_.isInBounds(pos);
}

bool EntityManager::moveEntity(Entity* entity, constants::Direction dir) {
    if (!entity) return false;
    Position current = entity->getBoardPosition();
    Position target = utils::calculateNextPosition(current, dir);
    if (!isInBounds(target)) return false;

    // Use the rule engine to decide if any property on the target tile blocks entry.
    rules::RuleEngine &engine = rules::getGlobalRuleEngine();
    rules::InteractionContext ctx;
    ctx.posA = current;
    ctx.posB = target;
    ctx.moverHasOpen = entity->hasProperty(constants::PropertyType::OPEN);
    ctx.entityManager = this;

    std::vector<Entity*> occupants = getEntitiesAt(target);
    bool requiresPush = false;

    for (std::size_t i = 0; i < occupants.size(); ++i) {
        Entity* o = occupants[i];
        if (!o) continue;

        const std::vector<constants::PropertyType> &props = o->getProperties();
        for (std::size_t j = 0; j < props.size(); ++j) {
            // If any property on the target tile disallows entry, movement is blocked.
            if (!engine.canEnter(props[j], ctx)) {
                return false;
            }
        }

        // Detect PUSH via properties; actual push resolution is handled by PushSystem.
        if (o->hasProperty(constants::PropertyType::PUSH)) {
            requiresPush = true;
        }
    }

    if (requiresPush && !PushSystem::tryPush(*this, entity, dir)) return false;

    entity->setPosition(target);
    entity->setFacingDirection(dir);
    return true;
}

void EntityManager::moveEntities(const std::vector<Entity*>& group, constants::Direction dir) {
    if (group.empty()) return;
    for (Entity* e : group) {
        Position current = e->getBoardPosition();
        Position target = utils::calculateNextPosition(current, dir);
        if (!isInBounds(target)) return;
    }
    for (Entity* e : group) {
        if (e) this->moveEntity(e, dir);
    }
}

bool EntityManager::positionHasEntityType(const Position& pos, constants::PropertyType type) const {
  for (Entity* e : getEntitiesAt(pos)) {
    if (e && e->hasProperty(type)) return true;
  }
  return false;
}

std::vector<Entity*> EntityManager::collectEntitiesWithComponentAt(const Position& pos, constants::PropertyType type) const {
  std::vector<Entity*> result;
  for (Entity* e : getEntitiesAt(pos)) {
    if (e && e->hasProperty(type)) result.push_back(e);
  }
  return result;
}

void EntityManager::update() {
  updateEntityProperties();
  for (Entity* e : entities_) {
    if (e) e->update();
  }

  // Delegate interaction resolution to InteractionResolver
  InteractionResolver resolver;
  resolver.resolveInteractions(*this);
  removeDeadEntities();
}

void EntityManager::updateEntityProperties() {
  resetAllEntityProperties();

  // Delegate rule detection to RuleDetector
  RuleDetector detector;
  detector.scanAndApplyRules(*this);

  players_.clear();
  for (Entity* e : entities_) {
    if (e && e->hasProperty(constants::PropertyType::YOU)) {
      players_.push_back(e);
    }
  }
}

void EntityManager::resetAllEntityProperties() {
  for (Entity* e : entities_) {
    if (e) {
      e->resetProperties();
      // Text blocks are intrinsically PUSH
      if (e->getType() >= constants::EntityType::TEXT_BABA && e->getType() <= constants::EntityType::TEXT_DEFEAT) {
        e->addProperty(constants::PropertyType::PUSH);
      }
      if (e->hasProperty(constants::PropertyType::YOU)) {
        e->addProperty(constants::PropertyType::STOP);
      }
    }
  }
}

void EntityManager::markForDestruction(Entity* e) {
  if (std::find(entitiesToDestroy_.begin(), entitiesToDestroy_.end(), e) == entitiesToDestroy_.end()) {
    utils::log(utils::LogLevel::DEBUG, "Marking entity for destruction");
    entitiesToDestroy_.push_back(e);
  }
}

void EntityManager::removeDeadEntities() {
  for (Entity* e : entitiesToDestroy_) {
    removeEntity(e);
  }
  entitiesToDestroy_.clear();
}

}  // namespace model
