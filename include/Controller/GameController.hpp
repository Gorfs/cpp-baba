#ifndef CONTROLLER_GAMECONTROLLER_HPP
#define CONTROLLER_GAMECONTROLLER_HPP

#include "Model/Entity.hpp"
#include "Model/Board.hpp"
#include <vector>

namespace controller
{

  class GameController
  {
  public:
    explicit GameController(model::Board &board)
        : board_(board) {}

    // Set exactly one controlled entity (convenience for single-entity control)
    void setControlledEntity(model::Entity &entity) { clearControlledEntities(); addControlledEntity(entity); }

    // Multi-entity control API
    void setControlledEntities(const std::vector<model::Entity *> &entities);
    void addControlledEntity(model::Entity &entity);
    void clearControlledEntities();

    void onKey(int keyCode);

  private:
    std::vector<model::Entity *> controlled_; // controlled entities (may be empty)
    model::Board &board_;                     // reference to the game board
  };

} // namespace controller

#endif // CONTROLLER_GAMECONTROLLER_HPP
