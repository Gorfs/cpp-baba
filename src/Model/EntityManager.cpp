#include "Model/EntityManager.hpp"
#include "Utils/Helpers.hpp"
#include <stdexcept>
#include <iostream>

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
    return *this;
}

void EntityManager::addEntity(Entity* entity) {
    if (entity) entities_.push_back(entity);
}

void EntityManager::removeEntity(Entity* entity) {
    for (auto it = entities_.begin(); it != entities_.end(); ++it) {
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
    for (Entity* e : entities_) {
        if (e) e->update();
    }
    resolveInteractions();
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
