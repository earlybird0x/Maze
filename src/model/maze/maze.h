#pragma once

#include <string>
#include <vector>

#include "../common/common.h"

namespace s21
{

  class Maze
  {
  public:
    struct Walls
    {
      bool right = false;
      bool bottom = false;

      bool operator==(const Walls &other) const
      {
        return right == other.right && bottom == other.bottom;
      }
    };

    using Path = std::vector<Point>;
    using WallMatrix = std::vector<std::vector<Walls>>;

    Maze();
    Maze(int rows, int cols);
    explicit Maze(const std::string &filename);

    bool operator==(const Maze &other) const;

    void loadFromFile(const std::string &filename);
    void saveToFile(const std::string &filename);

    const Path &getPath() const;
    int getRows() const;
    int getCols() const;

    void setPath(Path &&path);
    void clearPath();
    void setRightWall(Point point, bool value);
    void setBottomWall(Point point, bool value);

    bool isRightWall(Point point) const;
    bool isBottomWall(Point point) const;
    bool isLeftWall(Point point) const;
    bool isTopWall(Point point) const;
    bool isPathContains(Point point) const;

  private:
    int rows_ = 0;
    int cols_ = 0;
    Path path_;
    WallMatrix wallMatrix_;

    void resize();
  };

} // namespace s21
