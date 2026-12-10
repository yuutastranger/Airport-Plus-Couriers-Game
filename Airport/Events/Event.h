#pragma once

#include <stdexcept>
using namespace std;

class AirportEngine;

// Событие, которое менеджер передаёт модели один раз
class Event {
private:
    int scheduledMinute; // сквозная минута, как в AirportEngine

protected:
    explicit Event(int minute) : scheduledMinute(minute) {
        if (minute < 0) {
            throw invalid_argument("Event minute cannot be negative");
        }
    }

public:
    virtual ~Event() = default;

    int getScheduledMinute() const { return scheduledMinute; }

    virtual const char* getName() const = 0;

    // currentMinute — фактическое время обработки события.
    // true — событие изменило состояние модели, false — применить его не удалось.
    virtual bool apply(AirportEngine& engine, int currentMinute) = 0;
};
