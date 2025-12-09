#include "maze_solver.h"

#include <algorithm>
#include <queue>

namespace s21
{

  struct DirStep
  {
    Dir dir;
    int dx;
    int dy;
  };

  static const DirStep kDirections[] = {
      {Left, -1, 0},
      {Right, 1, 0},
      {Up, 0, -1},
      {Down, 0, 1},
  };

  MazeSolver::MazeSolver(Maze &maze, Point start, Point end)
      : maze_(maze),
        start_(start),
        end_(end),
        visited_(maze.getRows(), std::vector<bool>(maze.getCols(), false)) {}

  void MazeSolver::solve()
  {
    if (start_.x < 0 || start_.x > 50 || start_.y < 0 || start_.y > 50)
    {
      return;
    }
    bfs();
  }

  bool MazeSolver::isWall(Point point, Dir dir) const
  {
    switch (dir)
    {
    case Right:
      return maze_.isRightWall(point);
    case Down:
      return maze_.isBottomWall(point);
    case Left:
      return maze_.isLeftWall(point);
    case Up:
      return maze_.isTopWall(point);
    }
    return false;
  }

  bool MazeSolver::isVisited(Point point) const
  {
    return visited_[point.y][point.x];
  }

  void MazeSolver::setVisited(Point point)
  {
    visited_[point.y][point.x] = true;
  }

  bool MazeSolver::inBounds(Point point) const
  {
    return point.x >= 0 && point.x < maze_.getCols() && point.y >= 0 &&
           point.y < maze_.getRows();
  }

  MazeSolver::Path MazeSolver::reconstructPath(
      std::vector<std::vector<Point>> &parent)
  {
    Path path;
    Point point = end_;

    while (point.x >= 0 && point.y >= 0)
    {
      path.emplace_back(point);
      point = parent[point.y][point.x];
    }

    std::reverse(path.begin(), path.end());
    return path;
  }

  void MazeSolver::bfs()
  {
    if (start_.x < 0 || start_.x > 50 || end_.x < 0 || end_.x > 50 ||
        start_.y < 0 || start_.y > 50 || end_.y < 0 || end_.y > 50)
    {
      return;
    }

    std::queue<Point> queue;
    queue.emplace(start_);

    std::vector<std::vector<Point>> parent(
        maze_.getRows(), std::vector<Point>(maze_.getCols(), {-1, -1}));

    while (!queue.empty())
    {
      Point point = queue.front();
      queue.pop();
      setVisited(point);

      if (point == end_)
      {
        Path path = reconstructPath(parent);
        maze_.setPath(std::move(path));
        return;
      }

      for (const auto &step : kDirections)
      {
        Point next{point.x + step.dx, point.y + step.dy};
        if (inBounds(next) && !isWall(point, step.dir) && !isVisited(next))
        {
          queue.emplace(next);
          parent[next.y][next.x] = point;
        }
      }
    }
  }

} // namespace s21
