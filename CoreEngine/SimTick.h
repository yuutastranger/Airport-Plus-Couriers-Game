#pragma once
using namespace std;
#include <iostream>
#include <string>

class SimClock {
private:
    int currentMinute; // текущая минута суток 
    int dayNumber; // номер дня 
    int stepMinutes; // шаг моделирования в минутах
    int startMinute; // минута начала рабочего дня
    int endMinute; // минута конца рабочего дня
    int totalDays;
    int absoluteMinute; // абсолютное время от начала моделирования

public:
    SimClock();
    SimClock(int startH, int endH, int step, int days);

    void tick(); // тик времени
    int getCurrentMinute();// получить текущую минуту
    int getDayNumber(); // и тп
    int getStep();     
    int getAbsoluteMinute();            
    string formatTime() const; // "Day 1 09:30"
    bool isWorkingHours();  // в рабочее ли мы время
    bool isFinished();  // закончилось ли моделирование
    void reset(int startH, int endH, int days); // сбросить часы 
};