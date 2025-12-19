#ifndef MODEL_GAMERENDERDATA_HPP
#define MODEL_GAMERENDERDATA_HPP

#include <vector>
#include "Model/store/Position.hpp"
#include "Utils/Constants.hpp"

namespace model {

/**
 * @struct EntityRenderInfo
 * @brief Minimal data needed to render an entity
 * Decouples the view from the Entity class
 */
struct EntityRenderInfo {
  constants::EntityType type;
  constants::Direction facingDirection;
  Position position;
};

/**
 * @struct GameRenderData
 * @brief Data Transfer Object (DTO) for rendering
 *
 * This DTO contains only the data needed for rendering,
 * decoupling the View from the Model (MVC principle).
 */
struct GameRenderData {
  std::vector<EntityRenderInfo> entities;
  int boardWidth;
  int boardHeight;
  bool isBackgroundEnabled;
};

}  // namespace model

#endif  // MODEL_GAMERENDERDATA_HPP
