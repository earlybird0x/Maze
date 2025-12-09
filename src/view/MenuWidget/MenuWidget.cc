#include "MenuWidget.h"

#include <QDebug>
#include <QFile>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>

#include "../../controller/CaveController.h"
#include "../../controller/MazeController.h"

namespace s21 {

MenuWidget::MenuWidget(QWidget *parent) : QWidget(parent) {
  setUI();
  connect(fileButton, &QPushButton::clicked, this,
          &MenuWidget::onFileButtonClicked);

  connect(okButton, &QPushButton::clicked, this,
          &MenuWidget::onOKButtonClicked);
}

void MenuWidget::setUI() {
  setFixedSize(300, 500);

  QGridLayout *mainLayout = new QGridLayout(this);
  caveRadio = new QRadioButton("cave", this);
  mazeRadio = new QRadioButton("maze", this);
  mainLayout->addWidget(caveRadio, 0, 0);
  mainLayout->addWidget(mazeRadio, 0, 1);

  typeGroup = new QButtonGroup(this);
  typeGroup->addButton(mazeRadio);
  typeGroup->addButton(caveRadio);

  fileRadio = new QRadioButton("from file", this);
  generateRadio = new QRadioButton("generate", this);
  mainLayout->addWidget(fileRadio, 1, 0);
  mainLayout->addWidget(generateRadio, 1, 1);

  modeGroup = new QButtonGroup(this);
  modeGroup->addButton(fileRadio);
  modeGroup->addButton(generateRadio);

  size = new QLabel("size", this);
  mainLayout->addWidget(size, 2, 0);

  x = new QSpinBox(this);
  x->setMinimum(3);
  x->setMaximum(50);
  x->setValue(10);

  y = new QSpinBox(this);
  y->setMinimum(3);
  y->setMaximum(50);
  y->setValue(10);

  mainLayout->addWidget(x, 2, 1);
  mainLayout->addWidget(y, 2, 2);

  fileLabel = new QLabel("file not choosen", this);
  fileButton = new QPushButton("choose", this);
  mainLayout->addWidget(fileLabel, 3, 0);
  mainLayout->addWidget(fileButton, 3, 1);

  birthLabel = new QLabel("birth", this);
  deathLabel = new QLabel("death", this);
  chanceLabel = new QLabel("chance", this);

  bLimit = new QSpinBox(this);
  dLimit = new QSpinBox(this);
  chance = new QDoubleSpinBox(this);

  bLimit->setRange(0, 7);
  dLimit->setRange(0, 7);
  chance->setRange(0.0, 5.0);

  chance->setSingleStep(0.01);

  chance->setValue(0.5);

  mainLayout->addWidget(birthLabel, 4, 0);
  mainLayout->addWidget(bLimit, 4, 1);

  mainLayout->addWidget(deathLabel, 5, 0);
  mainLayout->addWidget(dLimit, 5, 1);

  mainLayout->addWidget(chanceLabel, 6, 0);
  mainLayout->addWidget(chance, 6, 1);

  stepByStep = new QCheckBox("step by step");
  mainLayout->addWidget(stepByStep, 7, 0);

  manualRadio = new QRadioButton("manual", this);
  delayRadio = new QRadioButton("delay", this);

  mainLayout->addWidget(manualRadio, 8, 0);
  mainLayout->addWidget(delayRadio, 8, 1);

  delay = new QDoubleSpinBox(this);
  mainLayout->addWidget(delay, 8, 2);

  okButton = new QPushButton("OK", this);
  mainLayout->addWidget(okButton, 10, 0);
}

void MenuWidget::onFileButtonClicked() {
  filePath = QFileDialog::getOpenFileName(this, "Choose a file",
                                          QDir::homePath(), "*.txt");
  if (!filePath.isEmpty()) {
    QFileInfo info(filePath);
    fileLabel->setText(info.fileName());
  }
}

void MenuWidget::onOKButtonClicked() {
  if (mazeRadio->isChecked()) {
    if (generateRadio->isChecked()) {
      createMazeWindow(x->value(), y->value());
    } else if (fileRadio->isChecked()) {
      fileLabel->setText("file not choosen");
      if (filePath.isEmpty()) {
        QMessageBox::warning(this, "Error", "File name is empty.");
        return;
      }
      qInfo() << filePath;
      createMazeWindow(filePath);
      filePath.clear();
    }
  } else if (caveRadio->isChecked()) {
    if (generateRadio->isChecked()) {
      createCaveWindow(x->value(), y->value(), bLimit->value(), dLimit->value(),
                       chance->value());
    } else if (fileRadio->isChecked()) {
      fileLabel->setText("file not choosen");
      if (filePath.isEmpty()) {
        QMessageBox::warning(this, "Error", "File name is empty.");
        return;
      }

      createCaveWindow(filePath);
      filePath.clear();
    }
  }
}

void MenuWidget::createMazeWindow(int rows, int cols) {
  auto maze = std::make_unique<Maze>(rows, cols);

  MazeWidget *mazeWidget = new MazeWidget(*maze.get());

  MazeController *controller =
      new MazeController(mazeWidget, std::move(maze), this);
  controller->generate();

  mazeWidget->setSize();
  mazeWidget->setAttribute(Qt::WA_DeleteOnClose);
  mazeWidget->show();
}

void MenuWidget::createMazeWindow(QString filename) {
  auto maze = std::make_unique<Maze>(3, 3);

  MazeWidget *mazeWidget = new MazeWidget(*maze.get());

  MazeController *controller =
      new MazeController(mazeWidget, std::move(maze), this);
  controller->loadFromFile(filename.toStdString());

  mazeWidget->setSize();
  mazeWidget->setAttribute(Qt::WA_DeleteOnClose);
  mazeWidget->show();
}

void MenuWidget::createCaveWindow(int rows, int cols, int b_limit, int d_limit,
                                  float chance) {
  auto cave = std::make_unique<Cave>(rows, cols);

  CaveWidget *caveWidget = new CaveWidget(*cave.get());
  caveWidget->setSize();

  CaveController *controller =
      new CaveController(caveWidget, std::move(cave), this);
  if (stepByStep->checkState() == Qt::Checked) {
    if (manualRadio->isChecked()) {
      controller->generateStepByStep(b_limit, d_limit, chance);
      caveWidget->setStepsMode();
    } else if (delayRadio->isChecked()) {
      controller->generateWithDelay(b_limit, d_limit, chance, delay->value());
      caveWidget->setStepsDelayMode();
    }
  } else {
    controller->generateCave(b_limit, d_limit, chance);
    caveWidget->setAutoGenerateMode();
  }

  caveWidget->setAttribute(Qt::WA_DeleteOnClose);
  caveWidget->show();
}

void MenuWidget::createCaveWindow(QString filename) {
  auto cave = std::make_unique<Cave>(3, 3);

  CaveWidget *caveWidget = new CaveWidget(*cave.get());

  CaveController *controller =
      new CaveController(caveWidget, std::move(cave), this);
  controller->loadFromFile(filename.toStdString());

  caveWidget->setReadFileMode();
  caveWidget->setAttribute(Qt::WA_DeleteOnClose);
  caveWidget->show();
}

}  // namespace s21