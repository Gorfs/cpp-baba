#include "Model/store/Board.hpp"
#include "Model/rules/RuleEngine.hpp"
#include "Model/manager/EntityManager.hpp"
#include "Model/systems/PushSystem.hpp"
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
  resolveInteractions();
  removeDeadEntities();
}

void EntityManager::updateEntityProperties() {
  resetAllEntityProperties();
  scanAndApplyRules();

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

void EntityManager::scanAndApplyRules() {
  for (Entity* entity : entities_) {
    if (entity && entity->getType() == constants::EntityType::TEXT_IS) {
      processIsBlock(entity);
    }
  }
}

void EntityManager::processIsBlock(Entity* isBlock) {
  Position pos = isBlock->getBoardPosition();

  // Horizontal Rule: Left (Subject) IS Right (Property)
  constants::EntityType subjH = getSubjectAt(Position(pos.x() - 1, pos.y()));
  constants::PropertyType propH = getPropertyAt(Position(pos.x() + 1, pos.y()));
  tryApplyRule(subjH, propH);

  // Vertical Rule: Top (Subject) IS Bottom (Property)
  constants::EntityType subjV = getSubjectAt(Position(pos.x(), pos.y() - 1));
  constants::PropertyType propV = getPropertyAt(Position(pos.x(), pos.y() + 1));
  tryApplyRule(subjV, propV);

  // Horizontal Rule: Left (Subject) IS Right (Property)
  constants::EntityType subjH1 = getSubjectAt(Position(pos.x() - 1, pos.y()));
  constants::EntityType subjH2 = getSubjectAt(Position(pos.x() + 1, pos.y()));
  tryApplyRule(subjH1, subjH2);

  // Vertical Rule: Top (Subject) IS Bottom (Property)
  constants::EntityType subjV1 = getSubjectAt(Position(pos.x(), pos.y() - 1));
  constants::EntityType subjV2 = getSubjectAt(Position(pos.x(), pos.y() + 1));
  tryApplyRule(subjV1, subjV2);

}

void EntityManager::tryApplyRule(constants::EntityType subject, constants::PropertyType property) {
  if (subject == constants::EntityType::ENTITY_NONE ||
      property == constants::PropertyType::PROPERTY_NONE) {
    return;
  }

  for (Entity* e : entities_) {
    if (e && e->getType() == subject) {
      e->addProperty(property);
    }
  }
}
void EntityManager::tryApplyRule(constants::EntityType changedType, constants::EntityType appliedType) {
  if (changedType == constants::EntityType::ENTITY_NONE ||
      appliedType == constants::EntityType::ENTITY_NONE) {
    return;
  }
  for (Entity* e : entities_) {
    if (e && e->getType() == changedType) {
      e->setEntityType(appliedType);
    }
  }
}

constants::EntityType EntityManager::getSubjectAt(const Position& pos) const {
  for (Entity* e : getEntitiesAt(pos)) {
    if (!e) continue;
    constants::EntityType type = e->getRepresentedEntityType();
    if (type != constants::EntityType::ENTITY_NONE) return type;
  }
  return constants::EntityType::ENTITY_NONE;
}

constants::PropertyType EntityManager::getPropertyAt(const Position& pos) const {
  for (Entity* e : getEntitiesAt(pos)) {
    if (!e) continue;
    constants::PropertyType type = e->getRepresentedPropertyType();
    if (type != constants::PropertyType::PROPERTY_NONE) return type;
  }
  return constants::PropertyType::PROPERTY_NONE;
}

void EntityManager::resolveInteractions() {
  rules::RuleEngine &engine = rules::getGlobalRuleEngine();

  for (Entity* e1 : entities_) {
    if (!e1) continue;

    std::vector<Entity*> occupants = getEntitiesAt(e1->getBoardPosition());
    for (Entity* e2 : occupants) {
      if (!e2 || e1 == e2) continue;
      checkInteractionBetween(e1, e2, engine);
    }
  }
  removeDeadEntities();
}

void EntityManager::checkInteractionBetween(Entity* e1, Entity* e2, rules::RuleEngine &engine) {
  const std::vector<constants::PropertyType> &props1 = e1->getProperties();
  const std::vector<constants::PropertyType> &props2 = e2->getProperties();

  rules::InteractionContext ctx;
  ctx.posA = e1->getBoardPosition();
  ctx.posB = e2->getBoardPosition();

  for (std::size_t i = 0; i < props1.size(); ++i) {
    for (std::size_t j = 0; j < props2.size(); ++j) {
      rules::InteractionResult res = engine.resolve(props1[i], props2[j], ctx);

      if (res == rules::INTERACTION_KILL_FIRST || res == rules::INTERACTION_KILL_BOTH) {
        markForDestruction(e1);
      }
      if (res == rules::INTERACTION_KILL_SECOND || res == rules::INTERACTION_KILL_BOTH) {
        markForDestruction(e2);
      }
      // Win status is now managed by GameState via GameManager::updateWinCondition()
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
