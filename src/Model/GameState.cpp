#include "Model/GameState.hpp"
#include "Model/manager/EntityManager.hpp"

namespace model {

bool GameState::checkWinCondition(const EntityManager& entityManager) {
    const std::vector<Entity*>& allEntities = entityManager.getAllEntities();

    for (Entity* entity : allEntities) {
        if (!entity || !entity->hasProperty(constants::PropertyType::YOU)) {
            continue;
        }

        // This entity has YOU property - check if it's on a WIN tile
        Position pos = entity->getBoardPosition();
        std::vector<Entity*> occupants = entityManager.getEntitiesAt(pos);

        for (Entity* occupant : occupants) {
            if (occupant && occupant->hasProperty(constants::PropertyType::WIN)) {
                hasWon_ = true;
                return true;
            }
        }
    }

    return false;
}

} // namespace model
