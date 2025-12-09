#include "CaveWidget.h"

#include <QDebug>
#include <QFileDialog>
#include <QPainter>

#define CELL_SIZE 20
namespace s21 {

CaveWidget::CaveWidget(const Cave &cave, QWidget *parent)
    : QWidget(parent), cave_(cave) {
  setUI();
  connect(saveButton, &QPushButton::clicked, this,
          &CaveWidget::saveButtonClicked);
  connect(stepButton, &QPushButton::clicked, this,
          &CaveWidget::stepButtonClicked);
}

void CaveWidget::setUI() {
  saveButton = new QPushButton(this);
  stepButton = new QPushButton(this);
  stepsLabel = new QLabel(this);

  saveButton->setText(QString("save"));
  stepButton->setText(QString("step"));
  stepsLabel->setText(QString("Steps: 0"));
}

void CaveWidget::setSize() {
  int w = cave_.getCols() * CELL_SIZE;
  int h = cave_.getRows() * CELL_SIZE;

  setFixedSize(w + 100, h);
}

void CaveWidget::setAutoGenerateMode() {
  stepButton->hide();
  stepsLabel->hide();
  saveButton->setGeometry(QRect(cave_.getCols() * CELL_SIZE + 5, 5, 90, 40));
}

void CaveWidget::setStepsDelayMode() {
  stepButton->hide();

  int w = cave_.getCols() * CELL_SIZE;
  stepsLabel->setGeometry(QRect(w + 5, 5, 90, 40));
  saveButton->setGeometry(QRect(w + 5, 50, 90, 40));
}

void CaveWidget::setStepsMode() {
  int w = cave_.getCols() * CELL_SIZE;
  stepsLabel->setGeometry(QRect(w + 5, 5, 90, 40));
  stepButton->setGeometry(QRect(w + 5, 50, 90, 40));
  saveButton->setGeometry(QRect(w + 5, 95, 90, 40));
}

void CaveWidget::setReadFileMode() {
  saveButton->hide();
  stepButton->hide();
  stepsLabel->hide();
  int w = cave_.getCols() * CELL_SIZE;
  int h = cave_.getRows() * CELL_SIZE;
  setFixedSize(w, h);
}

void CaveWidget::paintEvent(QPaintEvent *event) {
  Q_UNUSED(event);
  paintCave();
}

void CaveWidget::paintCave() {
  QPainter painter(this);
  painter.setBrush(QBrush(Qt::black));
  painter.setPen(QPen(Qt::NoPen));

  for (int i = 0; i < cave_.getRows(); ++i) {
    for (int j = 0; j < cave_.getCols(); ++j) {
      if (cave_.getCell({j, i})) {
        painter.drawRect(j * CELL_SIZE, i * CELL_SIZE, CELL_SIZE, CELL_SIZE);
      }
    }
  }
}

std::string CaveWidget::getSaveFilePath() {
  QString filename = QFileDialog::getSaveFileName(
      this, tr("Save to file"), QDir::homePath(), tr("*.txt"));
  return filename.toStdString();
}

void CaveWidget::incrementSteps() {
  stepsLabel->setText(QString("Steps: %1").arg(++steps_));
}

}  // namespace s21