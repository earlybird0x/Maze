#include "CaveController.h"

#include <QTimer>

namespace s21
{

  CaveController::CaveController(CaveWidget *view,
                                 std::unique_ptr<Cave> &&cave,
                                 QObject *parent)
      : QObject(parent), view_(view), cave_(std::move(cave))
  {
    connect(view_, &CaveWidget::saveButtonClicked,
            [this]()
            { saveToFile(view_->getSaveFilePath()); });
    connect(view_, &CaveWidget::stepButtonClicked, [this]()
            { doStep(); });
  }

  void CaveController::generateCave(int b_limit, int d_limit, float chance)
  {
    CaveGenerator generator(*cave_.get(), b_limit, d_limit, chance);
    generator.generate();
  }

  void CaveController::loadFromFile(std::string filename)
  {
    cave_->loadFromFile(filename);
  }

  void CaveController::saveToFile(std::string filename)
  {
    cave_->saveToFile(filename);
  }

  void CaveController::generateWithDelay(int b_limit, int d_limit, float chance,
                                         float delay)
  {
    generator_ = new CaveGenerator(*cave_.get(), b_limit, d_limit, chance);

    generator_->doFirstStep();
    view_->update();

    QTimer *timer = new QTimer(view_);
    connect(timer, &QTimer::timeout, this, [timer, this]()
            {
    if (!generator_ || !view_) return;
    if (generator_->doStep()) {
      timer->stop();
      timer->deleteLater();
      return;
    }
    view_->incrementSteps();
    view_->update(); });

    timer->start(static_cast<int>(delay * 1000.0f));
  }

  void CaveController::generateStepByStep(int b_limit, int d_limit,
                                          float chance)
  {
    generator_ =
        new CaveGenerator(*cave_.get(), b_limit, d_limit, chance);

    generator_->doFirstStep();
    view_->update();
  }

  void CaveController::doStep()
  {
    if (!generator_ || !view_)
      return;
    if (generator_->doStep())
    {
      return;
    }
    qInfo() << "step";
    view_->incrementSteps();
    view_->update();
  }

} // namespace s21
