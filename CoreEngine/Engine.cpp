#include "Engine.h"

// Конструкторы

Engine::Engine()
    : clock(9, 18, 30, 7),   // дефолт: курьеры (9:00-18:00, шаг 30, неделя)
      randomizer(0),
      isPaused(false),
      simulationSpeed(1.0),
      totalSteps(0),
      currentStep(0) {}

Engine::Engine(int startH, int endH, int step, int days, unsigned int seed)
    : clock(startH, endH, step, days),
      randomizer(seed),
      isPaused(false),
      simulationSpeed(1.0),
      totalSteps(0),
      currentStep(0) {}

Engine::~Engine() {
    // Освобождаем память
    for (auto* a : agents) delete a;
    for (auto* r : resources) delete r;
    for (auto* req : requests) delete req;
    for (auto* c : completed) delete c;
}

// === Добавление объектов ===

void Engine::addAgent(Agent* a) {
    if (a != nullptr) {
        agents.push_back(a);
    }
}

void Engine::addResource(Resource* r) {
    if (r != nullptr) {
        resources.push_back(r);
    }
}

void Engine::addRequest(Request* req) {
    if (req != nullptr) {
        requests.push_back(req);
    }
}

// === Главный шаг симуляции ===

void Engine::step() {
    if (isPaused) return;
    if (clock.isFinished()) return;

    currentStep++;

    // 1. Обновляем всех агентов
    for (Agent* agent : agents) {
        if (agent != nullptr) {
            agent->update(clock.getStep());
        }
    }

    // 2. Обновляем все ресурсы (освобождаем занятые, если таймер истёк)
    for (Resource* res : resources) {
        if (res != nullptr) {
            res->update(clock.getStep());
        }
    }

    // 3. Вызываем общую логику обновления (переопределяется в наследниках)
    update();

    // 4. Сдвигаем часы
    clock.tick();
}

// === Базовая логика обновления (пустая, переопределяется в наследниках) ===

void Engine::update() {
    // Здесь потом будет логика диспетчера:
    // - проверка новых заявок
    // - назначение заявок на агентов
    // - обработка выполненных заявок
    // Пока просто заглушка
}

// === Прогон симуляции до конца ===

void Engine::run() {
    cout << "=== Simulation started ===" << endl;
    cout << "Start time: " << clock.formatTime() << endl;
    cout << "Step: " << clock.getStep() << " minutes" << endl;
    cout << "Agents: " << agents.size() << endl;
    cout << "Resources: " << resources.size() << endl;
    cout << "==========================" << endl;

    while (!clock.isFinished()) {
        step();

        // Печатаем состояние каждые N шагов (для отладки)
        if (currentStep % 10 == 0) {
            cout << "\n--- Step " << currentStep << " ---" << endl;
            printState();
        }
    }

    cout << "\n=== Simulation finished ===" << endl;
    cout << "Total steps: " << currentStep << endl;
    cout << "Completed requests: " << completed.size() << endl;
}

// === Управление состоянием ===

void Engine::pause() {
    isPaused = true;
    cout << "[Engine] Paused at " << clock.formatTime() << endl;
}

void Engine::resume() {
    isPaused = false;
    cout << "[Engine] Resumed at " << clock.formatTime() << endl;
}

void Engine::setSpeed(double speed) {
    if (speed > 0) {
        simulationSpeed = speed;
        cout << "[Engine] Speed set to x" << speed << endl;
    }
}

void Engine::reset() {
    clock.reset();
    currentStep = 0;
    isPaused = false;
    simulationSpeed = 1.0;

    // Очищаем заявки (но агентов и ресурсы оставляем)
    for (auto* req : requests) delete req;
    for (auto* c : completed) delete c;
    requests.clear();
    completed.clear();

    cout << "[Engine] Reset to " << clock.formatTime() << endl;
}

// === Вывод состояния ===

void Engine::printState() const {
    cout << "Time: " << clock.formatTime() << endl;
    cout << "Active requests: " << requests.size() << endl;
    cout << "Completed requests: " << completed.size() << endl;

    cout << "\nAgents:" << endl;
    for (Agent* a : agents) {
        if (a != nullptr) {
            cout << "  " << *a;
        }
    }

    cout << "\nResources:" << endl;
    for (Resource* r : resources) {
        if (r != nullptr) {
            cout << "  " << *r;
        }
    }
}