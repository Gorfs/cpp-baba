#include "Model/EntityManager.hpp"
#include "Utils/Helpers.hpp"
#include <stdexcept>
#include <iostream>
#include <functional>

namespace model {

EntityManager::~EntityManager() {
    clear();
}

EntityManager::EntityManager(const EntityManager& other) {
    for (Entity* entity : other.entities_) {
        if (entity) {
            entities_.push_back(new Entity(*entity));
        }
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
    
    // on gere les BABA is ROCK etc...
    constants::EntityType subjI = getSubjectAt(Position(pos.x() - 1, pos.y()));
    constants::EntityType propI = getSubjectAt(Position(pos.x() + 1, pos.y()));
    tryApplyRule(subjI, propI);

    constants::EntityType subjJ = getSubjectAt(Position(pos.x(), pos.y() - 1));
    constants::EntityType propJ = getSubjectAt(Position(pos.x(), pos.y() + 1));
    tryApplyRule(subjJ, propJ);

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
void EntityManager::tryApplyRule(constants::EntityType changedType , constants::EntityType appliedType) {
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
    for (Entity* e1 : entities_) {
        if (!e1) continue;
        
        // Optimization: only check against entities at the same position
        std::vector<Entity *> occupants = getEntitiesAt(e1->getBoardPosition());
        for (Entity* e2 : occupants) {
            if (!e2 || e1 == e2) continue;
            checkInteractionBetween(e1, e2);
        }
    }
    removeDeadEntities();
}

void EntityManager::checkInteractionBetween(Entity* e1, Entity* e2) {
    for (constants::PropertyType p1 : e1->getProperties()) {
        for (constants::PropertyType p2 : e2->getProperties()) {
            utils::InteractionResult res = utils::determineInteraction(p1, p2);
            
            if (res == utils::InteractionResult::KILL_FIRST || res == utils::InteractionResult::KILL_BOTH) {
                markForDestruction(e1);
            }
            if (res == utils::InteractionResult::KILL_SECOND || res == utils::InteractionResult::KILL_BOTH) {
                markForDestruction(e2);
            }
        }
    }
}

void EntityManager::markForDestruction(Entity* e) {
    if (std::find(entitiesToDestroy_.begin(), entitiesToDestroy_.end(), e) == entitiesToDestroy_.end()) {
        entitiesToDestroy_.push_back(e);
    }
}

void EntityManager::removeDeadEntities() {
    for (Entity* e : entitiesToDestroy_) {
        removeEntity(e);
    }
    entitiesToDestroy_.clear();
}

} // namespace model
