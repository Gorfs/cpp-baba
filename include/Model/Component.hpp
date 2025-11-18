#ifndef MODEL_COMPONENT_HPP
#define MODEL_COMPONENT_HPP

#include "Utils/Constants.hpp"

namespace model {

class Entity;  // forward declaration

class Component {
 public:
  virtual ~Component() {}

  // identifier (e.g. YOU, PUSH, MELT)
  constants::PropertyType property() const { return _prop; }

  // Decide if movement by (dx,dy) is allowed. Default: allow.
  virtual bool canMove(Entity& owner, int dx, int dy) {
    (void)owner;
    (void)dx;
    (void)dy;
    return true;
  }

  // Resolve overlap (two entities on same tile). Default: no removal.
  virtual bool shouldDieOnSuperpose(Entity& a, Entity& b) {
    (void)a;
    (void)b;
    return false;
  }

 protected:
  explicit Component(constants::PropertyType p) : _prop(p) {}

 private:
  constants::PropertyType _prop;
};

}  // namespace model

#endif  // MODEL_COMPONENT_HPP
