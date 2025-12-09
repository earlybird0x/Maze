#pragma once

#include <vector>

#include "maze.h"

namespace s21
{

  class MazeGenerator
  {
  public:
    explicit MazeGenerator(Maze &maze);

    void generate();

  private:
    Maze &maze_;
    std::vector<int> sets_;
    int newSetID = 1;

    void assignSets();
    void mergeSets(int index);
    void updateSets(int row);

    void generateRightWalls(int row);
    void generateBottomWalls(int row);
    void generateLastRow();
  };

} // namespace s21
