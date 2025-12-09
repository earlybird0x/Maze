#pragma once

#include <memory>

#include <QObject>

#include "../model/cave/cave.h"
#include "../model/cave/cave_generator.h"
#include "../view/CaveWidget/CaveWidget.h"

namespace s21
{

  class CaveController : public QObject
  {
    Q_OBJECT

  public:
    CaveController(CaveWidget *view, std::unique_ptr<Cave> &&cave,
                   QObject *parent);

    void doStep();
    void generateStepByStep(int b_limit, int d_limit, float chance);
    void generateCave(int b_limit, int d_limit, float chance);
    void loadFromFile(std::string filename);
    void saveToFile(std::string filename);
    void generateWithDelay(int b_limit, int d_limit, float chance,
                           float delay);

  private:
    std::unique_ptr<Cave> cave_;
    CaveWidget *view_;
    CaveGenerator *generator_ = nullptr;
  };

} // namespace s21
