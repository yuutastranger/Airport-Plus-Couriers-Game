#include "EventManager.h"

#include <stdexcept>

#include "../../CoreEngine/Randomizer.h"

using namespace std;

EventManager::EventManager(Randomizer& rnd) : randomizer(rnd) {
}

EventManager::~EventManager() {
    for (auto& entry : pendingEvents) {
        delete entry.second;
    }
}

void EventManager::schedule(Event* event) {
    if (event == NULL) {
        throw invalid_argument("Cannot schedule a null event");
    }

    int minute = event -> getScheduledMinute();
    try {
        pendingEvents.emplace(minute, event);
    }
    catch (...) {
        delete event;
        throw;
    }
}

bool EventManager::scheduleRandom(double probability, int firstMinute, int endMinute,
                                  const function<Event*(int)>& makeEvent) {
    if (!(probability >= 0.0 && probability <= 1.0)) {
        throw invalid_argument("Event probability must be between 0 and 1");
    }
    if (firstMinute < 0 || firstMinute >= endMinute) {
        throw invalid_argument("Invalid time window for random event");
    }
    if (!makeEvent) {
        throw invalid_argument("Event factory is required");
    }

    if (!randomizer.checkChance(probability)) {
        return false;
    }

    int minute = randomizer.getInt(firstMinute, endMinute - 1);
    schedule(makeEvent(minute));
    return true;
}

vector<EventResult> EventManager::update(AirportEngine& engine, int currentMinute) {
    vector<EventResult> results;

    while (!pendingEvents.empty() && pendingEvents.begin() -> first <= currentMinute) {
        auto next = pendingEvents.begin();
        int minute = next -> first;
        Event* event = next -> second;
        pendingEvents.erase(next);

        try {
            bool applied = event -> apply(engine, currentMinute);
            results.push_back({event -> getName(), minute, currentMinute, applied});
        }
        catch (...) {
            delete event;
            throw;
        }

        delete event;
    }

    return results;
}
