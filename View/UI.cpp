#include "UI.h"

UI::UI()
    : fontLoaded(false)
{
    if (font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
        fontLoaded = true;
    else if (font.openFromFile("/usr/share/fonts/truetype/freefont/FreeSans.ttf"))
        fontLoaded = true;
    buildButtons();
}

void UI::buildButtons()
{
    buttons.clear();
    const float w = 140.f, h = 36.f;
    float x = 900.f, y = 30.f;
    const float gap = 16.f;

    auto add = [&](const std::string& label) {
        UIButton b;
        b.rect = sf::FloatRect({x, y}, {w, h});
        b.label = label;
        buttons.push_back(b);
        y += h + gap;
    };

    add("Пауза");
    add("След. шаг");
    add("Быстрее");
    add("Медленнее");
}

void UI::handleEvent(const sf::Event& event)
{
    if (event.is<sf::Event::MouseMoved>())
    {
        auto* mm = event.getIf<sf::Event::MouseMoved>();
        mousePos = sf::Vector2f((float)mm->position.x, (float)mm->position.y);
        for (auto& b : buttons)
            b.hovered = b.rect.contains(mousePos);
    }
    else if (event.is<sf::Event::MouseButtonPressed>())
    {
        auto* mb = event.getIf<sf::Event::MouseButtonPressed>();
        if (mb->button != sf::Mouse::Button::Left) return;
        sf::Vector2f p((float)mb->position.x, (float)mb->position.y);
        if (buttons.size() < 4) return;
        if (buttons[0].rect.contains(p) && onPause)  onPause();
        if (buttons[1].rect.contains(p) && onStep)   onStep();
        if (buttons[2].rect.contains(p) && onFaster) onFaster();
        if (buttons[3].rect.contains(p) && onSlower) onSlower();
    }
}

void UI::draw(sf::RenderTarget& target, AirportEngine* engine)
{
    drawTopPanel(target, engine);

    for (const auto& b : buttons)
    {
        sf::RectangleShape bg(sf::Vector2f(b.rect.size.x, b.rect.size.y));
        bg.setPosition(b.rect.position);
        bg.setFillColor(b.hovered ? sf::Color(90, 150, 200) : sf::Color(70, 90, 130));
        bg.setOutlineThickness(1.f);
        bg.setOutlineColor(sf::Color::Black);
        target.draw(bg);

        if (fontLoaded)
        {
            sf::Text t(font, b.label, 16);
            t.setFillColor(sf::Color::White);
            t.setPosition({b.rect.position.x + 10.f, b.rect.position.y + 8.f});
            target.draw(t);
        }
    }
}

void UI::drawTopPanel(sf::RenderTarget& target, AirportEngine* engine)
{
    if (!fontLoaded || !engine) return;

    sf::Text panel(font, "", 20);
    panel.setFillColor(sf::Color::Black);

    const auto& stats = engine->getStatistics();
    std::string info = "Время: " + engine->getClock().formatTime();
    info += "   Пауза: " + std::string(engine->isPaused() ? "ДА" : "НЕТ");
    info += "   Завершено: " + std::to_string(stats.getCompletedCount());
    info += "   Отменено: " + std::to_string(stats.getCancelled());

    panel.setString(info);
    panel.setPosition({40.f, 760.f});
    target.draw(panel);
}