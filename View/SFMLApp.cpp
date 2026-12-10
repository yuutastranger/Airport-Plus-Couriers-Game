#include "SFMLApp.h"

SFMLApp::SFMLApp()
    : window(sf::VideoMode({1280, 800}), "Аэропорт — симулятор"),
      renderer(),
      ui(),
      log(),
      accumulator(0.f),
      timeScale(1.f)
{
    window.setFramerateLimit(60);

    config = std::make_unique<AirportConfig>(
        LocationType::MOSCOW, 4, 8, 10, 1);

    engine = std::make_unique<AirportEngine>(
        *config, 0, RunwayMode::UNIVERSAL, 60);

    // Подключаем логику кнопок
    ui.setPauseCallback([this]() { engine->setPaused(!engine->isPaused()); });
    ui.setStepCallback([this]() { engine->setPaused(true); engine->step(); });
    ui.setFasterCallback([this]() { if (timeScale < 8.f) timeScale += 0.5f; });
    ui.setSlowerCallback([this]() { if (timeScale > 0.5f) timeScale -= 0.5f; });

    log.append("Симуляция запущена");
}

SFMLApp::~SFMLApp() = default;

void SFMLApp::run()
{
    sf::Clock clock;
    const float fixedStep = 1.f / 60.f;

    while (window.isOpen())
    {
        handleEvents();

        // Аккумулятор: симуляция идёт фиксированными шагами,
        // скорость регулируется timeScale
        accumulator += clock.restart().asSeconds() * timeScale;
        while (accumulator >= fixedStep)
        {
            update();
            accumulator -= fixedStep;
        }

        render();
    }
}

void SFMLApp::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();

        // Обработка горячих клавиш
        if (event->is<sf::Event::KeyPressed>())
        {
            const auto* key = event->getIf<sf::Event::KeyPressed>();
            if (key->code == sf::Keyboard::Key::Escape)
                window.close();
            if (key->code == sf::Keyboard::Key::Space)
                engine->setPaused(!engine->isPaused());
            if (key->code == sf::Keyboard::Key::Up && timeScale < 8.f)
                timeScale += 0.5f;
            if (key->code == sf::Keyboard::Key::Down && timeScale > 0.5f)
                timeScale -= 0.5f;
        }

        // Обработка кликов по кнопкам UI
        ui.handleEvent(*event);
    }
}

void SFMLApp::update()
{
    engine->step();
}

void SFMLApp::render()
{
    window.clear(sf::Color(245, 245, 245));

    renderer.draw(window, engine.get());
    ui.draw(window, engine.get());
    log.draw(window, engine.get());

    window.display();
}