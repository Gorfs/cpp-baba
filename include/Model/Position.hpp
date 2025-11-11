#ifndef MODEL_POSITION_HPP
#define MODEL_POSITION_HPP

namespace model
{

  class Position
  {
  public:
    Position(int x = 0, int y = 0) : x_(x), y_(y) {}

    int x() const { return x_; }
    int y() const { return y_; }

    void setX(int x) { x_ = x; }
    void setY(int y) { y_ = y; }
    void set(int x, int y)
    {
      x_ = x;
      y_ = y;
    }

    // Operator overloads for easy comparison
    bool operator==(const Position &other) const
    {
      return x_ == other.x_ && y_ == other.y_;
    }

    bool operator!=(const Position &other) const
    {
      return !(*this == other);
    }

  private:
    int x_;
    int y_;
  };

}

#endif
