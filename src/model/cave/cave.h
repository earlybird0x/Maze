#pragma once

#include <string>
#include <vector>

#include "../common/common.h"

namespace s21
{

  class Cave
  {
  public:
    using Grid = std::vector<std::vector<bool>>;

    Cave(int rows, int cols);
    explicit Cave(std::string filename);

    bool operator==(const Cave &other) const;

    void saveToFile(std::string filename);
    void loadFromFile(std::string filename);

    int getCols() const;
    int getRows() const;
    bool getCell(Point point) const;
    Grid getGrid() const;

    void setCell(Point point, bool value);
    void setGrid(Grid grid);

  private:
    int rows_ = 0;
    int cols_ = 0;
    Grid grid_;

    void resize();
  };

} // namespace s21
