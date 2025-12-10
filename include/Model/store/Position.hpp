#ifndef MODEL_POSITION_HPP
#define MODEL_POSITION_HPP

namespace model {

/**
 * @class Position
 * @brief Immutable-style 2D grid coordinate.
 *
 * Position represents a tile location on the board using integer coordinates.
 * Origin (0, 0) is typically top-left corner.
 *
 * ## Design:
 * - Value semantics (safe to copy, pass by value)
 * - Small size (2 ints = 8 bytes on 64-bit)
 * - Provides equality operators for spatial queries
 *
 * ## Coordinate System:
 * - X axis: horizontal (left to right)
 * - Y axis: vertical (top to bottom)
 * - Example: Position(3, 5) = column 3, row 5
 *
 * ## Usage:
 * @code
 * Position pos(5, 10);
 * pos.setX(pos.x() + 1);  // Move right
 * if (pos == Position(6, 10)) { ... }
 * @endcode
 */
class Position {
 public:
  /**
   * @brief Constructs a position with given coordinates.
   * @param x Column index (default 0).
   * @param y Row index (default 0).
   */
  explicit Position(int x = 0, int y = 0) : x_(x), y_(y) {}

  /** @brief Returns X coordinate (column). */
  int x() const { return x_; }

  /** @brief Returns Y coordinate (row). */
  int y() const { return y_; }

  /** @brief Sets X coordinate. */
  void setX(int x) { x_ = x; }

  /** @brief Sets Y coordinate. */
  void setY(int y) { y_ = y; }

  /**
   * @brief Sets both coordinates simultaneously.
   * @param x New column.
   * @param y New row.
   */
  void set(int x, int y) {
    x_ = x;
    y_ = y;
  }

  /**
   * @brief Equality comparison.
   * @return true if both x and y match.
   */
  bool operator==(const Position& other) const {
    return x_ == other.x_ && y_ == other.y_;
  }

  /**
   * @brief Assignment operator (explicit for clarity).
   * @note Default would work; provided for documentation.
   */
  Position& operator=(const Position& other) {
    if (this != &other) {
      x_ = other.x_;
      y_ = other.y_;
    }
    return *this;
  }

  /**
   * @brief Inequality comparison.
   */
  bool operator!=(const Position& other) const { return !(*this == other); }

 private:
  int x_;  ///< Column coordinate
  int y_;  ///< Row coordinate
};

}  // namespace model

#endif
