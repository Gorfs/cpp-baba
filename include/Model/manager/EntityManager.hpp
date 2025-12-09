#ifndef MODEL_ENTITY_MANAGER_HPP
#define MODEL_ENTITY_MANAGER_HPP

#include <vector>
#include "Model/store/Entity.hpp"
#include "Model/store/Position.hpp"
#include "Model/store/Board.hpp"
#include "Utils/Constants.hpp"
#include "Model/rules/RuleEngine.hpp"

namespace model {

class EntityManager {
public:
    explicit EntityManager(Board& board);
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

    // Movement
    bool isInBounds(const Position& pos) const;
    bool moveEntity(Entity* entity, constants::Direction dir);
    void moveEntities(const std::vector<Entity*>& group, constants::Direction dir);

    Board &getBoard() { return board_; }

    void markForDestruction(Entity* e);

private:
    Board& board_;
    std::vector<Entity*> entities_;
    std::vector<Entity*> players_;
    std::vector<Entity*> entitiesToDestroy_;

    void resolveInteractions();
    void checkInteractionBetween(Entity* e1, Entity* e2, rules::RuleEngine &engine);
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
