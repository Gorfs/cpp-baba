#ifndef MODEL_BOARD_HPP
#define MODEL_BOARD_HPP

#include "Model/Entity.hpp"
#include "Model/EntityManager.hpp"
#include "Model/Position.hpp"

namespace model {

class Board {
 public:
  explicit Board();
  explicit Board(int width, int height);
  ~Board();

  // Constructeur de copie et opérateur d'affectation (nécessaires pour
  // LevelLoader)
  Board(const Board& other);
  Board& operator=(const Board& other);

  EntityManager& getEntityManager() { return entityManager_; }
  const EntityManager& getEntityManager() const { return entityManager_; }

  // Check if a position is within the board boundaries
  bool isInBounds(const Position& pos) const;
  bool isInBounds(int x, int y) const;
  bool hasWonLevel = false;

  bool moveEntity(Entity* entity, constants::Direction dir);
  void moveEntities(const std::vector<Entity*>& group,
                    constants::Direction dir);

  int getWidth() const { return width_; }
  int getHeight() const { return height_; }
  
  void update();


 private:
  int width_;
  int height_;
  EntityManager entityManager_;

  bool isPositionFree(const Position& target) const;
};

}  // namespace model

#endif  // MODEL_BOARD_HPP
