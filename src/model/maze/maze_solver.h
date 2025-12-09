#pragma once

#include <vector>

#include "maze.h"

enum Dir
{
  Left,
  Right,
  Up,
  Down,
};

namespace s21
{

  class MazeSolver
  {
  public:
    using Path = Maze::Path;
    using VisitedMatrix = std::vector<std::vector<bool>>;

    MazeSolver(Maze &maze, Point start, Point end);

    void solve();

  private:
    Maze &maze_;
    Point start_;
    Point end_;
    VisitedMatrix visited_;

    void bfs();
    bool inBounds(Point point) const;
    bool isWall(Point point, Dir dir) const;
    bool isVisited(Point point) const;
    void setVisited(Point point);
    Path reconstructPath(std::vector<std::vector<Point>> &parent);
  };

} // namespace s21
