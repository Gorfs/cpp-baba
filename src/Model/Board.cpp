#include "Model/Board.hpp"

#include <stdexcept>

#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Utils/Helpers.hpp"
#include "Utils/Logger.hpp"
namespace model {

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
Board& Board::operator=(Board other) {
  this->height_ = other.height_;
  this->width_ = other.width_;
  this->entities_.clear();
  for (size_t i = 0; i < other.entities_.size(); i++){
    Entity* entity = other.entities_[i];
    if (entity) {
      this->entities_.push_back(new Entity(*entity));
    }
  }
  return *this;
}

void Board::addEntity(Entity* entity) {
  if (entity) {
    entities_.push_back(entity);
  }
}

void Board::removeEntity(Entity* entity) {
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

bool Board::positionHasEntityType(const Position& pos, constants::PropertyType ptype) const{
  for (Entity* e : getEntitiesAt(pos)) {
    if (e && e->hasProperty(ptype)) return true;
  }
  return false;

}

bool Board::isInBounds(const Position& pos) const {
  return isInBounds(pos.x(), pos.y());
}

bool Board::isInBounds(int x, int y) const {
  return x >= 0 && x < width_ && y >= 0 &&
         y < height_;
}

bool Board::isPositionFree(const Position& target) const {
  if (!isInBounds(target)) return false;
  for (Entity* e : getEntitiesAt(target)) {
    if (e && e->blocksMovement()) return false;
  }
  return true;
}

std::vector<Entity*> Board::collectEntitiesWithComponentAt(const Position& pos, constants::PropertyType propertyType) const {
  std::vector<Entity*> result;
  for (Entity* e : getEntitiesAt(pos)) {
    if (e && e->hasProperty(propertyType)) result.push_back(e);
  }
  return result;
}

bool Board::canChainPush(const Position& firstPos, constants::Direction dir) const {
  Position current = firstPos;
  while (true) {
    auto pushables = collectEntitiesWithComponentAt(current, constants::PropertyType::PUSH);
    if (pushables.empty()) return true;  // end of chain -> space beyond is free
    Position next = utils::calculateNextPosition(current, dir);
    if (!isInBounds(next)) return false;
    // If any STOP (non-player) entity at next position -> cannot push
    for (Entity* e : getEntitiesAt(next)) {
      if (e && e->isPlayerControlled()){
        if (canChainPush(next, dir)) {
          return true;
        } else {
          return false;
        }
      }  
      if (e && e->blocksMovement()  ) return false;
    }
    current = next;
  }
}

void Board::moveEntities(const std::vector<Entity*>& group, constants::Direction dir) {
  if (group.empty()) return;
  Position target = utils::calculateNextPosition(group[0]->getBoardPosition(), dir);
  for (Entity* e : group) {
    if (e) e->setPosition(target);
  }
}

bool Board::tryPush(Entity* pusher, constants::Direction dir) {
  if (!pusher) return false;
  Position target = utils::calculateNextPosition(pusher->getBoardPosition(), dir);
  if (!isInBounds(target)) return false;
  if (collectEntitiesWithComponentAt(target, constants::PropertyType::PUSH).empty()) return true;  // nothing to push
  if (!canChainPush(target, dir)) return false;

  std::vector<std::vector<Entity*>> segments;
  Position currentPosition = target;
  while (true) {
    std::vector<Entity*> segment = collectEntitiesWithComponentAt(currentPosition, constants::PropertyType::PUSH);
    if (segment.empty()) break;
    if (this->positionHasEntityType(currentPosition, constants::PropertyType::YOU)) break;
    segments.push_back(segment);
    currentPosition = utils::calculateNextPosition(currentPosition, dir);
  }
  for (size_t i = 0; i < segments.size() ; i++) {
    moveEntities(segments[i], dir);
  }
  return true;
}

bool Board::moveEntity(Entity* entity, constants::Direction dir) {
  if (!entity) return false;
  Position current = entity->getBoardPosition();
  Position target = utils::calculateNextPosition(current, dir);
  if (!isInBounds(target)) return false;

  auto occupants = getEntitiesAt(target);
  bool requiresPush = false;
  for (Entity* o : occupants) {
    if (o && o->blocksMovement() && !o->isPlayerControlled()) return false;
    if (o && o->isPushable()) requiresPush = true;
  }
  if (requiresPush && !tryPush(entity, dir)) return false;
  entity->setPosition(target);
  return true;
}

void Board::update() {
  for (size_t i = 0; i < entities_.size(); i++) {
    if (entities_[i]) entities_[i]->update();
  }
  resolveInteractions();
}

void Board::clear() {
  for (size_t i = 0; i < entities_.size(); i++) {
    delete entities_[i];
  }
  entities_.clear();
}

void Board::resolveInteractions() {
  // Simple pass: collect deaths then remove
  std::vector<Entity*> toRemove;
  for (Entity* e : entities_) {
    if (!e) continue;
    // Check SINK: if position contains entity with SINK and another entity -> both removed
    bool sinkHere = false;
    bool othersHere = false;
    for (Entity* occupant : getEntitiesAt(e->getBoardPosition())) {
      if (!occupant) continue;
      if (occupant->hasProperty(constants::PropertyType::SINK)) sinkHere = true;
      if (occupant != e) othersHere = true;
    }
    if (sinkHere && othersHere) {
      for (Entity* occupant : getEntitiesAt(e->getBoardPosition())) {
        if (std::find(toRemove.begin(), toRemove.end(), occupant) == toRemove.end()) {
          toRemove.push_back(occupant);
        }
      }
      continue;  // already marked
    }
    // MELT + HOT: if e has MELT and any occupant has HOT -> remove e
    if (e->hasProperty(constants::PropertyType::MELT)) {
      for (Entity* occupant : getEntitiesAt(e->getBoardPosition())) {
        if (occupant != e && occupant->hasProperty(constants::PropertyType::HOT)) {
          toRemove.push_back(e);
          break;
        }
      }
    }
  }
  if (!toRemove.empty()) {
    // Remove entities (by pointer match)
    for (Entity* dead : toRemove) {
      removeEntity(dead);
    }
  }
}

}  // namespace model
