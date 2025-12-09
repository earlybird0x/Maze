#pragma once

#include <QObject>
#include <memory>

#include "../model/maze/maze.h"
#include "../view/MazeWidget/MazeWidget.h"

namespace s21
{

  class MazeController : public QObject
  {
    Q_OBJECT

  public:
    MazeController(MazeWidget *view, std::unique_ptr<Maze> &&maze,
                   QObject *parent);

    void generate();
    void solve(Point start, Point end);
    void loadFromFile(std::string filename);
    void saveToFile(std::string filename);
    void clearPath();

  private:
    std::unique_ptr<Maze> maze_;
    MazeWidget *view_;
  };

} // namespace s21
