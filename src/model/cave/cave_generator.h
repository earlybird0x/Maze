#pragma once

#include "cave.h"

namespace s21
{

  class CaveGenerator
  {
  public:
    explicit CaveGenerator(Cave &cave, int birth_limit, int death_limit,
                           float chance);

    void generate();
    bool doStep();
    void doFirstStep();

  private:
    Cave &cave_;
    Cave::Grid gridCopy_;
    int birth_limit_;
    int death_limit_;
    float chance_;

    void setRandomGrid();
    int countAliveNeighbors(Point point);
  };

} // namespace s21
