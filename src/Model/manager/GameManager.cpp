#include "Model/manager/GameManager.hpp"

#include <algorithm>
#include "Utils/Helpers.hpp"

namespace model {

GameManager::GameManager()
    : board_(10, 10),  // initial size, will be changed by level loader
      entityManager_(board_),
      gameState_(),
      undoManager_(100),
      levelManager_("levels/levels.json"),
      moveHandler_(),
      isBackgroundEnabled_(true) {
  loadLevelAtIndex(0);
}

void GameManager::playerMove(constants::Direction dir) {
  // Vérifier si le mouvement est possible
  if (!moveHandler_.canMove(entityManager_, dir)) {
    // Even if movement is blocked, we should update facing direction for players
    const std::vector<Entity*>& players = entityManager_.getPlayers();
    for (Entity* p : players) {
      if (p) p->setFacingDirection(dir);
    }
    notifyObservers();
    return;
  }

  // Sauvegarder l'état avant le mouvement (pour undo)
  undoManager_.saveState(entityManager_, board_);

  // Exécuter le mouvement (délégué à MoveHandler)
  moveHandler_.executeMove(entityManager_, dir, gameState_.isCtrlPressed());

  // Mettre à jour les entités
  entityManager_.update();

  // Vérifier la condition de victoire
  updateWinCondition();

  // Notifier les observers
  notifyObservers();
}

void GameManager::togglePause() {
  gameState_.togglePause();
  notifyObservers();
}

void GameManager::updateWinCondition() {
  gameState_.checkWinCondition(entityManager_);
}

void GameManager::setCtrlModifier(bool activated) {
  gameState_.setCtrlModifier(activated);
}

std::vector<Entity*> GameManager::getAllEntities() const {
  return entityManager_.getAllEntities();
}

void GameManager::loadLevelAtIndex(std::size_t idx) {
  try {
    levelManager_.loadLevelInto(idx, board_, entityManager_);
    gameState_.setCurrentLevelIndex(idx);
    gameState_.resetForNewLevel();
    undoManager_.clear();
    notifyObservers();
  } catch (...) {
    gameState_.setState(constants::GameState::Quit);
  }
}

void GameManager::loadNextLevel() {
  try {
    // Check if there is a next level
    if (!levelManager_.hasNextLevel()) {
      // No more levels - player won the game!
      gameState_.setState(constants::GameState::Victory);
      notifyObservers();
      return;
    }

    levelManager_.loadNextInto(board_, entityManager_);
    gameState_.setCurrentLevelIndex(levelManager_.getCurrentLevelIndex());
    gameState_.resetForNewLevel();
    undoManager_.clear();
    notifyObservers();
  } catch (...) {
    gameState_.setState(constants::GameState::Quit);
  }
}

bool GameManager::undoLastMove() {
  bool success = undoManager_.undo(entityManager_, board_);
  if (success) {
    notifyObservers();
  }
  return success;
}

// ===== Observer pattern =====
void GameManager::addObserver(IGameObserver* observer) {
  if (observer) {
    observers_.push_back(observer);
  }
}

void GameManager::removeObserver(IGameObserver* observer) {
  observers_.erase(
    std::remove(observers_.begin(), observers_.end(), observer),
    observers_.end()
  );
}

void GameManager::notifyObservers() {
  for (IGameObserver* observer : observers_) {
    if (observer) {
      observer->onGameStateChanged();
    }
  }
}

// ===== DTO pour le rendu =====
GameRenderData GameManager::getRenderData() const {
  GameRenderData data;
  data.boardWidth = board_.getWidth();
  data.boardHeight = board_.getHeight();
  data.isBackgroundEnabled = isBackgroundEnabled_;

  const std::vector<Entity*>& entities = entityManager_.getAllEntities();
  data.entities.reserve(entities.size());

  for (const Entity* entity : entities) {
    if (entity) {
      EntityRenderInfo info;
      info.type = entity->getType();
      info.position = entity->getBoardPosition();
      info.facingDirection = entity->getFacingDirection();
      data.entities.push_back(info);
    }
  }

  return data;
}

}  // namespace model
