#ifndef MODEL_ENTITY_HPP
#define MODEL_ENTITY_HPP

#include <vector>
#include <algorithm>

#include "Model/Position.hpp"
#include "Utils/Constants.hpp"

namespace model {

/**
 * @class Entity
 * @brief Represents a game entity located on the board.
 *
 * The Entity class defines a basic object that exists on the game board.
 * Each entity has a position, a type, and may hold several components
 * that define its behavior or properties (ECS-like architecture).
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
      : _board_position(x, y), type_(type) {}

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

 private:
  /**
   * @brief The position of the entity on the game board.
   */
  Position _board_position;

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
