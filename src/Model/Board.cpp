#include "Model/Board.hpp"

#include <stdexcept>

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
  void Board::addEntity(Entity * entity) {
    if (!entity) {
      throw std::runtime_error("adding null to entities_");
    }
    entities_.push_back(entity);
  }

  void Board::removeEntity(const Entity* const entity) {
    void Board::removeEntity(const Entity* const entity) {
      for (size_t i = 0; i < entities_.size(); i++) {
        if (entities_[i] == entity) {
          delete entities_[i];
          entities_.erase(entities_.begin() + i);
        }
      }
    }

    std::vector<Entity*> Board::getEntitiesAt(const Position& pos) const {
      std::vector<Entity*> result;

      for (size_t i = 0; i < entities_.size(); i++) {
        Entity* e = entities_[i];
        Entity* e = entities_[i];
        if (e && e->getBoardPosition() == pos) {
          result.push_back(e);
        }
      }
      return result;
    }

    bool Board::isValidPosition(const Position& pos) const {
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
          const Entity* entity = entitiesAtTarget[i];
          if (entity && entity->getComponent(constants::PropertyType::STOP)) {
            return false;
          }
        }

        return true;
      }

      Position Board::calculateNextPosition(Position startingPosition, constants::Direction direction) const {
        Position nextPos = startingPosition;
        switch (direction) {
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
        return nextPos;
      }

      Position Board::nextPosition(const Position& start, constants::Direction dir) const {
        return calculateNextPosition(start, dir);
      }

      std::vector<Entity*> Board::collectEntitiesWithComponentAt(const Position& pos, constants::PropertyType propertyType) const {
        std::vector<Entity*> result;
        for (Entity* e : getEntitiesAt(pos)) {
          if (e && e->getComponent(propertyType)) {
            result.push_back(e);
          }
        }
        return result;
      }

      bool Board::canChainPush(const Position& firstPos, constants::Direction dir) const {
        Position current = firstPos;
        while (true) {
          std::vector<Entity*> pushables = collectEntitiesWithComponentAt(current, constants::PropertyType::PUSH);
          if (pushables.empty()) return true;
          Position next = nextPosition(current, dir);
          if (!isValidPosition(next)) return false;
          std::vector<Entity*> stopsNext = collectEntitiesWithComponentAt(next, constants::PropertyType::STOP);
          if (!stopsNext.empty()) return false;
          current = next;
        }
      }

      void Board::moveEntities(const std::vector<Entity*>& group, constants::Direction dir) {
        for (Entity* e : group) {
          if (e) e->move(dir);
        }
      }

      bool Board::tryPush(Entity * pusher, constants::Direction dir) {
        if (!pusher) return false;
        Position target = nextPosition(pusher->getBoardPosition(), dir);
        if (!isValidPosition(target)) return false;

        std::vector<Entity*> pushables = collectEntitiesWithComponentAt(target, constants::PropertyType::PUSH);
        if (pushables.empty()) return true;

        if (!canChainPush(target, dir)) return false;

        std::vector<std::vector<Entity*>> chainSegments;
        Position current = target;
        while (true) {
          std::vector<Entity*> segment = collectEntitiesWithComponentAt(current, constants::PropertyType::PUSH);
          if (segment.empty()) break;
          chainSegments.push_back(segment);
          current = nextPosition(current, dir);
        }
        for (std::vector<Entity*> it : chainSegments) {
          moveEntities(it, dir);
        }
        return true;
      }

      bool Board::moveEntity(Entity * entity, constants::Direction dir) {
        if (!entity)
          return false;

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
            if (!tryPush(entity, dir)) return false;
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
