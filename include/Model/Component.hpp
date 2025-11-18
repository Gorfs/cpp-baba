#ifndef MODEL_COMPONENT_HPP
#define MODEL_COMPONENT_HPP

#include "Utils/Constants.hpp"

namespace model {

class Entity;  // forward declaration

class Component {
 public:
  explicit Component(constants::PropertyType p) : property_(p) {}
  virtual ~Component() {}

  constants::PropertyType property() const { return property_; }

  // Méthodes virtuelles pures - chaque composant DOIT les implémenter
  virtual bool canMove(Entity& owner, int dx, int dy) = 0;
  virtual bool shouldDieOnSuperpose(Entity& owner, Entity& other) = 0;

 private:
  constants::PropertyType property_;
};

}  // namespace model

#endif  // MODEL_COMPONENT_HPP
