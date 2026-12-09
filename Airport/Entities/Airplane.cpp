#include "Airplane.h"

Airplane::Airplane():
    Agent("Plane_0"),
    aircraftType("B737"),
    airlineId(AirlineID::AEROFLOT),
    passengerCapacity(150),
    currentFlightId(""),
    operationDuration(5),
    timeLeft(0) {}

Airplane::Airplane(string name, string type, AirlineID airline, int capacity):
    Agent(name),
    aircraftType(type),
    airlineId(airline),
    passengerCapacity(capacity),
    currentFlightId(""),
    operationDuration(5),
    timeLeft(0) {
    if (capacity <= 0) {
        throw AirplaneError("Capacity must be positive");
    }
}

void Airplane::assignFlight(string flightId, int duration) {
    if (!canTakeTask()) {
        throw AirplaneError("Airplane is busy");
    }
    currentFlightId = flightId;
    operationDuration = duration;
    timeLeft = duration;
    currentState = 1;
}

void Airplane::clearFlight() {
    currentFlightId = "";
    timeLeft = 0;
    currentState = 0;
}

bool Airplane::canTakeTask() const {
    return currentState == 0;
}

void Airplane::update(int deltaMinutes) {
    if (currentState == 1) {
        timeLeft -= deltaMinutes;
        if (timeLeft <= 0) {
            clearFlight();
        }
    }
}

void Airplane::print(ostream& os) const {
    os << "Airplane: " << name << " [" << aircraftType << "] "
       << "by " << Airline::airlineIdToString(airlineId) << endl;
    os << "  Capacity: " << passengerCapacity << endl;
    os << "  State: " << (currentState == 0 ? "FREE" : "BUSY") << endl;
    if (currentState == 1) {
        os << "  Flight: " << currentFlightId << endl;
        os << "  Time left: " << timeLeft << " min" << endl;
    }
}

ostream& operator<<(ostream& os, const Airplane& plane) {
    plane.print(os);
    return os;
}