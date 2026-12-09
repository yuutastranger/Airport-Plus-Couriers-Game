#pragma once
#include <string>
#include <iostream>
#include <stdexcept>
#include "Location.h"
#include "Airline.h"

using namespace std;

// Структура для хранения шансов событий
struct EventChances {
    double fuelDelayChance;       // задержка из-за загрузки топлива
    double droneAttackChance;     // атака дронов (на день)
    double terrorChance;          // террористическая угроза (за тик)
    double crashChance;           // авария при взлёте/посадке (за операцию)
    double scheduledEventChance;  // общая вероятность любого события по расписанию (~8-10%)
    
    // Погода берётся из Location, здесь не дублируем
};

// Структура для диапазона отклонений от расписания
struct DeviationRange {
    int minDeviation;             // минимальное отклонение (может быть отрицательным)
    int maxDeviation;             // максимальное отклонение
    double probability;           // вероятность попадания в этот диапазон
    
    DeviationRange() : minDeviation(0), maxDeviation(0), probability(0.0) {}
    DeviationRange(int min, int max, double prob) 
        : minDeviation(min), maxDeviation(max), probability(prob) {}
};

// Класс конфигурации аэропорта
class AirportConfig {
private:
    // Основные параметры
    Location location;
    int runwayCount;              // количество ВПП (2-10)
    int dispatcherStartHour;      // час начала работы диспетчера (0-23)
    int simulationStep;           // шаг моделирования в минутах (5-30)
    int simulationDays;           // количество дней моделирования (1-7)
    
    // Шансы событий
    EventChances events;
    
    // Диапазоны отклонений от расписания
    DeviationRange normalDeviation;    // обычный диапазон [-60, 120]
    DeviationRange extremeDeviation;   // экстремальный диапазон [-180, 360]

public:
    // Конструкторы
    AirportConfig();
    AirportConfig(LocationType locType, int runways, int startHour, 
                  int step = 10, int days = 1);

    //Геттеры основных параметров
    Location& getLocation() { return location; }
    const Location& getLocation() const { return location; }
    int getRunwayCount() const { return runwayCount; }
    int getDispatcherStartHour() const { return dispatcherStartHour; }
    int getSimulationStep() const { return simulationStep; }
    int getSimulationDays() const { return simulationDays; }

    //  Геттеры шансов событий 
    const EventChances& getEventChances() const { return events; }
    double getFuelDelayChance() const { return events.fuelDelayChance; }
    double getDroneAttackChance() const { return events.droneAttackChance; }
    double getTerrorChance() const { return events.terrorChance; }
    double getCrashChance() const { return events.crashChance; }
    double getScheduledEventChance() const { return events.scheduledEventChance; }

    // Геттеры диапазонов отклонений 
    const DeviationRange& getNormalDeviation() const { return normalDeviation; }
    const DeviationRange& getExtremeDeviation() const { return extremeDeviation; }

    // Сеттеры с валидацией 
    void setRunwayCount(int count);
    void setDispatcherStartHour(int hour);
    void setSimulationStep(int step);
    void setSimulationDays(int days);
    void setLocation(LocationType locType);
    void setEventChances(const EventChances& chances);
    void setNormalDeviation(int min, int max, double prob);
    void setExtremeDeviation(int min, int max, double prob);

   
    void validate() const;
    bool isValid() const;

    // Получить общее количество минут симуляции
    int getTotalSimulationMinutes() const;
    
    // Получить час окончания работы диспетчера (по умолчанию +17 часов от старта)
    int getDispatcherEndHour() const;
    
    // Получить суммарный шанс плохой погоды для текущей локации
    double getTotalBadWeatherChance() const;

    //Установить стандартные значения по ТЗ
    void applyDefaultEventChances();
    void applyDefaultDeviations();

    // Вывод
    void print();
    void printEventChances() const;
    void printDeviationRanges() const;
    friend ostream& operator<<(ostream& os, const AirportConfig& config);
};

// Исключения для валидации конфига
class ConfigError : public runtime_error {
public:
    ConfigError(const string& msg) : runtime_error(msg) {}
};