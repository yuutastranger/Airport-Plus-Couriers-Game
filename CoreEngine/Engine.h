#pragma once
#include <vector>
#include <iostream>
#include "SimTick.h"
#include "Randomizer.h"
#include "Agent.h"
#include "Resource.h"
#include "Request.h"

using namespace std;

class Engine {
protected:
    SimClock clock;
    Randomizer randomizer;

    vector<Agent*> agents;        // все агенты (курьеры / самолёты)
    vector<Resource*> resources;  // все ресурсы (филиалы / ВПП)
    vector<Request*> requests;    // все активные заявки (заказы)
    vector<Request*> completed;   // выполненные заявки (для статистики)

    // Настройки симуляции
    bool isPaused;
    double simulationSpeed;       // 1.0 = нормальная, 2.0 = x2
    int totalSteps;               // сколько шагов моделировать (0 = до конца времени)
    int currentStep;              // текущий номер шага

public:
    // Конструкторы
    Engine();
    Engine(int startH, int endH, int step, int days, unsigned int seed = 0);

    virtual ~Engine();

    //Управление симуляцией
    virtual void step();          // один шаг симуляции
    virtual void run();           // прогнать до конца
    virtual void update();        // обновить все объекты (вызывается каждый шаг)

    // Добавление объектов
    void addAgent(Agent* a);
    void addResource(Resource* r);
    void addRequest(Request* req);

    //  Управление состоянием
    void pause();
    void resume();
    void setSpeed(double speed);
    void reset();

    // Геттеры (для SFML и диспетчера)
    SimClock& getClock() { return clock; }
    Randomizer& getRandomizer() { return randomizer; }
    vector<Agent*>& getAgents() { return agents; }
    vector<Resource*>& getResources() { return resources; }
    vector<Request*>& getRequests() { return requests; }
    vector<Request*>& getCompleted() { return completed; }
    bool getIsPaused() const { return isPaused; }
    double getSpeed() const { return simulationSpeed; }
    int getCurrentStep() const { return currentStep; }

    // Вывод состояния 
    virtual void printState() const;
};