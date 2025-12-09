#include "Model/GameState.hpp"
#include "../../include/Model/manager/EntityManager.hpp"

namespace model {

bool GameState::hasPlayerWon(const EntityManager& entityManager) {

    for (Entity* player : entityManager.getPlayers()) {
        if (!player) continue;
        Position pos = player->getBoardPosition();
        std::vector<Entity*> occupants = entityManager.getEntitiesAt(pos);
        for (Entity* e : occupants) {
            if (e && e->hasProperty(constants::PropertyType::WIN)) {
                return true;
            }
        }
    }
    return false;
}

} // namespace model
