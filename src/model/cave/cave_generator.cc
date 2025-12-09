/**
 * @file cave_generator.cc
 * @brief Implementation of the CaveGenerator class methods for generating cave
 * maps.
 *
 * This file contains the implementation of the @ref s21::CaveGenerator class,
 * which allows generating cave-like structures using cellular automata.
 * The cave grid is updated based on birth and death limits, with an optional
 * random initialization chance for each cell.
 */

#include "cave_generator.h"

#include <iostream>

namespace s21 {

/**
 * @class CaveGenerator
 * @brief Class responsible for generating cave structures in a given Cave grid.
 *
 * CaveGenerator uses cellular automata rules:
 * - Each cell may be "alive" or "dead".
 * - Cells are updated based on the number of alive neighbors and
 *   predefined birth and death limits.
 */
CaveGenerator::CaveGenerator(Cave& cave, int b_limit, int d_limit, float chance)
    : cave_(cave),
      birth_limit_(b_limit),
      death_limit_(d_limit),
      chance_(chance) {}

/**
 * @brief Performs the first step of generation by randomly populating the cave.
 */
void CaveGenerator::doFirstStep() { setRandomGrid(); }

void CaveGenerator::setRandomGrid() {
  for (int i = 0; i < cave_.getRows(); ++i) {
    for (int j = 0; j < cave_.getCols(); ++j) {
      cave_.setCell({j, i}, getRandomBool(chance_));
    }
  }
}

/**
 * @brief Performs one generation step using cellular automata rules.
 *
 * Updates all cells based on the number of alive neighbors and the birth/death
 * limits.
 * @return True if the cave did not change during this step (stable state
 * reached).
 */
bool CaveGenerator::doStep() {
  gridCopy_ = cave_.getGrid();
  for (int i = 0; i < cave_.getRows(); ++i) {
    for (int j = 0; j < cave_.getCols(); ++j) {
      int n = countAliveNeighbors({j, i});
      if (gridCopy_[i][j]) {
        cave_.setCell({j, i}, n >= death_limit_);
      } else {
        cave_.setCell({j, i}, n > birth_limit_);
      }
    }
  }
  return gridCopy_ == cave_.getGrid();
}

int CaveGenerator::countAliveNeighbors(Point p) {
  int count = 0;
  for (int i = -1; i <= 1; ++i) {
    for (int j = -1; j <= 1; ++j) {
      if (!i && !j) continue;
      Point np = {p.x + j, p.y + i};
      if (np.x < 0 || np.x == cave_.getCols() || np.y < 0 ||
          np.y == cave_.getRows()) {
        count++;
      } else {
        count += gridCopy_[np.y][np.x];
      }
    }
  }
  return count;
}

/**
 * @brief Generates the cave completely until a stable state is reached.
 *
 * The grid is first randomly initialized and then repeatedly updated until
 * no changes occur.
 */
void CaveGenerator::generate() {
  setRandomGrid();
  while (!doStep());
}

}  // namespace s21
