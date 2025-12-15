#include "Model/manager/UndoManager.hpp"

namespace model {

void UndoManager::saveState(const EntityManager& em, const Board& board) {
  GameSnapshot snapshot;
  snapshot.boardWidth = board.getWidth();
  snapshot.boardHeight = board.getHeight();

  // Capturer toutes les entités
  const std::vector<Entity*>& allEntities = em.getAllEntities();
  snapshot.entities.reserve(allEntities.size());  // Évite les réallocations

  for (Entity* e : allEntities) {
    if (!e) continue;

    GameSnapshot::EntityData data;
    data.type = e->getType();
    data.position = e->getBoardPosition();
    data.properties = e->getProperties();

    snapshot.entities.push_back(data);
  }

  history_.push_back(snapshot);

  // Limiter la taille de l'historique
  if (history_.size() > maxHistory_) {
    history_.erase(history_.begin());
  }
}

bool UndoManager::undo(EntityManager& em, Board& board) {
  if (history_.empty()) return false;

  GameSnapshot snapshot = history_.back();
  history_.pop_back();

  // Restaurer le board
  board.setDimensions(snapshot.boardWidth, snapshot.boardHeight);

  // Recréer toutes les entités avec exception safety
  em.clear();

  try {
    for (const GameSnapshot::EntityData& data : snapshot.entities) {
      Entity* e = new Entity(data.position.x(), data.position.y(), data.type);
      for (constants::PropertyType prop : data.properties) {
        e->addProperty(prop);
      }
      em.addEntity(e);
    }
  } catch (...) {
    // En cas d'exception, nettoyer et rethrow
    em.clear();
    throw;
  }

  em.update();
  return true;
}

}  // namespace model
