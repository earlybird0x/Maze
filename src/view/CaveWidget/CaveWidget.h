#pragma once

#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <string>

#include "../../model/cave/cave.h"

namespace s21 {

class CaveWidget : public QWidget {
  Q_OBJECT
 public:
  explicit CaveWidget(const Cave &cave, QWidget *parent = nullptr);

  void paintEvent(QPaintEvent *event) override;
  void setSize();
  void setAutoGenerateMode();
  void setStepsDelayMode();
  void setStepsMode();
  void setReadFileMode();

  std::string getSaveFilePath();
  void incrementSteps();

 signals:
  void saveButtonClicked();
  void stepButtonClicked();

 private:
  const Cave &cave_;
  int steps_ = 0;

  QPushButton *saveButton;
  QLabel *stepsLabel;
  QPushButton *stepButton;

  void setUI();

  void paintCave();
};

}  // namespace s21