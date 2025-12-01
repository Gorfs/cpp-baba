#include "Model/GameState.hpp"
#include "Model/Board.hpp"
#include "Model/EntityManager.hpp"

namespace model {

void GameState::checkWinCondition(Board* board_) {
    if (!board_) return;

    EntityManager& entityManager = board_->getEntityManager();

    for (Entity* player : entityManager.getPlayers()) {
        if (!player) continue;
        Position pos = player->getBoardPosition();
        std::vector<Entity*> occupants = entityManager.getEntitiesAt(pos);
        for (Entity* e : occupants) {
            if (e && e->hasProperty(constants::PropertyType::WIN)) {
                board_->setWinStatus(true);
                return;
            }
        }
    }
}

} // namespace model
