#include "Model/GameManager.hpp"

namespace model {

GameManager::GameManager(Board& board, GameState& gameState)
    : board_(board), gameState_(gameState) {}

void GameManager::update() {
    updateWinCondition();
}

void GameManager::updateWinCondition() {
    EntityManager& entityManager = board_.getEntityManager();

    for (Entity* player : entityManager.getPlayers()) {
        if (!player) continue;
        Position pos = player->getBoardPosition();
        std::vector<Entity*> occupants = entityManager.getEntitiesAt(pos);
        for (Entity* e : occupants) {
            if (e && e->hasProperty(constants::PropertyType::WIN)) {
                board_.setWinStatus(true);
                return;
            }
        }
    }
}

} // namespace model
