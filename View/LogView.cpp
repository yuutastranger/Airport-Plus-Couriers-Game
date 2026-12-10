#include "LogView.h"

LogView::LogView()
    : fontLoaded(false)
{
    if (font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        fontLoaded = true;
    else if (font.openFromFile("/usr/share/fonts/truetype/freefont/FreeSans.ttf"))
        fontLoaded = true;
    append("Лог событий пуст");
}

void LogView::append(const std::string& msg)
{
    lines.push_back(msg);
    while (lines.size() > limit)
        lines.pop_front();
}

void LogView::clear()
{
    lines.clear();
}

void LogView::draw(sf::RenderTarget& target, AirportEngine* engine)
{
    if (!fontLoaded) return;

    // Мягкий фон панели
    sf::RectangleShape bg(sf::Vector2f(400.f, 300.f));
    bg.setFillColor(sf::Color(245, 245, 245, 200));
    bg.setOutlineThickness(1.f);
    bg.setOutlineColor(sf::Color(180, 180, 180));
    bg.setPosition({40.f, 420.f});
    target.draw(bg);

    float x = 50.f, y = 435.f;
    const float lineHeight = 18.f;
    sf::Text t(font, "", 15);
    t.setFillColor(sf::Color(40, 40, 40));

    for (const std::string& line : lines)
    {
        t.setString(line);
        t.setPosition({x, y});
        target.draw(t);
        y += lineHeight;
    }
}