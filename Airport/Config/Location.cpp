#include "Location.h"
#include <iostream>

// Конструктор по умолчанию (Los Angeles)
Location::Location() : type(LocationType::LOS_ANGELES) {
    data = getLocationData(type);
}

// Конструктор с типом локации
Location::Location(LocationType locType) : type(locType) {
    data = getLocationData(type);
}

// Получение данных локации по типу
LocationData Location::getLocationData(LocationType type) {
    LocationData loc;
    
    switch (type) {
        case LocationType::LOS_ANGELES:
            loc.name = "Los Angeles";
            loc.country = "USA";
            loc.code = "LAX";
            loc.timezone = -8;
            loc.rainChance = 0.05;        // 5%
            loc.fogChance = 0.03;         // 3%
            loc.snowChance = 0.00;        // 0%
            loc.sandstormChance = 0.00;   // 0%
            break;
            
        case LocationType::ABU_DHABI:
            loc.name = "Abu Dhabi";
            loc.country = "UAE";
            loc.code = "AUH";
            loc.timezone = 4;
            loc.rainChance = 0.02;        // 2%
            loc.fogChance = 0.01;         // 1%
            loc.snowChance = 0.00;        // 0%
            loc.sandstormChance = 0.05;   // 5% (песчаные бури)
            break;
            
        case LocationType::MOSCOW:
            loc.name = "Moscow";
            loc.country = "Russia";
            loc.code = "SVO";
            loc.timezone = 3;
            loc.rainChance = 0.15;        // 15%
            loc.fogChance = 0.10;         // 10%
            loc.snowChance = 0.20;        // 20% (много снега зимой)
            loc.sandstormChance = 0.00;   // 0%
            break;
            
        case LocationType::PARIS:
            loc.name = "Paris";
            loc.country = "France";
            loc.code = "CDG";
            loc.timezone = 1;
            loc.rainChance = 0.12;        // 12%
            loc.fogChance = 0.08;         // 8%
            loc.snowChance = 0.05;        // 5%
            loc.sandstormChance = 0.00;   // 0%
            break;
            
        case LocationType::SHANGHAI:
            loc.name = "Shanghai";
            loc.country = "China";
            loc.code = "PVG";
            loc.timezone = 8;
            loc.rainChance = 0.10;        // 10%
            loc.fogChance = 0.15;         // 15% (много туманов)
            loc.snowChance = 0.02;        // 2%
            loc.sandstormChance = 0.03;   // 3%
            break;
            
        case LocationType::LONDON:
            loc.name = "London";
            loc.country = "UK";
            loc.code = "LHR";
            loc.timezone = 0;
            loc.rainChance = 0.20;        // 20% (дождливый город)
            loc.fogChance = 0.12;         // 12%
            loc.snowChance = 0.03;        // 3%
            loc.sandstormChance = 0.00;   // 0%
            break;
            
        default:
            throw LocationError("Invalid location type");
    }
    
    return loc;
}

// Получить все типы локаций
vector<LocationType> Location::getAllLocationTypes() {
    return {
        LocationType::LOS_ANGELES,
        LocationType::ABU_DHABI,
        LocationType::MOSCOW,
        LocationType::PARIS,
        LocationType::SHANGHAI,
        LocationType::LONDON
    };
}

// Преобразование типа в строку
string Location::locationTypeToString(LocationType type) {
    switch (type) {
        case LocationType::LOS_ANGELES: return "Los Angeles";
        case LocationType::ABU_DHABI: return "Abu Dhabi";
        case LocationType::MOSCOW: return "Moscow";
        case LocationType::PARIS: return "Paris";
        case LocationType::SHANGHAI: return "Shanghai";
        case LocationType::LONDON: return "London";
        default: return "Unknown";
    }
}

// Вывод информации о локации
void Location::print() const {
    cout << "    " << data.name << " (" << data.code << "), " << data.country << "    " << endl;
    cout << "Timezone: UTC" << (data.timezone >= 0 ? "+" : "") << data.timezone << endl;
    cout << "Weather conditions:" << endl;
    cout << "  Rain: " << (data.rainChance * 100) << "%" << endl;
    cout << "  Fog: " << (data.fogChance * 100) << "%" << endl;
    cout << "  Snow: " << (data.snowChance * 100) << "%" << endl;
    if (data.sandstormChance > 0) {
        cout << "  Sandstorm: " << (data.sandstormChance * 100) << "%" << endl;
    }
    cout << "  Total bad weather: " << (data.getTotalBadWeatherChance() * 100) << "%" << endl;
}

// Перегрузка оператора вывода
ostream& operator<<(ostream& os, const Location& loc) {
    os << loc.data.name << " (" << loc.data.code << "), " << loc.data.country;
    return os;
}