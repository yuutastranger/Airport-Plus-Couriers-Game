#include "CrashEvent.h"

#include <stdexcept>

#include "../Logic/AirportEngine.h"

using namespace std;

CrashEvent::CrashEvent(int minute, const string& flightNumber, int closureMinutes) :
    Event(minute), flightNumber(flightNumber), closureMinutes(closureMinutes) {
    if (flightNumber.empty()) {
        throw invalid_argument("Crash event requires a flight number");
    }
    if (closureMinutes <= 0) {
        throw invalid_argument("Crash closure duration must be positive");
    }
}

const char* CrashEvent::getName() const {
    return "Runway accident";
}

bool CrashEvent::apply(AirportEngine& engine, int currentMinute) {
    return engine.getDispatcher().interruptOperation(flightNumber, currentMinute,
                                                      closureMinutes, getName());
}
