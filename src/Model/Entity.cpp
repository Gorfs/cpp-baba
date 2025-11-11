#include "Model/Entity.hpp"

namespace model
{

  void Entity::update()
  {
    // no per-frame model logic by default
  }

  void Entity::move(config::Direction dir)
  {
    int new_x = _board_position.x();
    ;
    int new_y = _board_position.y();

    switch (dir)
    {
    case config::Direction::Left:
      new_x -= 1;
      break;
    case config::Direction::Right:
      new_x += 1;
      break;
    case config::Direction::Up:
      new_y -= 1;
      break;
    case config::Direction::Down:
      new_y += 1;
      break;
    default:
      break;
    }

    // Clamp to grid bounds
    if (new_x >= 0 && new_x < config::BOARD_WIDTH &&
        new_y >= 0 && new_y < config::BOARD_HEIGHT)
    {
      _board_position.set(new_x, new_y);
    }
  }

  bool Entity::addComponent(Component *c)
  {
    if (c == 0)
      return false;
    for (std::vector<Component *>::const_iterator it = components_.begin(); it != components_.end(); ++it)
    {
      if (*it != 0 && (*it)->property() == c->property())
      {
        delete c;
        return false;
      }
    }
    components_.push_back(c);
    return true;
  }

  bool Entity::removeComponent(config::PropertyType p)
  {
    for (std::vector<Component *>::iterator it = components_.begin(); it != components_.end(); ++it)
    {
      if (*it != 0 && (*it)->property() == p)
      {
        delete *it;
        components_.erase(it);
        return true;
      }
    }
    return false;
  }

  const Component *Entity::getComponent(config::PropertyType p) const
  {
    for (std::vector<Component *>::const_iterator it = components_.begin(); it != components_.end(); ++it)
    {
      if (*it != 0 && (*it)->property() == p)
        return *it;
    }
    return 0;
  }

} // namespace model
