#include "MainWindow.h"

namespace s21 {
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      menuWidget_(new MenuWidget(this)),
      ui(new Ui::MainWindow) {
  ui->setupUi(this);

  setCentralWidget(menuWidget_);
}
//   QMenu *menu = menuBar()->addMenu("View");
//   QAction *mazeAction = menu->addAction("Maze");
//   QAction *caveAction = menu->addAction("Cave");

//   connect(mazeAction, &QAction::triggered, this,
//           [this]() { setCentralWidget(mazeWidget_); });
//   connect(caveAction, &QAction::triggered, this,
//           [this]() { setCentralWidget(caveWidget_); });
// }

// void MainWindow::createMaze() {}
// Maze *maze = new Maze(4, 4);

// mazeWidget_ = new MazeWidget(maze, this);
// caveWidget_ = new CaveWidget(this);

// MazeController *controller = new MazeController(mazeWidget_, maze, this);

}  // namespace s21