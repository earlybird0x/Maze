#pragma once

#include <QPushButton>
#include <QWidget>
#include <string>

#include "../../model/maze/maze.h"

namespace s21 {

class MazeWidget : public QWidget {
  Q_OBJECT
 public:
  explicit MazeWidget(const Maze &maze, QWidget *parent = nullptr);

  void paintEvent(QPaintEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  Point getStart();
  Point getEnd();
  void clearPoints();
  std::string getSaveFilePath();
  void setSize();

 signals:
  void saveButtonClicked();
  void solveButtonClicked();
  void clearButtonClicked();

 private:
  const Maze &maze_;
  int w_, h_;
  Point start_ = {-1, -1}, end_ = {-1, -1};

  QPushButton *solveButton;
  QPushButton *saveButton;
  QPushButton *clearButton;

  void paintPath();
  void paintPoints();
  void paintMaze();

  void setUI();
};
}  // namespace s21