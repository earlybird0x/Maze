#include "maze.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace s21
{

  Maze::Maze() {}

  Maze::Maze(int rows, int cols) : rows_(rows), cols_(cols) { resize(); }

  Maze::Maze(const std::string &filename) { loadFromFile(filename); }

  bool Maze::operator==(const Maze &other) const
  {
    return rows_ == other.rows_ && cols_ == other.cols_ &&
           path_ == other.path_ && wallMatrix_ == other.wallMatrix_;
  }

  void Maze::resize()
  {
    wallMatrix_.resize(rows_);
    for (auto &row : wallMatrix_)
    {
      row.resize(cols_);
    }
  }

  bool Maze::isRightWall(Point point) const
  {
    if (point.x - 1 == cols_)
      return true;
    return wallMatrix_[point.y][point.x].right;
  }

  bool Maze::isBottomWall(Point point) const
  {
    if (point.y - 1 == rows_)
      return true;
    return wallMatrix_[point.y][point.x].bottom;
  }

  bool Maze::isLeftWall(Point point) const
  {
    if (point.x >= cols_ || point.y >= rows_)
      return false;
    if (!point.x)
      return true;
    return wallMatrix_[point.y][point.x - 1].right;
  }

  bool Maze::isTopWall(Point point) const
  {
    if (point.x >= cols_ || point.y >= rows_)
      return false;
    if (!point.y)
      return true;
    return wallMatrix_[point.y - 1][point.x].bottom;
  }

  void Maze::setPath(Path &&path)
  {
    clearPath();
    path_ = std::move(path);
  }

  const Maze::Path &Maze::getPath() const { return path_; }

  void Maze::clearPath() { path_.clear(); }

  int Maze::getRows() const { return rows_; }

  int Maze::getCols() const { return cols_; }

  void Maze::setRightWall(Point point, bool value)
  {
    wallMatrix_[point.y][point.x].right = value;
  }

  void Maze::setBottomWall(Point point, bool value)
  {
    wallMatrix_[point.y][point.x].bottom = value;
  }

  void Maze::saveToFile(const std::string &filename)
  {
    std::ofstream file(filename);

    file << rows_ << " " << cols_ << "\n";

    for (int row = 0; row < rows_; ++row)
    {
      for (int col = 0; col < cols_; ++col)
      {
        file << wallMatrix_[row][col].right << " ";
      }
      file << "\n";
    }

    file << "\n";

    for (int row = 0; row < rows_; ++row)
    {
      for (int col = 0; col < cols_; ++col)
      {
        file << wallMatrix_[row][col].bottom << " ";
      }
      file << "\n";
    }

    file << "\n";
  }

  void Maze::loadFromFile(const std::string &filename)
  {
    std::ifstream file(filename);

    if (!file.is_open())
    {
      throw std::runtime_error("File " + filename + " does not exist");
    }

    file >> rows_ >> cols_;
    resize();

    for (int row = 0; row < rows_; ++row)
    {
      for (int col = 0; col < cols_; ++col)
      {
        if (!(file >> wallMatrix_[row][col].right))
        {
          throw std::runtime_error("Data load error");
        }
      }
    }

    for (int row = 0; row < rows_; ++row)
    {
      for (int col = 0; col < cols_; ++col)
      {
        if (!(file >> wallMatrix_[row][col].bottom))
        {
          throw std::runtime_error("Data load error");
        }
      }
    }
  }

  bool Maze::isPathContains(Point point) const
  {
    for (const auto &pathPoint : path_)
    {
      if (point == pathPoint)
      {
        return true;
      }
    }
    return false;
  }

} // namespace s21
