#ifndef MODEL_ENTITY_MANAGER_HPP
#define MODEL_ENTITY_MANAGER_HPP

#include <vector>
#include <algorithm>
#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Utils/Constants.hpp"

namespace model {

class EntityManager {
public:
    EntityManager() = default;
    ~EntityManager();

    // Deep copy support for the LevelLoader
    EntityManager(const EntityManager& other);
    EntityManager& operator=(EntityManager other);

    void addEntity(Entity* entity);
    void removeEntity(Entity* entity);
    void clear();
    void update();
    void updateEntityProperties();

    // Queries
    std::vector<Entity*> getEntitiesAt(const Position& pos) const;
    bool positionHasEntityType(const Position& pos, constants::PropertyType type) const;
    std::vector<Entity*> collectEntitiesWithComponentAt(const Position& pos, constants::PropertyType type) const;
    
    const std::vector<Entity*>& getAllEntities() const { return entities_; }
    const std::vector<Entity*>& getPlayers() const { return players_; }

private:
    std::vector<Entity*> entities_;
    std::vector<Entity*> players_;
    std::vector<Entity*> entitiesToDestroy_;

    void resolveInteractions();
    void checkInteractionBetween(Entity* e1, Entity* e2);
    void markForDestruction(Entity* e);
    void removeDeadEntities();

    // Rule processing helpers
    void resetAllEntityProperties();
    void scanAndApplyRules();
    void processIsBlock(Entity* isBlock);
    void tryApplyRule(constants::EntityType subject, constants::PropertyType property);
    void tryApplyRule(constants::EntityType changedType, constants::EntityType appliedType);
    
    constants::EntityType getSubjectAt(const Position& pos) const;
    constants::PropertyType getPropertyAt(const Position& pos) const;
};

} // namespace model

#endif // MODEL_ENTITY_MANAGER_HPP
