// simple entity class
#ifndef MODEL_ENTITY_HPP
#define MODEL_ENTITY_HPP
#include <utility>
#include <vector>
#include "Config/Constants.hpp"
#include "Model/Component.hpp"

namespace model {

    // abstract base class for entities
class Entity {
public:
    Entity(int x = 0, int y = 0, config::EntityType type = config::EntityType::WALL) : _board_position{x, y}, type{type} {}
    virtual ~Entity() {}
    // run all attached components once per frame
    virtual void update();

    // return a copy of board position
    std::pair<int, int> getBoardPosition() const;

    // mutate position (board-space)
    void move(config::Direction dir);
    // component management (Entity owns Component*)
    bool addComponent(Component* c);           // takes ownership
    bool removeComponent(config::PropertyType p);
    const Component* getComponent(config::PropertyType p) const;
    const std::vector<Component*>& components() const { return components_; }

    
private:
    // position on the game board in ints (UI will handle animation)
    std::pair<int, int> _board_position;
    const config::EntityType type;
    std::vector<Component*> components_;
    void setBoardPosition(int x, int y);
};

} // namespace model

#endif // MODEL_ENTITY_HPP
