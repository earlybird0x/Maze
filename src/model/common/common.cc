#include "common.h"

#include <chrono>
#include <iostream>
#include <random>
#include <thread>

namespace s21
{

  int getRandomInt(int min, int max)
  {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(min, max);
    return dist(gen);
  }

  bool getRandomBool(float chance)
  {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    return dist(gen) < chance;
  }

} // namespace s21
