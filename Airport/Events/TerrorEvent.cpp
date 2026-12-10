#include "TerrorEvent.h"

#include <stdexcept>

#include "../Logic/AirportEngine.h"

using namespace std;

TerrorEvent::TerrorEvent(int minute, int durationMinutes) :
    Event(minute), durationMinutes(durationMinutes) {
    if (durationMinutes <= 0) {
        throw invalid_argument("Security closure duration must be positive");
    }
}

const char* TerrorEvent::getName() const {
    return "Security alert";
}

bool TerrorEvent::apply(AirportEngine& engine, int) {
    bool closedRunway = false;

    // Закрываем полосы, которые свободны в момент тревоги.
    for (Runway* runway : engine.getDispatcher().getRunways()) {
        if (runway -> isFree()) {
            runway -> close(durationMinutes, getName());
            closedRunway = true;
        }
    }

    return closedRunway;
}
