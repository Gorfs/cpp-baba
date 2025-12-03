#ifndef MODEL_BOARD_HPP
#define MODEL_BOARD_HPP

#include "Model/Entity.hpp"
#include "Model/Position.hpp"

namespace model {

class Board {
 public:
  explicit Board(int width, int height);
  ~Board() = default;

  // Constructeur de copie et opérateur d'affectation (nécessaires pour
  // LevelLoader)
  Board(const Board& other) = default;
  Board& operator=(const Board& other) = default;

  // Check if a position is within the board boundaries
  bool isInBounds(const Position& pos) const;
  bool isInBounds(int x, int y) const;

  int getWidth() const { return width_; }
  int getHeight() const { return height_; }

  void setDimensions(int width, int height) {
    width_ = width;
    height_ = height;
  }

  bool getWinStatus() const { return hasWonLevel_; }
  void setWinStatus(bool status) { hasWonLevel_ = status; }

 private:
  int width_;
  int height_;
  bool hasWonLevel_ = false;
};

}  // namespace model

#endif  // MODEL_BOARD_HPP
