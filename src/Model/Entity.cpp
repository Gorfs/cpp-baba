#include "Model/Entity.hpp"
#include "Utils/Helpers.hpp"

#include <algorithm>

namespace model {
  

void Entity::update() {
  // no per-frame model logic by default
}
bool Entity::addProperty(constants::PropertyType p) {
  if (std::find(properties_.begin(), properties_.end(), p) != properties_.end()) return false;
  properties_.push_back(p);
  return true;
}
bool Entity::removeProperty(constants::PropertyType p) {
  auto it = std::find(properties_.begin(), properties_.end(), p);
  if (it == properties_.end()) return false;
  properties_.erase(it);
  return true;
}

// Property-based logic replacements are inline in header; nothing here.

}  // namespace model
