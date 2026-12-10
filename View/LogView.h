#ifndef LOGVIEW_H
#define LOGVIEW_H

#include <SFML/Graphics.hpp>
#include <deque>
#include <string>
#include "../Airport/Logic/AirportEngine.h"

// Панель лога событий: хранит последние N строк и отрисовывает их
// в левом нижнем углу экрана.
class LogView {
public:
    LogView();

    void append(const std::string& msg);
    void clear();
    void setLimit(std::size_t n) { limit = n; }

    void draw(sf::RenderTarget& target, AirportEngine* engine);

private:
    std::deque<std::string> lines;
    std::size_t limit = 16;

    sf::Font font;
    bool fontLoaded;
};

#endif // LOGVIEW_H