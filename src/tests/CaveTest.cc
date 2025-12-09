#include <gtest/gtest.h>

#include "../model/cave/cave.h"
#include "../model/cave/cave_generator.h"

using namespace s21;

TEST(Cave, Constructor1) {
  int rows = 5, cols = 20;
  Cave cave(rows, cols);
  EXPECT_EQ(rows, cave.getRows());
  EXPECT_EQ(cols, cave.getCols());
}

TEST(Cave, Constructor2) {
  Cave cave(std::string("txts/test/c.txt"));
  EXPECT_EQ(4, cave.getRows());
  EXPECT_EQ(4, cave.getCols());
  Cave::Grid grid = {{1, 0, 1, 0}, {0, 0, 1, 0}, {1, 0, 0, 0}, {1, 1, 1, 1}};
  EXPECT_TRUE(cave.getGrid() == grid);
}

TEST(Cave, Generator) {
  Cave cave(8, 8);
  CaveGenerator generator(&cave, 5, 3, 0.5f);
  generator.generate();
  cave.saveToFile("txts/test/saved.txt");
  Cave c("txts/test/saved.txt");
  EXPECT_TRUE(cave == c);
}