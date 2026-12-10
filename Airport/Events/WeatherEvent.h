#pragma once

#include "Event.h"

enum class WeatherType {
    RAIN,
    FOG,
    SNOW,
    SANDSTORM
};

class WeatherEvent : public Event {
private:
    WeatherType type;
    int durationMinutes;

public:
    WeatherEvent(int minute, WeatherType type, int durationMinutes);

    const char* getName() const override;
    bool apply(AirportEngine& engine, int currentMinute) override;
};
