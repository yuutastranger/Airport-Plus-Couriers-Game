#ifndef UI_H
#define UI_H

#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>
#include "../Airport/Logic/AirportEngine.h"

// Кнопка интерфейса
struct UIButton {
    sf::FloatRect rect;
    std::string label;
    std::function<void()> onLeftClick;
    bool hovered = false;
};

// Простой UI: кнопки управления (пауза, шаг, скорость)
// и панель с текущим временем и статистикой симуляции.
class UI {
public:
    UI();

    // SFMLApp подключает логику кнопок через колбэки
    void setPauseCallback(std::function<void()> cb)   { onPause = std::move(cb); }
    void setStepCallback(std::function<void()> cb)    { onStep = std::move(cb); }
    void setFasterCallback(std::function<void()> cb)  { onFaster = std::move(cb); }
    void setSlowerCallback(std::function<void()> cb)  { onSlower = std::move(cb); }

    void handleEvent(const sf::Event& event);
    void draw(sf::RenderTarget& target, AirportEngine* engine);

private:
    std::vector<UIButton> buttons;

    std::function<void()> onPause;
    std::function<void()> onStep;
    std::function<void()> onFaster;
    std::function<void()> onSlower;

    sf::Font font;
    bool fontLoaded;
    sf::Vector2f mousePos;

    void buildButtons();
    void drawTopPanel(sf::RenderTarget& target, AirportEngine* engine);
};

#endif // UI_H