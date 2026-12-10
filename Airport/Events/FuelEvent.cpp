#include "FuelEvent.h"

#include <limits>
#include <stdexcept>

#include "../Logic/AirportEngine.h"

using namespace std;

FuelEvent::FuelEvent(int minute, const string& flightNumber, int delayMinutes) :
    Event(minute), flightNumber(flightNumber), delayMinutes(delayMinutes) {
    if (flightNumber.empty()) {
        throw invalid_argument("Fuel event requires a flight number");
    }
    if (delayMinutes <= 0) {
        throw invalid_argument("Fuel delay must be positive");
    }
}

const char* FuelEvent::getName() const {
    return "Fuel loading delay";
}

bool FuelEvent::apply(AirportEngine& engine, int) {
    for (FlightRequest* flight : engine.getSchedule().getFlights()) {
        if (flight -> getFlightNumber() != flightNumber) {
            continue;
        }
        if (flight -> getOperation() != FlightOperation::TAKEOFF ||
            flight -> getStatus() != FlightStatus::SCHEDULED) {
            return false;
        }

        int readyTime = flight -> getActualReadyTime();
        if (readyTime > numeric_limits<int>::max() - delayMinutes) {
            throw overflow_error("Fuel delay exceeds the supported time range");
        }

        int newReadyTime = readyTime + delayMinutes;
        flight -> setDelay(newReadyTime - flight -> getScheduledTime(), getName());

        // setDelay ставит DELAYED, а Schedule выдаёт только заявки со статусом SCHEDULED.
        flight -> setStatus(FlightStatus::SCHEDULED);
        return true;
    }

    return false;
}
