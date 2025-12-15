#include "Model/systems/RuleDetector.hpp"
#include "Model/manager/EntityManager.hpp"
#include "Model/store/Entity.hpp"

namespace model {

void RuleDetector::scanAndApplyRules(EntityManager& entityManager) {
  const std::vector<Entity*>& entities = entityManager.getAllEntities();

  for (Entity* entity : entities) {
    if (entity && entity->getType() == constants::EntityType::TEXT_IS) {
      processIsBlock(entity, entityManager);
    }
  }
}

void RuleDetector::processIsBlock(Entity* isBlock, EntityManager& entityManager) {
  Position pos = isBlock->getBoardPosition();

  // Horizontal Rule: Left (Subject) IS Right (Property)
  constants::EntityType subjH = getSubjectAt(Position(pos.x() - 1, pos.y()), entityManager);
  constants::PropertyType propH = getPropertyAt(Position(pos.x() + 1, pos.y()), entityManager);
  applyPropertyRule(subjH, propH, entityManager);

  // Vertical Rule: Top (Subject) IS Bottom (Property)
  constants::EntityType subjV = getSubjectAt(Position(pos.x(), pos.y() - 1), entityManager);
  constants::PropertyType propV = getPropertyAt(Position(pos.x(), pos.y() + 1), entityManager);
  applyPropertyRule(subjV, propV, entityManager);

  // Horizontal Transformation Rule: Left (Type1) IS Right (Type2)
  constants::EntityType subjH1 = getSubjectAt(Position(pos.x() - 1, pos.y()), entityManager);
  constants::EntityType subjH2 = getSubjectAt(Position(pos.x() + 1, pos.y()), entityManager);
  applyTransformRule(subjH1, subjH2, entityManager);

  // Vertical Transformation Rule: Top (Type1) IS Bottom (Type2)
  constants::EntityType subjV1 = getSubjectAt(Position(pos.x(), pos.y() - 1), entityManager);
  constants::EntityType subjV2 = getSubjectAt(Position(pos.x(), pos.y() + 1), entityManager);
  applyTransformRule(subjV1, subjV2, entityManager);
}

void RuleDetector::applyPropertyRule(constants::EntityType subject,
                                     constants::PropertyType property,
                                     EntityManager& entityManager) {
  if (subject == constants::EntityType::ENTITY_NONE ||
      property == constants::PropertyType::PROPERTY_NONE) {
    return;
  }

  const std::vector<Entity*>& entities = entityManager.getAllEntities();
  for (Entity* e : entities) {
    if (e && e->getType() == subject) {
      e->addProperty(property);
    }
  }
}

void RuleDetector::applyTransformRule(constants::EntityType sourceType,
                                      constants::EntityType targetType,
                                      EntityManager& entityManager) {
  if (sourceType == constants::EntityType::ENTITY_NONE ||
      targetType == constants::EntityType::ENTITY_NONE) {
    return;
  }

  const std::vector<Entity*>& entities = entityManager.getAllEntities();
  for (Entity* e : entities) {
    if (e && e->getType() == sourceType) {
      e->setEntityType(targetType);
    }
  }
}

constants::EntityType RuleDetector::getSubjectAt(const Position& pos,
                                                  const EntityManager& entityManager) const {
  std::vector<Entity*> entitiesAtPos = entityManager.getEntitiesAt(pos);

  for (Entity* e : entitiesAtPos) {
    if (!e) continue;
    constants::EntityType type = e->getRepresentedEntityType();
    if (type != constants::EntityType::ENTITY_NONE) return type;
  }
  return constants::EntityType::ENTITY_NONE;
}

constants::PropertyType RuleDetector::getPropertyAt(const Position& pos,
                                                     const EntityManager& entityManager) const {
  std::vector<Entity*> entitiesAtPos = entityManager.getEntitiesAt(pos);

  for (Entity* e : entitiesAtPos) {
    if (!e) continue;
    constants::PropertyType type = e->getRepresentedPropertyType();
    if (type != constants::PropertyType::PROPERTY_NONE) return type;
  }
  return constants::PropertyType::PROPERTY_NONE;
}

}  // namespace model
