#pragma once

#include <functional>
#include <map>
#include <string>
#include <vector>

#include "Event.h"

using namespace std;

class Randomizer;

// Запись об обработанном событии для журнала.
struct EventResult {
    string name;
    int scheduledMinute;
    int processedMinute;
    bool applied;
};

class EventManager {
private:
    Randomizer& randomizer;
    multimap<int, Event*> pendingEvents;

public:
    explicit EventManager(Randomizer& rnd);
    ~EventManager();

    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    // Менеджер забирает указатель и сам удаляет событие.
    void schedule(Event* event);

    // Один розыгрыш на вызов. Время выбирается из [firstMinute, endMinute).
    // makeEvent создаёт событие через new и передаёт его менеджеру.
    bool scheduleRandom(double probability, int firstMinute, int endMinute,
                        const function<Event*(int)>& makeEvent);

    // Обрабатывает все события, время которых уже наступило.
    vector<EventResult> update(AirportEngine& engine, int currentMinute);
};
