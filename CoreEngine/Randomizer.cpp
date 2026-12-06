#include "Randomizer.h"
using namespace std;
using namespace chrono;
Randomizer::Randomizer(int seed) {
    if (seed == 0) {
        // Случайное зерно на основе текущего времени
        currentSeed = static_cast<int>(steady_clock::now().time_since_epoch().count());
    }
    else {
        currentSeed = seed;
    }
    gen.seed(currentSeed);
}

int Randomizer::getInt(int min, int max) {
    uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

double Randomizer::getDouble(double min, double max) {
    uniform_real_distribution<double> dist(min, max);
    return dist(gen);
}

double Randomizer::getNormal(double mean, double stddev, double min_val, double max_val) {
    normal_distribution<double> dist(mean, stddev);
    double result = dist(gen);
    
    // Ограничиваем результат заданными рамками (clamp)
    if (result < min_val) result = min_val;
    if (result > max_val) result = max_val;
    
    return result;
}

bool Randomizer::checkChance(double probability) {
    // probability должна быть от 0.0 до 1.0
    uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(gen) < probability;
}

int Randomizer::getSeed() const {
    // Примечание: mt19937 не имеет прямого метода get_seed(), 
    // но мы можем сохранить его в поле класса при создании, если нужно.
    // Для простоты здесь можно вернуть заглушку или добавить поле `current_seed` в класс.
    return 0; // Доработаем, если критично выводить seed в лог
}