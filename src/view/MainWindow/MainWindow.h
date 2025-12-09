#pragma once

#include <QMainWindow>

#include "../MenuWidget/MenuWidget.h"
#include "../ui_MainWindow.h"

namespace Ui {
class MainWindow;
}

namespace s21 {

class MainWindow : public QMainWindow {
  Q_OBJECT
 public:
  explicit MainWindow(QWidget* parent = nullptr);

 private:
  Ui::MainWindow* ui;

  MenuWidget* menuWidget_;
};

}  // namespace s21