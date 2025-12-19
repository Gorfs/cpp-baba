#include "Model/systems/InteractionResolver.hpp"
#include "Model/manager/EntityManager.hpp"
#include "Model/store/Entity.hpp"
#include "Utils/Logger.hpp"
#include <algorithm>

namespace model {

void InteractionResolver::resolveInteractions(EntityManager& entityManager) {
  rules::RuleEngine& engine = rules::getGlobalRuleEngine();
  const std::vector<Entity*>& entities = entityManager.getAllEntities();

  for (Entity* e1 : entities) {
    if (!e1) continue;

    std::vector<Entity*> occupants = entityManager.getEntitiesAt(e1->getBoardPosition());
    for (Entity* e2 : occupants) {
      if (!e2 || e1 == e2) continue;
      checkInteractionBetween(e1, e2, entityManager, engine);
    }
  }
}

void InteractionResolver::checkInteractionBetween(Entity* e1,
                                                   Entity* e2,
                                                   EntityManager& entityManager,
                                                   rules::RuleEngine& engine) {
  const std::vector<constants::PropertyType>& props1 = e1->getProperties();
  const std::vector<constants::PropertyType>& props2 = e2->getProperties();

  rules::InteractionContext ctx;
  ctx.posA = e1->getBoardPosition();
  ctx.posB = e2->getBoardPosition();
  ctx.entityManager = &entityManager;

  for (std::size_t i = 0; i < props1.size(); ++i) {
    for (std::size_t j = 0; j < props2.size(); ++j) {
      rules::InteractionResult res = engine.resolve(props1[i], props2[j], ctx);

      if (res == rules::INTERACTION_KILL_FIRST || res == rules::INTERACTION_KILL_BOTH) {
        entityManager.markForDestruction(e1);
      }
      if (res == rules::INTERACTION_KILL_SECOND || res == rules::INTERACTION_KILL_BOTH) {
        entityManager.markForDestruction(e2);
      }
      // Win status is now managed by GameState via GameManager::updateWinCondition()
    }
  }
}

}  // namespace model
