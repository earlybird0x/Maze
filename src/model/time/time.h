#pragma once
#include <chrono>
#include <iostream>

class Timer {
 public:
  void start() { start_ = std::chrono::high_resolution_clock::now(); }

  void end() {
    end_ = std::chrono::high_resolution_clock::now();
    std::cout << "Elapsed time: " << elapsedSec() << " s\n";
  }

  /// Возвращает время в миллисекундах
  long long elapsedMs() const {
    return std::chrono::duration_cast<std::chrono::milliseconds>(end_ - start_)
        .count();
  }

  /// Возвращает время в микросекундах
  long long elapsedUs() const {
    return std::chrono::duration_cast<std::chrono::microseconds>(end_ - start_)
        .count();
  }

  /// Возвращает время в секундах (с дробной частью)
  double elapsedSec() const {
    return std::chrono::duration<double>(end_ - start_).count();
  }

 private:
  std::chrono::high_resolution_clock::time_point start_;
  std::chrono::high_resolution_clock::time_point end_;
};
