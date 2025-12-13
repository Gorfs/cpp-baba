#ifndef MODEL_ENTITY_HPP
#define MODEL_ENTITY_HPP

#include <vector>
#include <algorithm>

#include "Position.hpp"
#include "Utils/Constants.hpp"

namespace model {

/**
 * @class Entity
 * @brief Represents a game entity with position, type, and dynamic properties.
 *
 * Entity is the core game object implementing an Entity-Component-System (ECS)
 * inspired design. Each entity has:
 * - A fixed **type** (BABA, WALL, ROCK, TEXT_BABA, etc.)
 * - A **position** on the board
 * - A dynamic list of **properties** (YOU, WIN, PUSH, STOP, etc.)
 *
 * ## Property System:
 * Properties are assigned dynamically based on game rules (e.g., "BABA IS YOU"
 * gives all BABA entities the YOU property). Properties determine behavior:
 * - YOU: Player-controllable
 * - WIN: Causes win when overlapped by YOU entity
 * - PUSH/PULL: Movement mechanics
 * - STOP: Blocks movement
 * - SINK/HOT/MELT/DEFEAT: Interaction behaviors
 *
 * ## Ownership:
 * - Owned by EntityManager as raw pointer (Entity*).
 * - Callers should not delete Entity objects directly.
 *
 * ## Copy Semantics:
 * - No copy constructor/assignment defined (uses default).
 * - Shallow copy of properties vector (fine for undo snapshots).
 * - Position copied by value.
 *
 * ## Memory:
 * - Lightweight: position (2 ints) + type (1 byte) + properties vector.
 * - Properties vector typically has 0-3 elements.
 *
 * ## Usage Example:
 * @code
 * Entity* baba = new Entity(2, 7, constants::EntityType::BABA);
 * baba->addProperty(constants::PropertyType::YOU);
 * baba->addProperty(constants::PropertyType::PUSH);
 * if (baba->hasProperty(constants::PropertyType::YOU)) {
 *   // Move player
 * }
 * @endcode
 */
class Entity {
 public:
  /**
   * @brief Constructs an Entity at a given position with a specified type.
   *
   * @param x X coordinate on the board (default: 0)
   * @param y Y coordinate on the board (default: 0)
   * @param type Entity type (default: config::EntityType::WALL)
   */
  explicit Entity(int x = 0, int y = 0,
                  constants::EntityType type = constants::EntityType::BABA)
      : _board_position(x, y), type_(type), _facing_direction(constants::Direction::Right) {}

  /**
   * @brief Virtual destructor.
   *
   * Ensures proper cleanup of derived classes.
   */
  virtual ~Entity() {}

  // on a besoin des deux car copie dans board je crois et vu qu'on a des
  // pointeurs
  Entity(const Entity& other) : _board_position(other._board_position), type_(other.type_), properties_(other.properties_) {}
  Entity& operator=(const Entity& other) {
    if (this != &other) {
      _board_position = other._board_position;
      type_ = other.type_;
      properties_ = other.properties_;
    }
    return *this;
  }

  bool operator==(const Entity& other) const {
    return (_board_position == other._board_position) && (type_ == other.type_);
  }

  bool operator!=(const Entity& other) const {
    return !(*this == other);
  }

  /**
   * @brief Updates the entity state.
   *
   * This method can be overridden by derived classes to define
   * specific behavior or logic during the game update cycle.
   */
  virtual void update();

  /**
   * @brief Returns the entity's type.
   *
   * @return The EntityType of the entity.
   */
  constants::EntityType getType() const { return type_; }

  /**
   * @brief Returns the entity's current board position.
   *
   * @return Constant reference to the Position object.
   */
  const Position& getBoardPosition() const { return _board_position; }

  /**
   * @brief Sets the entity's current board position.
   * @param pos The new position to set.
   * @return void
   */
  void setPosition(const Position& pos) { _board_position = pos; }


  bool addProperty(constants::PropertyType p);
  bool removeProperty(constants::PropertyType p);
  const std::vector<constants::PropertyType>& getProperties() const { return properties_; }
  void resetProperties();

  constants::EntityType getRepresentedEntityType() const;
  constants::PropertyType getRepresentedPropertyType() const;

  // Helper queries derived from components
  bool hasProperty(constants::PropertyType p) const { return std::find(properties_.begin(), properties_.end(), p) != properties_.end(); }
  constants::EntityType getEntityType() const { return type_; }
  void setEntityType(constants::EntityType type);
  constants::Direction getFacingDirection() const ;
  void setFacingDirection(constants::Direction dir) ;

 private:
  /**
   * @brief The position of the entity on the game board.
   */
  Position _board_position;
  constants::Direction _facing_direction;

  /**
   * @brief The type of the entity (e.g., WALL, PLAYER, ITEM...).
   */
  constants::EntityType type_;

  /**
   * @brief The list of components associated with this entity.
   */
  std::vector<constants::PropertyType> properties_;
};

}  // namespace model

#endif  // MODEL_ENTITY_HPP
