#ifndef AIRPORTRENDERER_H
#define AIRPORTRENDERER_H

#include <SFML/Graphics.hpp>
#include "../Airport/Logic/AirportEngine.h"

// Рисует аэропорт: полосы (взлётная/посадочная/универсальная),
// очереди взлёта и посадки, занятые полосы.
class AirportRenderer {
public:
    AirportRenderer();

    void draw(sf::RenderTarget& target, AirportEngine* engine);

private:
    // Внутренние хелперы отрисовки
    void drawRunways(sf::RenderTarget& target, AirportEngine* engine);
    void drawQueues(sf::RenderTarget& target, AirportEngine* engine);
    void drawAirplanes(sf::RenderTarget& target, AirportEngine* engine);

    // Раскраска по статусу полосы
    sf::Color colorForStatus(RunwayStatus status) const;

    // Хелпер: надёжная загрузка шрифта
    void loadFont();

    sf::Font font;
    bool fontLoaded;
};

#endif // AIRPORTRENDERER_H