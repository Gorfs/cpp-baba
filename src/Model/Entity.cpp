#include "Model/Entity.hpp"

#include <algorithm>

#include "Utils/Helpers.hpp"

namespace model {

void Entity::update() {
  // no per-frame model logic by default
}
bool Entity::addProperty(constants::PropertyType p) {
  if(this->hasProperty(p)) return false;
  properties_.push_back(p);
  return true;
}

bool Entity::removeProperty(constants::PropertyType p) {
  for(size_t i = 0; i < properties_.size(); i++) {
    if (properties_[i] == p) {
      properties_.erase(properties_.begin() + i);
      return true;
    }
  }
  return false;
}

void Entity::handleSuperposition(Entity* other) {
  if (!other) return;
  for(constants::PropertyType prop : properties_) {
    
  }
}

// Property-based logic replacements are inline in header; nothing here.

}  // namespace model
