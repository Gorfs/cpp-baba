#ifndef MODEL_BOARD_HPP
#define MODEL_BOARD_HPP

#include "Model/Entity.hpp"
#include "Model/Position.hpp"

namespace model {

class Board {
 public:
  explicit Board();
  explicit Board(int width, int height);
  ~Board();

  // Constructeur de copie et opérateur d'affectation (nécessaires pour LevelLoader)
  Board(const Board& other);
  Board& operator=(const Board& other);

  void addEntity(Entity* entity);
  void removeEntity(Entity* entity);

  std::vector<Entity*> getEntitiesAt(const Position& pos) const;
  const std::vector<Entity*>& getAllEntities() const { return entities_; }

  bool positionHasEntityType(const Position& pos, constants::PropertyType ptype) const;
  std::vector<Entity*> collectEntitiesWithComponentAt(const Position& pos, constants::PropertyType propertyType) const;
  // Check if a position is within the board boundaries
  bool isInBounds(const Position& pos) const;
  bool isInBounds(int x, int y) const;

  bool moveEntity(Entity* entity, constants::Direction dir);
  void moveEntities(const std::vector<Entity*>& group, constants::Direction dir);

  void update();
  void clear();

  int getWidth() const { return width_; }
  int getHeight() const { return height_; }

  bool youOnWin() const;

 private:
  int width_;
  int height_;
  std::vector<Entity*> entities_;
  std::vector<Entity*> entitiesToDestroy_;

  bool isPositionFree(const Position& target) const;

  // Interaction helpers
  void checkInteractionBetween(Entity* e1, Entity* e2);
  void removeDeadEntities();
  void updateEntities();
  void markForDestruction(Entity* e);

  void resolveInteractions();
};

}  // namespace model

#endif  // MODEL_BOARD_HPP
