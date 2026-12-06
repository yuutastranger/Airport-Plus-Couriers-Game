#pragma once
#include <random>
#include <chrono>

class Randomizer {
private:
    std::mt19937 gen; // генератор псевдослучайных чисел (Вихрь Мерсенна)
    int currentSeed;

public:
    // конструктор. Если seed == 0, берем случайное зерно из времени.
    // seed > 0, последовательность будет одинаковой 
    Randomizer(int seed = 0);
    
    int getInt(int min, int max);
    double getDouble(double min, double max);

    double getNormal(double mean, double stddev, double min_val, double max_val);

    bool checkChance(double probability);

    int getSeed() const { return currentSeed; }
};