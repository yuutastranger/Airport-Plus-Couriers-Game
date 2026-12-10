#include "AirportRenderer.h"

void AirportRenderer::loadFont()
{
    fontLoaded = false;
    if (font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        fontLoaded = true;
    else if (font.openFromFile("/usr/share/fonts/truetype/freefont/FreeSans.ttf"))
        fontLoaded = true;
}

AirportRenderer::AirportRenderer()
    : fontLoaded(false)
{
    loadFont();
}

void AirportRenderer::draw(sf::RenderTarget& target, AirportEngine* engine)
{
    if (!engine) return;
    drawRunways(target, engine);
    drawQueues(target, engine);
    drawAirplanes(target, engine);
}

sf::Color AirportRenderer::colorForStatus(RunwayStatus status) const
{
    switch (status) {
        case RunwayStatus::FREE:        return sf::Color(120, 180, 120); // зелёный
        case RunwayStatus::OCCUPIED:    return sf::Color(220, 90, 90);   // красный
        case RunwayStatus::COOLDOWN:    return sf::Color(230, 200, 100); // жёлтый
        case RunwayStatus::MAINTENANCE: return sf::Color(150, 150, 150); // серый
        case RunwayStatus::CLOSED:      return sf::Color(60, 60, 60);    // тёмно-серый
    }
    return sf::Color::White;
}

void AirportRenderer::drawRunways(sf::RenderTarget& target, AirportEngine* engine)
{
    const auto& runways = engine->getDispatcher().getRunways();
    float y = 100.f;
    for (Runway* rw : runways)
    {
        if (!rw) continue;

        // Полоса — длинный прямоугольник
        sf::RectangleShape strip(sf::Vector2f(400.f, 30.f));
        strip.setFillColor(colorForStatus(rw->getStatus()));
        strip.setPosition({150.f, y});

        // Окантовка
        strip.setOutlineThickness(2.f);
        strip.setOutlineColor(sf::Color(80, 80, 80));
        target.draw(strip);

        // Текст: номер и тип
        if (fontLoaded)
        {
            sf::Text label(font,
                           "ВПП " + std::to_string(rw->getRunwayNumber()) +
                           " [" + Runway::runwayTypeToString(rw->getType()) + "] " +
                           Runway::runwayStatusToString(rw->getStatus()),
                           16);
            label.setFillColor(sf::Color::Black);
            label.setPosition({560.f, y});
            target.draw(label);
        }
        y += 50.f;
    }
}

void AirportRenderer::drawQueues(sf::RenderTarget& target, AirportEngine* engine)
{
    int takeoff = engine->getDispatcher().getTakeoffQueueSize();
    int landing = engine->getDispatcher().getLandingQueueSize();
    int active  = engine->getDispatcher().getActiveCount();

    if (!fontLoaded) return;

    sf::Text info(font,
                  "Очередь взлёта: " + std::to_string(takeoff) +
                  "   Очередь посадки: " + std::to_string(landing) +
                  "   На полосах: " + std::to_string(active),
                  18);
    info.setFillColor(sf::Color::Black);
    info.setPosition({150.f, 40.f});
    target.draw(info);
}

void AirportRenderer::drawAirplanes(sf::RenderTarget& target, AirportEngine* engine)
{
    // Заглушка: здесь будет отрисовка самолётов по их позициям.
    // Пока рисуем по количеству активных операций маркеры над полосами.
    const auto& runways = engine->getDispatcher().getRunways();
    float y = 100.f;
    for (Runway* rw : runways)
    {
        if (!rw) continue;
        if (rw->getStatus() == RunwayStatus::OCCUPIED && fontLoaded)
        {
            sf::Text fl(font, rw->getCurrentFlightId(), 14);
            fl.setFillColor(sf::Color::Black);
            fl.setPosition({160.f, y - 20.f});
            target.draw(fl);
        }
        y += 50.f;
    }
}