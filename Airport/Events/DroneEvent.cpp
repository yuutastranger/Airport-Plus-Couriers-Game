#include "DroneEvent.h"

#include <stdexcept>

#include "../Logic/AirportEngine.h"

using namespace std;

DroneEvent::DroneEvent(int minute, int runwayNumber, int durationMinutes) :
    Event(minute), runwayNumber(runwayNumber), durationMinutes(durationMinutes) {
    if (runwayNumber <= 0) {
        throw invalid_argument("Runway number must be positive");
    }
    if (durationMinutes <= 0) {
        throw invalid_argument("Drone event duration must be positive");
    }
}

const char* DroneEvent::getName() const {
    return "Drone alert";
}

bool DroneEvent::apply(AirportEngine& engine, int) {
    for (Runway* runway : engine.getDispatcher().getRunways()) {
        if (runway -> getRunwayNumber() == runwayNumber && runway -> isFree()) {
            runway -> close(durationMinutes, getName());
            return true;
        }
    }

    return false;
}
