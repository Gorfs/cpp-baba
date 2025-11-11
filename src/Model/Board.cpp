#include "Model/Board.hpp"
#include "Model/Components.hpp"

namespace model
{

  Board::Board() {}

  Board::~Board()
  {
    clear();
  }

  void Board::addEntity(Entity *entity)
  {
    if (entity)
    {
      entities_.push_back(entity);
    }
  }

  void Board::removeEntity(Entity *entity)
  {
    for (size_t i = 0; i < entities_.size(); i++)
    {
      if (entities_[i] == entity)
      {
        entities_.erase(entities_.begin() + i);
        return;
      }
    }
  }

  std::vector<Entity *> Board::getEntitiesAt(const Position &pos) const
  {
    return getEntitiesAt(pos.x(), pos.y());
  }

  std::vector<Entity *> Board::getEntitiesAt(int x, int y) const
  {
    std::vector<Entity *> result;

    for (size_t i = 0; i < entities_.size(); i++)
    {
      Entity *e = entities_[i];
      if (e && e->getBoardPosition() == Position(x, y))
      {
        result.push_back(e);
      }
    }

    return result;
  }

  bool Board::isValidPosition(const Position &pos) const
  {
    return isValidPosition(pos.x(), pos.y());
  }

  bool Board::isValidPosition(int x, int y) const
  {
    return x >= 0 && x < config::BOARD_WIDTH &&
           y >= 0 && y < config::BOARD_HEIGHT;
  }

  void Board::update()
  {
    for (size_t i = 0; i < entities_.size(); i++)
    {
      if (entities_[i])
      {
        entities_[i]->update();
      }
    }
  }

  void Board::clear()
  {
    for (size_t i = 0; i < entities_.size(); i++)
    {
      delete entities_[i];
    }
    entities_.clear();
  }

} // namespace model
