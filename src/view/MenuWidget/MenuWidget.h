#pragma once

#include <QButtonGroup>
#include <QCheckBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>
#include <QString>
#include <QWidget>

#include "../CaveWidget/CaveWidget.h"
#include "../MazeWidget/MazeWidget.h"

namespace s21 {

class MenuWidget : public QWidget {
  Q_OBJECT
 public:
  explicit MenuWidget(QWidget *parent = nullptr);

 private slots:
  void onOKButtonClicked();
  void onFileButtonClicked();

 private:
  QRadioButton *caveRadio;
  QRadioButton *mazeRadio;
  QRadioButton *fileRadio;
  QRadioButton *generateRadio;
  QLabel *size;
  QSpinBox *x;
  QSpinBox *y;
  QLabel *fileLabel;
  QPushButton *fileButton;
  QPushButton *okButton;

  QButtonGroup *typeGroup;
  QButtonGroup *modeGroup;

  QLabel *birthLabel;
  QLabel *deathLabel;
  QLabel *chanceLabel;
  QSpinBox *bLimit;
  QSpinBox *dLimit;
  QDoubleSpinBox *chance;
  QCheckBox *stepByStep;
  QRadioButton *manualRadio;
  QRadioButton *delayRadio;
  QDoubleSpinBox *delay;
  QLabel *delayLabel;

  QString filePath;

  void createMazeWindow(int rows, int cols);
  void createMazeWindow(QString filename);

  void createCaveWindow(int rows, int cols, int b_limit, int d_limit,
                        float chance);
  void createCaveWindow(QString filename);

  void setUI();
};
}  // namespace s21