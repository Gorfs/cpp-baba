#ifndef MODEL_ENTITY_MANAGER_HPP
#define MODEL_ENTITY_MANAGER_HPP

#include <vector>
#include "Model/store/Entity.hpp"
#include "Model/store/Position.hpp"
#include "Model/store/Board.hpp"
#include "Utils/Constants.hpp"

namespace model {

class RuleDetector;
class InteractionResolver;

/**
 * @class EntityManager
 * @brief Central registry and lifecycle manager for all game entities.
 *
 * EntityManager owns all Entity objects in the game world and provides:
 * - Entity lifecycle management (creation, destruction)
 * - Spatial queries (getEntitiesAt, collectEntitiesWithComponentAt)
 * - Movement resolution (moveEntity, moveEntities)
 *
 * ## Refactored Responsibilities:
 * - Rule detection delegated to RuleDetector
 * - Interaction resolution delegated to InteractionResolver
 *
 * ## Ownership Model:
 * - **Owns raw Entity pointers** via std::vector<Entity*>.
 * - Callers pass ownership to EntityManager via addEntity().
 * - EntityManager is responsible for deleting entities (via removeEntity/clear/destructor).
 * - Returned Entity* pointers are **non-owning**; do not delete them externally.
 * - Pointers become invalid after clear(), removeEntity(), or any operation that
 *   may destroy entities (e.g., interaction resolution).
 *
 * ## Copy Semantics (Deep Copy):
 * - Copy constructor performs **deep copy** of all entities.
 * - Required for undo/snapshot functionality.
 * - Each copied entity is a newly allocated object with identical state.
 * - Assignment operator uses copy-and-swap idiom for exception safety.
 *
 * ## Complex Operations:
 * - **update()**: Multi-phase update pipeline:
 *   1. Reset all entity properties to defaults
 *   2. Scan board for rule patterns (via RuleDetector)
 *   3. Apply discovered rules to matching entities
 *   4. Resolve interactions (via InteractionResolver)
 *   5. Remove dead entities
 * - **moveEntity()**: Validates movement, handles push/pull chains, returns false if blocked.
 *
 * ## Performance Notes:
 * - Spatial queries iterate all entities (O(n) per query).
 * - For large entity counts, consider spatial partitioning.
 * - update() is expensive; call only when game state changes.
 *
 * ## Threading:
 * - NOT thread-safe. Serialize all access.
 */
class EntityManager {
public:
    /**
     * @brief Constructs an EntityManager bound to a specific Board.
     * @param board Reference to the game board (for bounds checking).
     *              Must remain valid for the manager's lifetime.
     */
    explicit EntityManager(Board& board);

    /**
     * @brief Destructor. Deletes all owned entities.
     */
    ~EntityManager();

    /**
     * @brief Deep copy constructor. Clones all entities.
     * @param other The EntityManager to copy from.
     * @note Creates new Entity objects with identical state.
     *       Required for undo snapshots.
     */
    EntityManager(const EntityManager& other);

    /**
     * @brief Copy assignment operator (copy-and-swap idiom).
     * @param other Passed by value (triggers copy constructor).
     * @return Reference to this.
     */
    EntityManager& operator=(EntityManager other);

    /**
     * @brief Adds an entity to the manager. Takes ownership.
     * @param entity Pointer to entity (manager will delete it eventually).
     * @note Do not delete the entity externally after calling this.
     */
    void addEntity(Entity* entity);

    /**
     * @brief Removes and deletes the specified entity.
     * @param entity Pointer to the entity to remove.
     * @note Invalidates all external pointers to this entity.
     */
    void removeEntity(Entity* entity);

    /**
     * @brief Deletes all entities and clears internal lists.
     * @note Invalidates all Entity* pointers previously returned.
     */
    void clear();

    /**
     * @brief Runs the full update pipeline (rules + interactions).
     *
     * Execution order:
     * 1. resetAllEntityProperties() - Clear dynamic properties
     * 2. scanAndApplyRules() - Find "X IS Y" patterns, apply properties
     * 3. resolveInteractions() - Process entity collisions (sink, defeat, etc.)
     * 4. removeDeadEntities() - Delete marked entities
     *
     * @note Expensive operation. Call after player moves or rule changes.
     */
    void update();

