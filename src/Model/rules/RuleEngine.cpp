#include "Model/rules/RuleEngine.hpp"

namespace rules {

RuleEngine::RuleEngine() {
  int i, j;
  for (i = 0; i < static_cast<int>(constants::PROPERTY_NONE); ++i) {
    behaviors_[i] = 0;
    for (j = 0; j < static_cast<int>(constants::PROPERTY_NONE); ++j) {
      interactions_[i][j] = INTERACTION_NOTHING;
    }
  }
}

void RuleEngine::registerBehavior(constants::PropertyType type, PropertyBehavior *behavior) {
  int index = static_cast<int>(type);
  if (index >= 0 && index < static_cast<int>(constants::PROPERTY_NONE)) {
    behaviors_[index] = behavior;
  }
}

void RuleEngine::setInteraction(constants::PropertyType a,
                                constants::PropertyType b,
                                InteractionResult result,
                                bool symmetric) {
  int ia = static_cast<int>(a);
  int ib = static_cast<int>(b);
  if (ia >= 0 && ia < static_cast<int>(constants::PROPERTY_NONE) &&
      ib >= 0 && ib < static_cast<int>(constants::PROPERTY_NONE)) {
    interactions_[ia][ib] = result;
    if (symmetric) {
      interactions_[ib][ia] = result;
    }
  }
}

InteractionResult RuleEngine::flip(InteractionResult r) const {
  if (r == INTERACTION_KILL_FIRST) return INTERACTION_KILL_SECOND;
  if (r == INTERACTION_KILL_SECOND) return INTERACTION_KILL_FIRST;
  return r;
}

InteractionResult RuleEngine::resolve(constants::PropertyType a,
                                      constants::PropertyType b,
                                      const InteractionContext &ctx) const {
  int ia = static_cast<int>(a);
  int ib = static_cast<int>(b);

  if (ia >= 0 && ia < static_cast<int>(constants::PROPERTY_NONE)) {
    PropertyBehavior *beh = behaviors_[ia];
    if (beh != 0) {
      bool handledA = false;
      InteractionResult resA = beh->onInteract(a, b, ctx, handledA);
      if (handledA) {
        return resA;
      }
    }
  }

  if (ib >= 0 && ib < static_cast<int>(constants::PROPERTY_NONE)) {
    PropertyBehavior *beh = behaviors_[ib];
    if (beh != 0) {
      bool handledB = false;
      InteractionResult resB = beh->onInteract(b, a, ctx, handledB);
      if (handledB) {
        return flip(resB);
      }
    }
  }

  if (ia >= 0 && ia < static_cast<int>(constants::PROPERTY_NONE) &&
      ib >= 0 && ib < static_cast<int>(constants::PROPERTY_NONE)) {
    return interactions_[ia][ib];
  }

  return INTERACTION_NOTHING;
}

bool RuleEngine::canEnter(constants::PropertyType tileProp,
                          const InteractionContext &ctx) const {
  int index = static_cast<int>(tileProp);
  if (index >= 0 && index < static_cast<int>(constants::PROPERTY_NONE)) {
    PropertyBehavior *beh = behaviors_[index];
    if (beh != 0) {
      return beh->canEnter(ctx);
    }
  }
  return true;
}

} // namespace rules