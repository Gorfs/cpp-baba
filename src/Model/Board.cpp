#include "Model/Board.hpp"

#include <iostream>
#include <stdexcept>

#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Model/PushSystem.hpp"
#include "Utils/Constants.hpp"
#include "Utils/Helpers.hpp"
#include "Utils/Logger.hpp"
namespace model {

Board::Board(int width, int height) : width_(width), height_(height) {}

Board::~Board() { entityManager_.clear(); }

Board::Board(const Board& other)
    : width_(other.width_),
      height_(other.height_),
      entityManager_(other.entityManager_) {}

Board& Board::operator=(const Board& other) {
  this->height_ = other.height_;
  this->width_ = other.width_;
  this->entityManager_ = other.entityManager_;
  return *this;
}

// surchage classic
bool Board::isInBounds(const Position& pos) const {
  return isInBounds(pos.x(), pos.y());
}

bool Board::isInBounds(int x, int y) const {
  return x >= 0 && x < width_ && y >= 0 && y < height_;
}

bool Board::isPositionFree(const Position& target) const {
  if (!isInBounds(target)) return false;
  for (Entity* e : entityManager_.getEntitiesAt(target)) {
    if (e && e->blocksMovement()) return false;
  }
  return true;
}

bool Board::moveEntity(Entity* entity, constants::Direction dir) {
  if (!entity) return false;
  Position current = entity->getBoardPosition();
  Position target = utils::calculateNextPosition(current, dir);
  if (!isInBounds(target)) return false;

  std::vector<Entity*> occupants = entityManager_.getEntitiesAt(target);
  bool requiresPush = false;
  for (Entity* o : occupants) {
    if (o && o->blocksMovement() && !o->isPlayerControlled()) return false;
    if (o && o->isPushable()) requiresPush = true;
  }
  if (requiresPush && !PushSystem::tryPush(*this, entity, dir)) return false;
  entity->setPosition(target);
  return true;
}

void Board::moveEntities(const std::vector<Entity*>& group,
                         constants::Direction dir) {
  if (group.empty()) return;
  for (Entity* e : group) {
    // on check si l'entite peut bouger la
    Position current = e->getBoardPosition();
    Position target = utils::calculateNextPosition(current, dir);
    if (!isInBounds(target)) return;
  }
  for (Entity* e : group) {
    if (e) this->moveEntity(e, dir);
  }
}

void Board::update() {
  entityManager_.updateEntityProperties();
  for (Entity* player : entityManager_.getPlayers()) {
    if (!player) continue;
    Position pos = player->getBoardPosition();
    std::vector<Entity*> occupants = entityManager_.getEntitiesAt(pos);
    for (Entity* e : occupants) {
      if (e && e->hasProperty(constants::PropertyType::WIN)) {
        hasWonLevel = true;
      }
    }
  }
}
}  // namespace model