    /**
     * @brief Updates player list and entity properties (partial update).
     * @note Typically called internally by update().
     */
    void updateEntityProperties();

    // ========== Spatial Queries ==========
    /**
     * @brief Returns all entities at the given position.
     * @param pos The board position to query.
     * @return Vector of non-owning Entity pointers (may be empty).
     * @note Returned pointers valid until next clear/removeEntity/update.
     *       O(n) complexity - iterates all entities.
     */
    std::vector<Entity*> getEntitiesAt(const Position& pos) const;

    /**
     * @brief Checks if any entity at pos has the specified property.
     * @param pos Position to check.
     * @param type Property type (e.g., YOU, WIN, STOP).
     * @return true if at least one entity has the property.
     */
    bool positionHasEntityType(const Position& pos, constants::PropertyType type) const;

    /**
     * @brief Collects all entities at pos that have a specific property.
     * @param pos Position to search.
     * @param type Property type to match.
     * @return Vector of matching entities (non-owning pointers).
     */
    std::vector<Entity*> collectEntitiesWithComponentAt(const Position& pos, constants::PropertyType type) const;

    /**
     * @brief Returns all managed entities.
     * @return Const reference to internal entity vector (non-owning pointers).
     */
    const std::vector<Entity*>& getAllEntities() const { return entities_; }

    /**
     * @brief Returns all entities with the YOU property (player-controlled).
     * @return Const reference to cached player list.
     * @note Updated automatically by updateEntityProperties().
     */
    const std::vector<Entity*>& getPlayers() const { return players_; }

    // ========== Movement ==========
    /**
     * @brief Checks if a position is within board boundaries.
     * @param pos Position to validate.
     * @return true if in bounds.
     */
    bool isInBounds(const Position& pos) const;

    /**
     * @brief Attempts to move an entity in the specified direction.
     * @param entity Entity to move.
     * @param dir Direction of movement.
     * @return true if move succeeded, false if blocked.
     *
     * Movement resolution:
     * 1. Calculate target position
     * 2. Check bounds
     * 3. Consult RuleEngine.canEnter() for blocking properties (STOP, LOCK)
     * 4. Handle PUSH entities (may recursively push chains)
     * 5. Update entity position if successful
     *
     * @note Does NOT resolve lethal interactions (SINK, HOT, DEFEAT).
     *       Those are handled later by resolveInteractions().
     */
    bool moveEntity(Entity* entity, constants::Direction dir);

    /**
     * @brief Moves a group of entities simultaneously (for PULL mechanic).
     * @param group Vector of entities to move.
     * @param dir Direction to move all entities.
     * @note Assumes movement is valid; no blocking check.
     */
    void moveEntities(const std::vector<Entity*>& group, constants::Direction dir);

    /**
     * @brief Access to the associated game board.
     * @return Non-const reference to the board.
     */
    Board &getBoard() { return board_; }

    /**
     * @brief Marks an entity for destruction at end of update cycle.
     * @param e Entity to destroy (will be deleted during removeDeadEntities).
     * @note Used by InteractionResolver.
     */
    void markForDestruction(Entity* e);

    /**
     * @brief Deletes all entities in entitiesToDestroy_ list.
     * @note Called internally by update() and by InteractionResolver.
     */
    void removeDeadEntities();

private:
    Board& board_;                            ///< Non-owning reference to game board
    std::vector<Entity*> entities_;           ///< All entities (owned pointers)
    std::vector<Entity*> players_;            ///< Cached list of YOU entities
    std::vector<Entity*> entitiesToDestroy_;  ///< Entities marked for deletion

    /**
     * @brief Clears all dynamic properties from entities.
     * @note Preserves entity types, only resets properties like YOU, WIN, PUSH.
     */
    void resetAllEntityProperties();
};

} // namespace model

#endif // MODEL_ENTITY_MANAGER_HPP
