#pragma once

#include "Event.h"

class TerrorEvent : public Event {
private:
    int durationMinutes;

public:
    TerrorEvent(int minute, int durationMinutes);

    const char* getName() const override;
    bool apply(AirportEngine& engine, int currentMinute) override;
};
