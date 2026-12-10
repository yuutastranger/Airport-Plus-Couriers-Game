#ifndef SFMLAPP_H
#define SFMLAPP_H

#include <SFML/Graphics.hpp>
#include <memory>
#include "../Airport/Logic/AirportEngine.h"
#include "../Airport/Config/AirportConfig.h"
#include "AirportRenderer.h"
#include "UI.h"
#include "LogView.h"

// Класс-обёртка над циклом SFML: окно, главный игровой цикл,
// управление временем симуляции (пауза / скорость / шаг)
class SFMLApp {
public:
    SFMLApp();
    ~SFMLApp();

    void run();             // запустить главный цикл

private:
    sf::RenderWindow window;
    std::unique_ptr<AirportConfig> config;
    std::unique_ptr<AirportEngine> engine;
    AirportRenderer renderer;
    UI ui;
    LogView log;

    float accumulator;      // накопитель для фиксированного шага симуляции
    float timeScale;        // множитель скорости симуляции

    void handleEvents();    // обработать события окна
    void update();          // обновить симуляцию фиксированными шагами
    void render();          // отрисовать кадр
};

#endif // SFMLAPP_H