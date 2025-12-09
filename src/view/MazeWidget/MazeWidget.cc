#include "MazeWidget.h"

#include <QDebug>
#include <QFileDialog>
#include <QMouseEvent>
#include <QPainter>

#define CELL_SIZE 20
#define WALL_SIZE 2

namespace s21 {
MazeWidget::MazeWidget(const Maze &maze, QWidget *parent)
    : QWidget(parent), maze_(maze) {
  setUI();
  connect(solveButton, &QPushButton::clicked, this,
          &MazeWidget::solveButtonClicked);
  connect(clearButton, &QPushButton::clicked, this,
          &MazeWidget::clearButtonClicked);
  connect(saveButton, &QPushButton::clicked, this,
          &MazeWidget::saveButtonClicked);
  setSize();
  update();
}

void MazeWidget::setUI() {
  saveButton = new QPushButton(this);
  solveButton = new QPushButton(this);
  clearButton = new QPushButton(this);

  saveButton->setText(QString("save"));
  solveButton->setText(QString("solve"));
  clearButton->setText(QString("clear"));
}

void MazeWidget::setSize() {
  w_ = CELL_SIZE * maze_.getCols();
  h_ = CELL_SIZE * maze_.getRows();

  setFixedSize(w_ + 100, h_);
  solveButton->setGeometry(QRect(w_ + 5, 5, 90, 40));
  clearButton->setGeometry(QRect(w_ + 5, 50, 90, 40));
  saveButton->setGeometry(QRect(w_ + 5, 95, 90, 40));
}

void MazeWidget::paintEvent(QPaintEvent *event) {
  Q_UNUSED(event);

  paintPath();
  paintPoints();
  paintMaze();
}

void MazeWidget::paintPoints() {
  QPainter painter(this);
  painter.setBrush(QBrush(Qt::red));
  painter.setPen(QPen(Qt::NoPen));

  if (start_ != Point(-1, -1)) {
    painter.drawRect(start_.x * CELL_SIZE, start_.y * CELL_SIZE, CELL_SIZE,
                     CELL_SIZE);
  }
  if (end_ != Point(-1, -1)) {
    painter.drawRect(end_.x * CELL_SIZE, end_.y * CELL_SIZE, CELL_SIZE,
                     CELL_SIZE);
  }
}

void MazeWidget::paintPath() {
  QPainter painter(this);
  painter.setBrush(QBrush(Qt::green));
  painter.setPen(QPen(Qt::NoPen));

  const Maze::Path &path = maze_.getPath();

  for (auto &p : path) {
    painter.drawRect(p.x * CELL_SIZE, p.y * CELL_SIZE, CELL_SIZE, CELL_SIZE);
  }
}

void MazeWidget::paintMaze() {
  QPainter painter(this);

  painter.setPen(QPen(Qt::black, WALL_SIZE, Qt::SolidLine));

  int rows = maze_.getRows();
  int cols = maze_.getCols();

  painter.drawLine(0, 0, 0, CELL_SIZE * rows);
  painter.drawLine(0, 0, CELL_SIZE * cols, 0);

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      if (maze_.isRightWall({j, i})) {
        painter.drawLine((j + 1) * CELL_SIZE, (i)*CELL_SIZE,
                         (j + 1) * CELL_SIZE, (i + 1) * CELL_SIZE);
      }
      if (maze_.isBottomWall({j, i})) {
        painter.drawLine(j * CELL_SIZE, (i + 1) * CELL_SIZE,
                         (j + 1) * CELL_SIZE, (i + 1) * CELL_SIZE);
      }
    }
  }
}

void MazeWidget::mousePressEvent(QMouseEvent *event) {
  if (event->button() != Qt::LeftButton) {
    return;
  }
  QPointF pos = event->position();
  int x = pos.x(), y = pos.y();
  if (x < w_ && y < h_) {
    if (start_ == Point(-1, -1)) {
      start_ = Point(x / CELL_SIZE, y / CELL_SIZE);
    } else {
      end_ = Point(x / CELL_SIZE, y / CELL_SIZE);
      if (start_ == end_) {
        end_ = Point({-1, -1});
      }
    }
    update();
  }
}

void MazeWidget::clearPoints() {
  start_ = Point(-1, -1);
  end_ = Point(-1, -1);
}

Point MazeWidget::getStart() { return start_; }

Point MazeWidget::getEnd() { return end_; }

std::string MazeWidget::getSaveFilePath() {
  QString filename = QFileDialog::getSaveFileName(this, tr("Save to file"),
                                                  QDir::homePath(), tr(".txt"));
  return filename.toStdString();
}

}  // namespace s21