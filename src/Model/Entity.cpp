#include "Model/Entity.hpp"


namespace model {

void Entity::update() {
    // no per-frame model logic by default
}

std::pair<int, int> Entity::getBoardPosition() const {
    // it's fine to return by value since ints are primitive so they are copied
    return _board_position;
}

void Entity::move(config::Direction dir) {
    switch (dir) {
        case config::Direction::Left:
            _board_position.first -= 1;
            break;
        case config::Direction::Right:
            _board_position.first += 1;
            break;
        case config::Direction::Up:
            _board_position.second -= 1;
            break;
        case config::Direction::Down:
            _board_position.second += 1;
            break;
        default:
            break;
    }
}

void Entity::setBoardPosition(int x, int y) {
    _board_position.first = x;
    _board_position.second = y;
}


bool Entity::addComponent(Component* c) {
    if (c == 0) return false;
    for (std::vector<Component*>::const_iterator it = components_.begin(); it != components_.end(); ++it) {
        if (*it != 0 && (*it)->property() == c->property()) {
            delete c;
            return false;
        }
    }
    components_.push_back(c);
    return true;
}

bool Entity::removeComponent(config::PropertyType p) {
    for (std::vector<Component*>::iterator it = components_.begin(); it != components_.end(); ++it) {
        if (*it != 0 && (*it)->property() == p) {
            delete *it;
            components_.erase(it);
            return true;
        }
    }
    return false;
}

const Component* Entity::getComponent(config::PropertyType p) const {
    for (std::vector<Component*>::const_iterator it = components_.begin(); it != components_.end(); ++it) {
        if (*it != 0 && (*it)->property() == p) return *it;
    }
    return 0;
}


} // namespace model
