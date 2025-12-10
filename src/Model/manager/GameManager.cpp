#include "../../../include/Model/manager/GameManager.hpp"

#include <algorithm>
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
  notifyObservers();  // Notify observers after state change
}

void GameManager::togglePause() {
  gameState_.togglePause();
  notifyObservers();  // Notify on pause/unpause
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
    notifyObservers();  // Notify on level load
  } catch (...) {
    gameState_.setState(constants::GameState::Quit);
  }
}

void GameManager::loadNextLevel() {
  try {
    levelManager_.loadNextInto(board_, entityManager_);
    currentLevelIndex_ = levelManager_.getCurrentLevelIndex();
    notifyObservers();  // Notify on next level
  } catch (...) {
    gameState_.setState(constants::GameState::Quit);
  }

  undoManager_.clear();
}

bool GameManager::undoLastMove() {
  bool success = undoManager_.undo(entityManager_, board_);
  if (success) {
    notifyObservers();  // Notify on undo
  }
  return success;
}

// Observer pattern implementation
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

// DTO for rendering
GameRenderData GameManager::getRenderData() const {
  GameRenderData data;
  data.boardWidth = board_.getWidth();
  data.boardHeight = board_.getHeight();
  
  const std::vector<Entity*>& entities = entityManager_.getAllEntities();
  data.entities.reserve(entities.size());
  
  for (const Entity* entity : entities) {
    if (entity) {
      EntityRenderInfo info;
      info.type = entity->getType();
      info.position = entity->getBoardPosition();
      data.entities.push_back(info);
    }
  }
  
  return data;
}

}  // namespace model
