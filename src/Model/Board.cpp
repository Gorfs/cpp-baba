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
    std::vector<Entity *> result;

    for (size_t i = 0; i < entities_.size(); i++)
    {
      Entity *e = entities_[i];
      if (e && e->getBoardPosition() == pos)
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

  bool Board::canMoveTo(const Position &target) const
  {
    if (!isValidPosition(target))
    {
      return false;
    }

    std::vector<Entity *> entitiesAtTarget = getEntitiesAt(target);

    for (size_t i = 0; i < entitiesAtTarget.size(); i++)
    {
      Entity *entity = entitiesAtTarget[i];
      if (entity && entity->getComponent(config::PropertyType::STOP))
      {
        return false;
      }
    }

    return true;
  }

  bool Board::moveEntity(Entity *entity, config::Direction dir)
  {
    if (!entity)
    {
      return false;
    }

    Position current = entity->getBoardPosition();
    Position target = current;

    switch (dir)
    {
    case config::Direction::Left:
      target.setX(current.x() - 1);
      break;
    case config::Direction::Right:
      target.setX(current.x() + 1);
      break;
    case config::Direction::Up:
      target.setY(current.y() - 1);
      break;
    case config::Direction::Down:
      target.setY(current.y() + 1);
      break;
    }

    if (!canMoveTo(target))
    {
      return false;
    }

    entity->move(dir);
    return true;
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

}
