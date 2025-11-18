#include "Model/Components.hpp"

#include "Model/Entity.hpp"

namespace model {

bool MeltComponent::shouldDieOnSuperpose(Entity& owner, Entity& other) {
  // Si l'autre entité a HOT, le propriétaire (MELT) est retiré
  if (other.getComponent(constants::PropertyType::HOT)) {
    return true;
  }
  return false;
}

bool SinkComponent::shouldDieOnSuperpose(Entity& owner, Entity& other) {
  // SINK fait disparaître tout ce qui marche dessus
  // Les deux entités doivent être supprimées
  (void)owner;
  (void)other;
  return true;
}

}  // namespace model
