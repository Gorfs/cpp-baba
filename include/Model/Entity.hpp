#ifndef MODEL_ENTITY_HPP
#define MODEL_ENTITY_HPP

#include <vector>
#include "Config/Constants.hpp"
#include "Model/Component.hpp"
#include "Model/Position.hpp"

namespace model
{

  /**
   * @class Entity
   * @brief Represents a game entity located on the board.
   *
   * The Entity class defines a basic object that exists on the game board.
   * Each entity has a position, a type, and may hold several components
   * that define its behavior or properties (ECS-like architecture).
   */
  class Entity
  {
  public:
    /**
     * @brief Constructs an Entity at a given position with a specified type.
     *
     * @param x X coordinate on the board (default: 0)
     * @param y Y coordinate on the board (default: 0)
     * @param type Entity type (default: config::EntityType::WALL)
     */
    Entity(int x = 0, int y = 0, config::EntityType type = config::EntityType::BABA)
        : _board_position(x, y), type(type) {}

    // TODO : gérer la copie

    /**
     * @brief Virtual destructor.
     *
     * Ensures proper cleanup of derived classes.
     */
    virtual ~Entity() {}

    /**
     * @brief Updates the entity state.
     *
     * This method can be overridden by derived classes to define
     * specific behavior or logic during the game update cycle.
     */
    virtual void update();

    /**
     * @brief Returns the entity's current board position.
     *
     * @return Constant reference to the Position object.
     */
    const Position &getBoardPosition() const { return _board_position; }

    /**
     * @brief Moves the entity in a given direction.
     *
     * This modifies the internal position based on the provided direction.
     *
     * @param dir Direction in which to move the entity.
     */
    void move(config::Direction dir);

    /**
     * @brief Adds a component to the entity.
     *
     * @param c Pointer to the component to add.
     * @return True if the component was successfully added, false otherwise.
     */
    bool addComponent(Component *c);

    /**
     * @brief Removes a component of the specified property type.
     *
     * @param p The property type of the component to remove.
     * @return True if a component was removed, false if none matched.
     */
    bool removeComponent(config::PropertyType p);

    /**
     * @brief Retrieves a specific component by its property type.
     *
     * @param p The property type to search for.
     * @return Pointer to the component if found, nullptr otherwise.
     */
    const Component *getComponent(config::PropertyType p) const;

    /**
     * @brief Returns all components attached to the entity.
     *
     * @return Constant reference to the list of component pointers.
     */
    const std::vector<Component *> &components() const { return components_; }

  // Expose entity type for rendering/logic
  config::EntityType getType() const { return type; }

  private:
    /**
     * @brief The position of the entity on the game board.
     */
    Position _board_position;

    /**
     * @brief The type of the entity (e.g., WALL, PLAYER, ITEM...).
     */
    const config::EntityType type;

    /**
     * @brief The list of components associated with this entity.
     */
    std::vector<Component *> components_;

    /**
     * @brief Sets the entity’s position on the board.
     *
     * Used internally by move() and related operations.
     *
     * @param x New X coordinate.
     * @param y New Y coordinate.
     */
    void setBoardPosition(int x, int y) { _board_position.set(x, y); }
  };

} // namespace model

#endif // MODEL_ENTITY_HPP
