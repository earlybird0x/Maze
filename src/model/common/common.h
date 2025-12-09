#pragma once

namespace s21
{

  struct Point
  {
    int x;
    int y;

    Point(int x_coord, int y_coord) : x(x_coord), y(y_coord) {}

    bool operator==(const Point &other) const
    {
      return x == other.x && y == other.y;
    }

    bool operator!=(const Point &other) const { return !(*this == other); }
  };

  int getRandomInt(int min, int max);
  bool getRandomBool(float chance);

} // namespace s21
