#include <gtest/gtest.h>

#include "../model/maze/maze.h"
#include "../model/maze/maze_generator.h"
#include "../model/maze/maze_solver.h"

using namespace s21;

TEST(Maze, Constructor) {
  int rows = 5, cols = 20;
  Maze maze(rows, cols);
  EXPECT_EQ(rows, maze.getRows());
  EXPECT_EQ(cols, maze.getCols());
}

TEST(Maze, Constructor2) {
  Maze maze(std::string("txts/test/a.txt"));

  EXPECT_EQ(4, maze.getRows());
  EXPECT_EQ(4, maze.getCols());

  Maze::WallMatrix walls = {{{0, 1}, {0, 0}, {0, 1}, {1, 0}},
                            {{1, 0}, {0, 0}, {1, 1}, {1, 0}},
                            {{0, 1}, {1, 1}, {0, 0}, {1, 1}},
                            {{0, 1}, {0, 1}, {0, 1}, {1, 1}}};
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      EXPECT_EQ(walls[i][j].right, maze.isRightWall({j, i}));
      EXPECT_EQ(walls[i][j].bottom, maze.isBottomWall({j, i}));
      // std::cout << maze.isRightWall({i, j}) << " " << maze.isBottomWall({i,
      // j}) << std::endl;
    }
    // std::cout << std::endl;
  }
}

TEST(Maze, Generator) {
  Maze maze(8, 8);
  MazeGenerator generator(&maze);
  generator.generate();
  maze.saveToFile("txts/test/saved.txt");
  Maze m("txts/test/saved.txt");
  EXPECT_TRUE(maze == m);
}

TEST(Maze, Solver) {
  Maze maze("txts/test/a.txt");
  MazeSolver solver(&maze, {0, 0}, {3, 3});
  solver.solve();
  Maze::Path path = {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {3, 1},
                     {3, 2}, {2, 2}, {2, 3}, {3, 3}};
  const Maze::Path p = maze.getPath();
  EXPECT_EQ(path, p);
}