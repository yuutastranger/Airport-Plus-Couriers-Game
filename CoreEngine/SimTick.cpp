#include "SimTick.h"


SimClock::SimClock(int startH, int endH, int step, int days) {
    currentMinute = startH * 60;
    dayNumber = 1;
    stepMinutes = step;
    startMinute = startH * 60;
    endMinute = endH * 60;
    totalDays = days;
    absoluteMinute = 0;
}

void SimClock::tick() {
    currentMinute += stepMinutes;
    absoluteMinute += stepMinutes;

    // если вышли за пределы суток
    if (currentMinute >= 24 * 60) {
        currentMinute -= 24 * 60;
        dayNumber++;
    }
}

int SimClock::getCurrentMinute() {
    return currentMinute;
}

int SimClock::getDayNumber() {
    return dayNumber;
}

int SimClock::getStep() {
    return stepMinutes;
}

int SimClock::getAbsoluteMinute() {
    return absoluteMinute;
}

string SimClock::formatTime() const{
    int h = currentMinute / 60;
    int m = currentMinute % 60;
    string hourStr = (h < 10) ? "0" + to_string(h) : to_string(h);
    string minStr = (m < 10) ? "0" + to_string(m) : to_string(m);
    return "Day " + to_string(dayNumber) + " " + hourStr + ":" + minStr;
}

bool SimClock::isWorkingHours() {
    return currentMinute >= startMinute && currentMinute < endMinute;
}

bool SimClock::isFinished() {
    return dayNumber > totalDays;
}

void SimClock::reset(int startH, int endH, int days) {
    currentMinute = startH * 60;
    dayNumber = 1;
    startMinute = startH * 60;
    endMinute = endH * 60;
    totalDays = days;
    absoluteMinute = 0;
}