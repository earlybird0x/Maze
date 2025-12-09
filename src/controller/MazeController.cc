#include "MazeController.h"

#include "../model/maze/maze_generator.h"
#include "../model/maze/maze_solver.h"

namespace s21
{

  MazeController::MazeController(MazeWidget *view,
                                 std::unique_ptr<Maze> &&maze,
                                 QObject *parent)
      : QObject(parent), view_(view), maze_(std::move(maze))
  {
    connect(view_, &MazeWidget::solveButtonClicked,
            [this]()
            { solve(view_->getStart(), view_->getEnd()); });
    connect(view_, &MazeWidget::clearButtonClicked,
            [this]()
            { clearPath(); });
    connect(view_, &MazeWidget::saveButtonClicked,
            [this]()
            { saveToFile(view_->getSaveFilePath()); });
  }

  void MazeController::generate()
  {
    MazeGenerator generator(*maze_);
    generator.generate();
  }

  void MazeController::solve(Point start, Point end)
  {
    MazeSolver solver(*maze_, start, end);
    solver.solve();
    view_->clearPoints();
    view_->update();
  }

  void MazeController::clearPath()
  {
    maze_->clearPath();
    view_->clearPoints();
    view_->update();
  }

  void MazeController::loadFromFile(std::string filename)
  {
    maze_->loadFromFile(filename);
  }

  void MazeController::saveToFile(std::string filename)
  {
    maze_->saveToFile(filename);
  }

} // namespace s21
