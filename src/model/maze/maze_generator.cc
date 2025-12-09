#include "maze_generator.h"

#include <unordered_map>

#include "../common/common.h"

namespace s21
{

  MazeGenerator::MazeGenerator(Maze &maze) : maze_(maze) {}

  void MazeGenerator::assignSets()
  {
    for (int col = 0; col < maze_.getCols(); ++col)
    {
      if (!sets_[col])
      {
        sets_[col] = newSetID++;
      }
    }
  }

  void MazeGenerator::mergeSets(int index)
  {
    int from = sets_[index];
    int to = sets_[index + 1];

    for (size_t i = 0; i < sets_.size(); ++i)
    {
      if (sets_[i] == from)
      {
        sets_[i] = to;
      }
    }
  }

  void MazeGenerator::generateRightWalls(int row)
  {
    int cols = maze_.getCols();

    for (int col = 0; col < cols - 1; ++col)
    {
      if (getRandomBool(0.5f) || sets_[col] == sets_[col + 1])
      {
        maze_.setRightWall({col, row}, true);
      }
      else
      {
        mergeSets(col);
      }
    }

    maze_.setRightWall({cols - 1, row}, true);
  }

  void MazeGenerator::generateBottomWalls(int row)
  {
    int cols = maze_.getCols();

    std::unordered_map<int, std::vector<int>> groups;
    for (int col = 0; col < cols; ++col)
    {
      groups[sets_[col]].push_back(col);
    }

    for (auto &group : groups)
    {
      auto &cells = group.second;

      int mustGoDown =
          cells[getRandomInt(0, static_cast<int>(cells.size()) - 1)];

      for (int col : cells)
      {
        if (col == mustGoDown || !getRandomBool(0.5f))
        {
          maze_.setBottomWall({col, row}, false);
        }
        else
        {
          maze_.setBottomWall({col, row}, true);
        }
      }
    }
  }

  void MazeGenerator::generateLastRow()
  {
    int cols = maze_.getCols();
    int lastRow = maze_.getRows() - 1;

    for (int col = 0; col < cols - 1; ++col)
    {
      if (sets_[col] != sets_[col + 1])
      {
        maze_.setRightWall({col, lastRow}, false);
        mergeSets(col);
      }
      else
      {
        maze_.setRightWall({col, lastRow}, true);
      }
    }

    maze_.setRightWall({cols - 1, lastRow}, true);

    for (int col = 0; col < cols; ++col)
    {
      maze_.setBottomWall({col, lastRow}, true);
    }
  }

  void MazeGenerator::generate()
  {
    sets_.assign(maze_.getCols(), 0);

    for (int row = 0; row < maze_.getRows() - 1; ++row)
    {
      assignSets();
      generateRightWalls(row);
      generateBottomWalls(row);
      updateSets(row);
    }

    assignSets();
    generateLastRow();
  }

  void MazeGenerator::updateSets(int row)
  {
    for (size_t i = 0; i < sets_.size(); ++i)
    {
      if (maze_.isBottomWall({static_cast<int>(i), row}))
      {
        sets_[i] = 0;
      }
    }
  }

} // namespace s21
