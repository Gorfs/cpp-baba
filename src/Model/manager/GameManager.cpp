#include "../../../include/Model/manager/GameManager.hpp"

#include "Model/PullSystem.hpp"
#include "Utils/Helpers.hpp"
#include "Utils/LevelLoader.hpp"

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
  const std::vector<Entity*>& entities = entityManager_.getPlayers();
  bool canMove = false;
  for (Entity* p : entities) {
    if (!p) continue;
    Position target = utils::calculateNextPosition(p->getBoardPosition(), dir);
    if (entityManager_.isInBounds(target)) {
      canMove = true;
      break;
    }
  }

  if (!canMove) return;  // Pas de sauvegarde si mouvement impossible

  // Sauvegarder SEULEMENT si mouvement réussi
  undoManager_.saveState(entityManager_, board_);

  if (ctrlModifier_) {
    // Mode PULL activé
    for (Entity* p : entities) {
      if (p) tryPull(entityManager_, p, dir);
    }
  } else {
    // Mode normal (PUSH)
    entityManager_.moveEntities(entities, dir);
  }

  entityManager_.update();
  updateWinCondition();
}

void GameManager::togglePause() {
  gameState_.togglePause();
}

void GameManager::updateWinCondition() {
  if (gameState_.hasPlayerWon(entityManager_)) {
    board_.setWinStatus(true);
    return;
  }
}

void GameManager::setCtrlModifier(bool activated) {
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

  undoManager_.clear();
}

bool GameManager::undoLastMove() {
  return undoManager_.undo(entityManager_, board_);
}

}  // namespace model
