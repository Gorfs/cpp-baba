#ifndef MODEL_ENTITY_HPP
#define MODEL_ENTITY_HPP
#include <vector>
#include "Config/Constants.hpp"
#include "Model/Component.hpp"
#include "Model/Position.hpp"

namespace model
{

  class Entity
  {
  public:
    Entity(int x = 0, int y = 0, config::EntityType type = config::EntityType::WALL)
        : _board_position(x, y), type(type) {}
    virtual ~Entity() {}

    virtual void update();

    const Position &getBoardPosition() const { return _board_position; }

    void move(config::Direction dir);

    bool addComponent(Component *c);
    bool removeComponent(config::PropertyType p);
    const Component *getComponent(config::PropertyType p) const;
    const std::vector<Component *> &components() const { return components_; }

  private:
    Position _board_position;
    const config::EntityType type;
    std::vector<Component *> components_;
    void setBoardPosition(int x, int y) { _board_position.set(x, y); }
  };

} // namespace model

#endif // MODEL_ENTITY_HPP
