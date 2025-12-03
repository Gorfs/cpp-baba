#include "Model/GameManager.hpp"
#include "Utils/LevelLoader.hpp"
#include "Model/PullSystem.hpp"

namespace model {

GameManager::GameManager()
        : board_(10, 10),  // initial size, will be changed by level loader
            entityManager_(board_),
            gameState_(),
            levelManager_("levels/levels.json"),
            currentLevelIndex_(0) {
        loadLevelAtIndex(currentLevelIndex_);
        gameState_.setState(constants::GameState::Playing);
        ctrlModifier_ = false;
}

void GameManager::playerMove(constants::Direction dir) {
    const std::vector<Entity*>& players = entityManager_.getPlayers();
    if (ctrlModifier_){
        for (Entity* player : players){
            model::tryPull(entityManager_, player, dir);
        }
    }else{
        entityManager_.moveEntities(players, dir);
    }
    entityManager_.update(); // full update to resolve interactions
    updateWinCondition();
}


void GameManager::togglePause(){
    gameState_.togglePause();
}

void GameManager::updateWinCondition() {
    if (gameState_.hasPlayerWon(entityManager_)){
        board_.setWinStatus(true);
        return;
    }
}


void GameManager::setCtrlModifier(bool activated){
    ctrlModifier_ = activated;
}
    

std::vector<Entity*> GameManager::getAllEntities() const {
    return entityManager_.getAllEntities();
}

void GameManager::loadLevelAtIndex(std::size_t idx) {
    try {
        entityManager_.clear();
        levelManager_.loadLevelInto(idx, board_, entityManager_);
        gameState_.setState(constants::GameState::Playing);
        currentLevelIndex_ = idx;
    } catch (...) {
        gameState_.setState(constants::GameState::Quit);
    }
}

void GameManager::loadNextLevel() {
    try {
        levelManager_.loadNextInto(board_, entityManager_);
        currentLevelIndex_ = levelManager_.getCurrentLevelIndex();
    } catch (...) {
        gameState_.setState(constants::GameState::Quit);
    }
}

} // namespace model
