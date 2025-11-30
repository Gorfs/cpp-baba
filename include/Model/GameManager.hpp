#ifndef MODEL_GAME_MANAGER_HPP
#define MODEL_GAME_MANAGER_HPP

#include "Model/Board.hpp"
#include "Model/GameState.hpp"

namespace model {

/**
 * @class GameManager
 * @brief Orchestrates the game update cycle.
 *
 * GameManager is responsible for coordinating updates between
 * Board, EntityManager, and RuleManager. It acts as the central
 * orchestrator for the game loop, keeping these components decoupled.
 */
class GameManager {
public:
    GameManager(Board& board, GameState& gameState);

    /**
     * @brief Orchestrates the full update cycle.
     *
     * This method coordinates:
     * 1. Rule scanning and property application (via RuleManager)
     * 2. Entity updates
     * 3. Interaction resolution
     * 4. Win condition checking
     */
    void update();

private:
    Board& board_;
    GameState& gameState_;

    /**
     * @brief Checks if any player is on a WIN tile.
     */
    void updateWinCondition();
};

} // namespace model

#endif // MODEL_GAME_MANAGER_HPP
