#include "Model/Board.hpp"

#include "Model/Components.hpp"
#include "Model/Entity.hpp"
#include "Model/Position.hpp"

namespace model {

Board::Board()
    : width_(constants::BOARD_WIDTH), height_(constants::BOARD_HEIGHT) {}

Board::Board(int width, int height) : width_(width), height_(height) {}

Board::~Board() { clear(); }

// redifinition du constructeur de copie car on a des pointeurs et dans le
// level loader on fait des copies d'objets
Board::Board(const Board& other)
    : width_(other.width_), height_(other.height_) {
  for (size_t i = 0; i < other.entities_.size(); i++) {
    Entity* entity = other.entities_[i];
    if (entity) {
      entities_.push_back(new Entity(*entity));
    }
  }
}

// redifinition de l'opérateur d'affectation car on a des pointeurs et dans le
// level loader on fait des copies d'objets
Board& Board::operator=(const Board& other) {
  if (this != &other) {
    clear();
    width_ = other.width_;
    height_ = other.height_;
    for (size_t i = 0; i < other.entities_.size(); i++) {
      Entity* entity = other.entities_[i];
      if (entity) {
        entities_.push_back(new Entity(*entity));
      } else {
        entities_.push_back(nullptr);
      }
    }
  }
  return *this;
}

void Board::addEntity(Entity* entity) {
  if (entity) {
    entities_.push_back(entity);
  }
}

void Board::removeEntity(const Entity* const entity) {
  for (size_t i = 0; i < entities_.size(); i++) {
    if (entities_[i] == entity) {
      delete entities_[i];
      entities_.erase(entities_.begin() + i);
      return;
    }
  }
}

std::vector<Entity*> Board::getEntitiesAt(const Position& pos) const {
  std::vector<Entity*> result;

  for (size_t i = 0; i < entities_.size(); i++) {
    Entity* e = entities_[i];
    if (e && e->getBoardPosition() == pos) {
      result.push_back(e);
    }
  }

  return result;
}

bool Board::isValidPosition(const Position& pos) const {
  return isValidPosition(pos.x(), pos.y());
}

bool Board::isValidPosition(int x, int y) const {
  return x >= 0 && x < constants::BOARD_WIDTH && y >= 0 &&
         y < constants::BOARD_HEIGHT;
}

bool Board::canMoveTo(const Position& target) const {
  if (!isValidPosition(target)) {
    return false;
  }

  std::vector<Entity*> entitiesAtTarget = getEntitiesAt(target);

  for (size_t i = 0; i < entitiesAtTarget.size(); i++) {
    const Entity* entity = entitiesAtTarget[i];
    if (entity && entity->getComponent(constants::PropertyType::STOP)) {
      return false;
    }
  }

  return true;
}

bool Board::tryPush(Entity* pusher, const Position& pushPos,
                    constants::Direction dir) {
  // Find all pushable entities at the target position
  std::vector<Entity*> toPush = getEntitiesAt(pushPos);
  std::vector<Entity*> pushableEntities;

  for (size_t i = 0; i < toPush.size(); i++) {
    if (toPush[i]->getComponent(constants::PropertyType::PUSH)) {
      pushableEntities.push_back(toPush[i]);
    }
  }

  // If no pushable entities, movement is allowed
  if (pushableEntities.empty()) return true;

  // Calculate the next position in the push direction
  Position nextPos = pushPos;
  switch (dir) {
    case constants::Direction::Left:
      nextPos.setX(nextPos.x() - 1);
      break;
    case constants::Direction::Right:
      nextPos.setX(nextPos.x() + 1);
      break;
    case constants::Direction::Up:
      nextPos.setY(nextPos.y() - 1);
      break;
    case constants::Direction::Down:
      nextPos.setY(nextPos.y() + 1);
      break;
  }

  if (!isValidPosition(nextPos)) return false;

  // Check if the next position is free for pushing
  std::vector<Entity*> entitiesAtNext = getEntitiesAt(nextPos);

  for (size_t i = 0; i < entitiesAtNext.size(); i++) {
    const Entity* obstacle = entitiesAtNext[i];

    if (obstacle->getComponent(constants::PropertyType::STOP)) return false;

    if (obstacle->getComponent(constants::PropertyType::PUSH)) {
      // Recursion pour pouvoir push plusieurs entités en chaîne
      if (!tryPush(pushableEntities[0], nextPos, dir)) return false;
    }
  }

  // Move all pushable entities
  for (size_t i = 0; i < pushableEntities.size(); i++) {
    pushableEntities[i]->move(dir);
  }

  return true;
}

bool Board::moveEntity(Entity* entity, constants::Direction dir) {
  if (!entity) return false;

  Position current = entity->getBoardPosition();
  Position target = current;

  switch (dir) {
    case constants::Direction::Left:
      target.setX(target.x() - 1);
      break;
    case constants::Direction::Right:
      target.setX(target.x() + 1);
      break;
    case constants::Direction::Up:
      target.setY(target.y() - 1);
      break;
    case constants::Direction::Down:
      target.setY(target.y() + 1);
      break;
  }

  if (!isValidPosition(target)) return false;

  std::vector<Entity*> entitiesAtTarget = getEntitiesAt(target);

  for (size_t i = 0; i < entitiesAtTarget.size(); i++) {
    const Entity* obstacle = entitiesAtTarget[i];

    if (obstacle->getComponent(constants::PropertyType::STOP)) return false;

    if (obstacle->getComponent(constants::PropertyType::PUSH)) {
      if (!tryPush(entity, target, dir)) return false;
    }
  }

  entity->move(dir);
  return true;
}

void Board::update() {
  for (size_t i = 0; i < entities_.size(); i++) {
    if (entities_[i]) {
      entities_[i]->update();
    }
  }
}

void Board::clear() {
  for (size_t i = 0; i < entities_.size(); i++) {
    delete entities_[i];
  }
  entities_.clear();
}

}  // namespace model
