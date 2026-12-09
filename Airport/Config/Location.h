#pragma once
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

// Типы локаций аэропортов
enum class LocationType {
    LOS_ANGELES,    // США - мало плохой погоды
    ABU_DHABI,      // ОАЭ - жара, песок
    MOSCOW,         // Россия - снег, туман
    PARIS,          // Франция - умеренно
    SHANGHAI,       // Китай - туманы
    LONDON          // Великобритания - дожди
};

// Данные локации
struct LocationData {
    string name;
    string country;
    string code;            // код аэропорта (LAX, AUH, SVO, CDG, PVG, LHR)
    int timezone;           // часовой пояс (UTC)
    
    // Шансы погодных условий (от 0.0 до 1.0)
    double rainChance;
    double fogChance;
    double snowChance;
    double sandstormChance; // актуально для пустынных регионов
    
    // Общая вероятность плохой погоды (сумма всех)
    double getTotalBadWeatherChance() const {
        return rainChance + fogChance + snowChance + sandstormChance;
    }
};

// Класс для работы с локациями
class Location {
private:
    LocationType type;
    LocationData data;

public:
    // Конструкторы
    Location();
    Location(LocationType locType);

    // Геттеры
    LocationType getType() const { return type; }
    string getName() const { return data.name; }
    string getCountry() const { return data.country; }
    string getCode() const { return data.code; }
    int getTimezone() const { return data.timezone; }
    
    // Геттеры шансов погоды
    double getRainChance() const { return data.rainChance; }
    double getFogChance() const { return data.fogChance; }
    double getSnowChance() const { return data.snowChance; }
    double getSandstormChance() const { return data.sandstormChance; }
    double getTotalBadWeatherChance() const { return data.getTotalBadWeatherChance(); }

    // Статические методы для получения данных
    static LocationData getLocationData(LocationType type);
    static vector<LocationType> getAllLocationTypes();
    static string locationTypeToString(LocationType type);
    
    // Вывод
    void print() const;
    friend ostream& operator<<(ostream& os, const Location& loc);
};

// Исключение для невалидной локации
class LocationError : public runtime_error {
public:
    LocationError(const string& msg) : runtime_error(msg) {}
};