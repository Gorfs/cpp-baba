#ifndef MODEL_BOARD_HPP
#define MODEL_BOARD_HPP

#include "Model/Entity.hpp"
#include "Model/Position.hpp"

namespace model {

class Board {
 public:
  Board();
  explicit Board(int width, int height);
  ~Board();

  // Constructeur de copie et opérateur d'affectation (nécessaires pour LevelLoader)
  Board(const Board& other);
  Board& operator=(const Board& other);

  void addEntity(Entity* entity);
  void removeEntity(const Entity* const entity);

  std::vector<Entity*> getEntitiesAt(const Position& pos) const;
  const std::vector<Entity*>& getAllEntities() const { return entities_; }

  bool isValidPosition(const Position& pos) const;
  bool isValidPosition(int x, int y) const;
  bool canMoveTo(const Position& target) const;

  bool moveEntity(Entity* entity, constants::Direction dir);
  bool tryPush(Entity* pusher, constants::Direction dir);

  void update();
  void clear();

  int getWidth() const { return width_; }
  int getHeight() const { return height_; }

 private:
  int width_;
  int height_;
  std::vector<Entity*> entities_;

  Position calculateNextPosition(Position startingPosition,
                                 constants::Direction direction) const;
  Position nextPosition(const Position& start, constants::Direction dir) const;
  std::vector<Entity*> collectEntitiesWithComponentAt(
      const Position& pos, constants::PropertyType propertyType) const;
  bool canChainPush(const Position& firstPos, constants::Direction dir) const;
  void moveEntities(const std::vector<Entity*>& group,
                    constants::Direction dir);
};

}  // namespace model

#endif  // MODEL_BOARD_HPP
