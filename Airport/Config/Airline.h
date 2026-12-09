#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include "Location.h"
#include "../../CoreEngine/Randomizer.h"  

using namespace std;

// Типы авиакомпаний
enum class AirlineType {
    FLAG_CARRIER,     // Флагманский перевозчик (Aeroflot, Emirates)
    LOW_COST,         // Лоукостер (Pobeda, Ryanair)
    CHARTER,          // Чартерный (Jet2Holidays)
    INTERNATIONAL     // Международный (Singapore, Turkish, Qatar, United, American)
};

// Типы авиакомпаний (для enum)
enum class AirlineID {
    AEROFLOT,
    EMIRATES,
    POBEDA,
    SINGAPORE,
    TURKISH,
    RYANAIR,
    JET2,
    UNITED,
    QATAR,
    AMERICAN
};

// Данные авиакомпании
struct AirlineData {
    string name;              // полное название
    string code;              // код IATA
    string callsign;          // позывной для радио
    string country;
    AirlineType type;
    LocationType hubLocation; // базовая локация авиакомпании
    
    // Характеристики (влияют на поведение в симуляции)
    double delayChance;       // шанс задержки ,лоукостеры чаще задерживаются
    int avgTurnaroundTime;    // среднее время turnaround в минуты
};

// Класс для работы с авиакомпаниями
class Airline {
private:
    AirlineID id;
    AirlineData data;

public:
    // Конструкторы
    Airline();
    Airline(AirlineID airlineId);

    // Геттеры
    AirlineID getId() const { return id; }
    string getName() const { return data.name; }
    string getCode() const { return data.code; }
    string getCallsign() const { return data.callsign; }
    string getCountry() const { return data.country; }
    AirlineType getType() const { return data.type; }
    LocationType getHubLocation() const { return data.hubLocation; }
    double getDelayChance() const { return data.delayChance; }
    int getAvgTurnaroundTime() const { return data.avgTurnaroundTime; }

    // Статические методы
    static AirlineData getAirlineData(AirlineID id);
    static vector<AirlineID> getAllAirlineIds();
    static string airlineIdToString(AirlineID id);
    static string airlineTypeToString(AirlineType type);
    
    // Получить авиакомпании, которые базируются в конкретной локации
    static vector<AirlineID> getAirlinesByLocation(LocationType location);
    
    // Получить случайную авиакомпанию (для генерации рейсов)
    // preferLocal = true и
    static AirlineID getRandomAirline(LocationType location, bool preferLocal = true);

    // Вывод
    void print();
    friend ostream& operator<<(ostream& os, const Airline& airline);
};

// Исключение для невалидной авиакомпании
class AirlineError : public runtime_error {
public:
    AirlineError(const string& msg) : runtime_error(msg) {}
};