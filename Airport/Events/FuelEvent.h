#pragma once

#include <string>

#include "Event.h"

using namespace std;

class FuelEvent : public Event {
private:
    string flightNumber;
    int delayMinutes;

public:
    FuelEvent(int minute, const string& flightNumber, int delayMinutes);

    const char* getName() const override;
    bool apply(AirportEngine& engine, int currentMinute) override;
};
