#include "Model/Board.hpp"

#include <stdexcept>

#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Model/PushSystem.hpp"
#include "Utils/Constants.hpp"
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
Board& Board::operator=(const Board& other) {
  if (this == &other) return *this;  // self-assignment check
  this->height_ = other.height_;
  this->width_ = other.width_;
  try {
    this->entities_.clear();
    for (size_t i = 0; i < other.entities_.size(); i++) {
      Entity* entity = other.entities_[i];
      if (entity) {
        this->entities_.push_back(new Entity(*entity));
      }
    }
    return *this;

  } catch (std::bad_alloc&) {
    this->clear();
    throw std::runtime_error("Board assignment failed due to memory allocation error.");
    throw;
  } catch (...) {
    this->clear();
    throw std::runtime_error("Board assignment failed");
  }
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

bool Board::positionHasEntityType(const Position& pos, constants::PropertyType ptype) const {
  for (Entity* e : getEntitiesAt(pos)) {
    if (e && e->hasProperty(ptype)) return true;
  }
  return false;
}

std::vector<Entity*> Board::collectEntitiesWithComponentAt(const Position& pos, constants::PropertyType propertyType) const {
  std::vector<Entity*> result;
  for (Entity* e : getEntitiesAt(pos)) {
    if (e && e->hasProperty(propertyType)) result.push_back(e);
  }
  return result;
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

bool Board::moveEntity(Entity* entity, constants::Direction dir) {
  if (!entity) return false;
  Position current = entity->getBoardPosition();
  Position target = utils::calculateNextPosition(current, dir);
  if (!isInBounds(target)) return false;

  std::vector<Entity*> occupants = getEntitiesAt(target);
  bool requiresPush = false;
  for (Entity* o : occupants) {
    if (o && o->blocksMovement() && !o->isPlayerControlled()) return false;
    if (o && o->isPushable()) requiresPush = true;
  }
  if (requiresPush && !PushSystem::tryPush(*this, entity, dir)) return false;
  entity->setPosition(target);
  return true;
}

void Board::moveEntities(const std::vector<Entity*>& group, constants::Direction dir) {
  if (group.empty()) return;
  Position target = utils::calculateNextPosition(group[0]->getBoardPosition(), dir);
  for (Entity* e : group) {
    if (e) this->moveEntity(e, dir);
  }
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
  updateEntities();
  removeDeadEntities();
}

void Board::updateEntities() {
  for (Entity* e1 : entities_) {
    if (!e1) continue;

    std::vector<Entity*> occupants = getEntitiesAt(e1->getBoardPosition());
    for (Entity* e2 : occupants) {
      if (!e2 || e1 == e2) continue;
      checkInteractionBetween(e1, e2);
    }
  }
}

// TODO: etendre pour les unlock des portes dans le futur
void Board::checkInteractionBetween(Entity* e1, Entity* e2) {
  for (constants::PropertyType p1 : e1->getProperties()) {
    for (constants::PropertyType p2 : e2->getProperties()) {
      utils::InteractionResult res = utils::determineInteraction(p1, p2);

      if (res == utils::InteractionResult::KILL_FIRST || res == utils::InteractionResult::KILL_BOTH) {
        markForDestruction(e1);
      }
      if (res == utils::InteractionResult::KILL_SECOND || res == utils::InteractionResult::KILL_BOTH) {
        markForDestruction(e2);
      }
    }
  }
}

bool Board::youOnWin() const {
  for (Entity* e : entities_) {
    if (e && e->hasProperty(constants::PropertyType::YOU)) {
      Position pos = e->getBoardPosition();
      if (positionHasEntityType(pos, constants::PropertyType::WIN)) {
        return true;
      }
    }
  }
  return false;
}

void Board::markForDestruction(Entity* e) {
  if (std::find(entitiesToDestroy_.begin(), entitiesToDestroy_.end(), e) == entitiesToDestroy_.end()) {
    entitiesToDestroy_.push_back(e);
  }
}

void Board::removeDeadEntities() {
  for (Entity* e : entitiesToDestroy_) {
    removeEntity(e);
  }
  entitiesToDestroy_.clear();
}

}  // namespace model
