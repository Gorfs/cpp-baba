#ifndef MODEL_BOARD_HPP
#define MODEL_BOARD_HPP

#include <vector>
#include "Model/Entity.hpp"
#include "Model/Position.hpp"
#include "Config/Constants.hpp"

namespace model
{

  class Board
  {
  public:
    Board();
    ~Board();

    void addEntity(Entity *entity);
    void removeEntity(Entity *entity);

    // Get all entities at a specific position
    std::vector<Entity *> getEntitiesAt(const Position &pos) const;

    const std::vector<Entity *> &getAllEntities() const { return entities_; }

    // Check if a position is within the board boundaries
    bool isValidPosition(const Position &pos) const;
    bool isValidPosition(int x, int y) const;

    bool canMoveTo(const Position &target) const;

    bool moveEntity(Entity *entity, config::Direction dir);

    void update();

    // Clear all entities from the board
    void clear();

  private:
    std::vector<Entity *> entities_;

    // Recursively attempt to push entities at the target position
    bool tryPush(Entity *pusher, const Position &target, config::Direction dir);
  };

} // namespace model

#endif // MODEL_BOARD_HPP
