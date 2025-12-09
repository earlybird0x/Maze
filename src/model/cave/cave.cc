#include "cave.h"

#include <fstream>
#include <iostream>

namespace s21
{

  Cave::Cave(int rows, int cols)
      : rows_(rows),
        cols_(cols),
        grid_(rows, std::vector<bool>(cols, false)) {}

  Cave::Cave(std::string filename) { loadFromFile(filename); }

  bool Cave::operator==(const Cave &other) const
  {
    return rows_ == other.rows_ && cols_ == other.cols_ &&
           grid_ == other.grid_;
  }

  void Cave::resize()
  {
    grid_ = std::vector(rows_, std::vector<bool>(cols_, false));
  }

  int Cave::getCols() const { return cols_; }

  int Cave::getRows() const { return rows_; }

  void Cave::setCell(Point p, bool value) { grid_[p.y][p.x] = value; }

  bool Cave::getCell(Point p) const { return grid_[p.y][p.x]; }

  Cave::Grid Cave::getGrid() const { return grid_; }

  void Cave::setGrid(Grid grid) { grid_ = std::move(grid); }

  void Cave::loadFromFile(std::string filename)
  {
    std::ifstream file(filename);
    if (!file.is_open())
    {
      throw std::runtime_error("File does not exist " + filename);
    }

    file >> rows_ >> cols_;
    resize();

    int temp = 0;
    for (int row = 0; row < rows_; ++row)
    {
      for (int col = 0; col < cols_; ++col)
      {
        file >> temp;
        grid_[row][col] = static_cast<bool>(temp);
      }
    }
  }

  void Cave::saveToFile(std::string filename)
  {
    std::ofstream file(filename);

    file << rows_ << " " << cols_ << "\n";

    for (int row = 0; row < rows_; ++row)
    {
      for (int col = 0; col < cols_; ++col)
      {
        file << grid_[row][col] << " ";
      }
      file << "\n";
    }
  }

} // namespace s21
