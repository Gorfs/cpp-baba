#ifndef MODEL_BOARD_HPP
#define MODEL_BOARD_HPP

#include "Model/Entity.hpp"
#include "Model/Position.hpp"

namespace model {

class Board {
 public:
  Board();

  Board(int width, int height);

  Board(const Board& other);

  Board& operator=(const Board& other);

  ~Board();

  // Rule of Three: non-copyable (owns raw Entity pointers it deletes)
  Board(const Board&) = delete;
  Board& operator=(const Board&) = delete;

  // Rule of Three: non-copyable (owns raw Entity pointers it deletes)
  Board(const Board&) = delete;
  Board& operator=(const Board&) = delete;

  void addEntity(Entity* entity);
  void removeEntity(const Entity* const entity);

  // Get all entities at a specific position
  std::vector<Entity*> getEntitiesAt(const Position& pos) const;

  const std::vector<Entity*>& getAllEntities() const { return entities_; }

  // Check if a position is within the board boundaries
  bool isValidPosition(const Position& pos) const;
  bool isValidPosition(int x, int y) const;

  bool isPositionFree(const Position& target) const;

  bool moveEntity(Entity* entity, constants::Direction dir);

  void update();

  // Clear all entities from the board
  void clear();

  Position calculateNextPosition(Position startingPosition,
                                 constants::Direction direction) const;

 private:
  std::vector<Entity*> entities_;
  bool tryPush(Entity* pusher, constants::Direction dir);

  Position nextPosition(const Position& start, constants::Direction dir) const;
  bool canChainPush(const Position& firstPos, constants::Direction dir) const;
  std::vector<Entity*> collectEntitiesWithComponentAt(const Position& pos,
                                                      constants::PropertyType propertyType) const;
  void moveEntities(const std::vector<Entity*>& group, constants::Direction dir);
};

}  // namespace model

#endif  // MODEL_BOARD_HPP
