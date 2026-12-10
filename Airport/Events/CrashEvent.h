#pragma once

#include <string>

#include "Event.h"

using namespace std;

class CrashEvent : public Event {
private:
    string flightNumber;
    int closureMinutes;

public:
    CrashEvent(int minute, const string& flightNumber, int closureMinutes);

    const char* getName() const override;
    bool apply(AirportEngine& engine, int currentMinute) override;
};
