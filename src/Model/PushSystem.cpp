#include "Model/PushSystem.hpp"

#include "Utils/Helpers.hpp"

namespace model {

bool PushSystem::tryPush(Board& board, Entity* pusher, constants::Direction dir) {
  if (!pusher) return false;
  Position target = utils::calculateNextPosition(pusher->getBoardPosition(), dir);
  if (!board.isInBounds(target)) return false;
  
  if (board.collectEntitiesWithComponentAt(target, constants::PropertyType::PUSH).empty()) return true;  // nothing to push
  
  if (!canChainPush(board, target, dir)) return false;

  std::vector<std::vector<Entity*>> segments;
  Position currentPosition = target;
  while (true) {
    std::vector<Entity*> segment = board.collectEntitiesWithComponentAt(currentPosition, constants::PropertyType::PUSH);
    if (segment.empty()) break;
    if (board.positionHasEntityType(currentPosition, constants::PropertyType::YOU)) break;
    segments.push_back(segment);
    currentPosition = utils::calculateNextPosition(currentPosition, dir);
  }
  for (size_t i = 0; i < segments.size() ; i++) {
    board.moveEntities(segments[i], dir);
  }
  return true;
}

bool PushSystem::canChainPush(const Board& board, const Position& firstPos, constants::Direction dir) {
  Position current = firstPos;
  while (true) {
    auto pushables = board.collectEntitiesWithComponentAt(current, constants::PropertyType::PUSH);
    if (pushables.empty()) return true;  // end of chain -> space beyond is free
    Position next = utils::calculateNextPosition(current, dir);
    if (!board.isInBounds(next)) return false;
    // If any STOP (non-player) entity at next position -> cannot push
    for (Entity* e : board.getEntitiesAt(next)) {
      if (e && e->isPlayerControlled()){
        return canChainPush(board, next, dir);
      }  
      if (e && e->blocksMovement()) return false;
    }
    current = next;
  }
}

}  // namespace model
