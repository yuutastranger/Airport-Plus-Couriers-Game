#pragma once

#include "Event.h"

class DroneEvent : public Event {
private:
    int runwayNumber;
    int durationMinutes;

public:
    DroneEvent(int minute, int runwayNumber, int durationMinutes);

    const char* getName() const override;
    bool apply(AirportEngine& engine, int currentMinute) override;
};
