#include "Model/Components.hpp"

#include "Model/Entity.hpp"

namespace model {

bool MeltComponent::shouldDieOnSuperpose(Entity& owner, Entity& other) {
  (void)owner;
  // Si l'autre entité a HOT, le propriétaire (MELT) meurt
  return other.getComponent(constants::PropertyType::HOT) != nullptr;
}

bool SinkComponent::shouldDieOnSuperpose(Entity& owner, Entity& other) {
  (void)owner;
  (void)other;
  // SINK fait disparaître tout (retourne true)
  return true;
}

}  // namespace model
