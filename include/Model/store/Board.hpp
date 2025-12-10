#ifndef MODEL_BOARD_HPP
#define MODEL_BOARD_HPP

#include "Entity.hpp"
#include "Position.hpp"

namespace model {

/**
 * @class Board
 * @brief Represents the game grid with dimensions and win status.
 *
 * Board provides:
 * - Grid dimensions (width x height)
 * - Boundary validation for positions
 * - Win status tracking (whether level is completed)
 *
 * ## Ownership:
 * - Does NOT own entities (EntityManager handles that).
 * - Lightweight value type suitable for copying.
 *
 * ## Copy Semantics:
 * - Default copy constructor/assignment (compiler-generated).
 * - Shallow copy (only ints and bools).
 * - Safe to copy for undo/snapshot functionality.
 *
 * ## Usage:
 * Typically held by GameManager and passed by reference to EntityManager
 * for bounds checking during movement resolution.
 */
class Board {
 public:
  /**
   * @brief Constructs a board with specified dimensions.
   * @param width Number of columns.
   * @param height Number of rows.
   */
  explicit Board(int width, int height);
  ~Board() = default;

  /**
   * @brief Default copy operations (shallow copy).
   * @note Safe to copy - no dynamic resources.
   */
  Board(const Board& other) = default;
  Board& operator=(const Board& other) = default;

  /**
   * @brief Checks if a position is within board boundaries.
   * @param pos Position to validate.
   * @return true if 0 <= x < width && 0 <= y < height.
   */
  bool isInBounds(const Position& pos) const;

  /**
   * @brief Overload for direct coordinate checking.
   * @param x Column coordinate.
   * @param y Row coordinate.
   * @return true if in bounds.
   */
  bool isInBounds(int x, int y) const;

  /**
   * @brief Returns board width (number of columns).
   */
  int getWidth() const { return width_; }

  /**
   * @brief Returns board height (number of rows).
   */
  int getHeight() const { return height_; }

  /**
   * @brief Updates board dimensions (used during level loading).
   * @param width New width.
   * @param height New height.
   */
  void setDimensions(int width, int height) { width_ = width; height_ = height; }

  /**
   * @brief Returns whether the level win condition is met.
   */
  bool getWinStatus() const { return hasWonLevel_; }

  /**
   * @brief Sets win status (called by GameManager).
   */
  void setWinStatus(bool status) { hasWonLevel_ = status; }

 private:
  int width_;               ///< Number of columns
  int height_;              ///< Number of rows
  bool hasWonLevel_ = false;  ///< Win condition state
};

}  // namespace model

#endif  // MODEL_BOARD_HPP
