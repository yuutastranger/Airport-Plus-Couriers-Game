#include "WeatherEvent.h"

#include <stdexcept>

#include "../Logic/AirportEngine.h"

using namespace std;

WeatherEvent::WeatherEvent(int minute, WeatherType type, int durationMinutes) :
    Event(minute), type(type), durationMinutes(durationMinutes) {
    if (durationMinutes <= 0) {
        throw invalid_argument("Weather event duration must be positive");
    }
}

const char* WeatherEvent::getName() const {
    switch (type) {
        case WeatherType::RAIN:
            return "Heavy rain";
        case WeatherType::FOG:
            return "Fog";
        case WeatherType::SNOW:
            return "Snow";
        case WeatherType::SANDSTORM:
            return "Sandstorm";
        default:
            return "Bad weather";
    }
}

bool WeatherEvent::apply(AirportEngine& engine, int) {
    // Закрываем одну свободную полосу. Занятые полосы и полосы на интервале безопасности пропускаем.
    for (Runway* runway : engine.getDispatcher().getRunways()) {
        if (runway -> isFree()) {
            runway -> close(durationMinutes, getName());
            return true;
        }
    }

    return false;
}
