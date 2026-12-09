#include "Airline.h"
#include <iostream>

// Конструктор по умолчанию (Aeroflot)
Airline::Airline() : id(AirlineID::AMERICAN) {
    data = getAirlineData(id);
}

// Конструктор с ID
Airline::Airline(AirlineID airlineId) : id(airlineId) {
    data = getAirlineData(id);
}

// Получение данных авиакомпании по ID
AirlineData Airline::getAirlineData(AirlineID id) {
    AirlineData al;
    
    switch (id) {
        case AirlineID::AEROFLOT:
            al.name = "Aeroflot Russian Airlines";
            al.code = "SU";
            al.callsign = "AEROFLOT";
            al.country = "Russia";
            al.type = AirlineType::FLAG_CARRIER;
            al.hubLocation = LocationType::MOSCOW;
            al.delayChance = 0.08;         // 8%
            al.avgTurnaroundTime = 60;
            break;
            
        case AirlineID::EMIRATES:
            al.name = "Emirates Airlines";
            al.code = "EK";
            al.callsign = "EMIRATES";
            al.country = "UAE";
            al.type = AirlineType::INTERNATIONAL;
            al.hubLocation = LocationType::ABU_DHABI;
            al.delayChance = 0.05;         // 5%
            al.avgTurnaroundTime = 75;
            break;
            
        case AirlineID::POBEDA:
            al.name = "Pobeda";
            al.code = "DP";
            al.callsign = "POBEDA";
            al.country = "Russia";
            al.type = AirlineType::LOW_COST;
            al.hubLocation = LocationType::MOSCOW;
            al.delayChance = 0.15;         // 15% (лоукостеры чаще задерживаются)
            al.avgTurnaroundTime = 40;     // но быстрее turnaround
            break;
            
        case AirlineID::SINGAPORE:
            al.name = "Singapore Airlines";
            al.code = "SQ";
            al.callsign = "SINGAPORE";
            al.country = "Singapore";
            al.type = AirlineType::INTERNATIONAL;
            al.hubLocation = LocationType::SHANGHAI; // ближайший хаб из наших
            al.delayChance = 0.04;         // 4% (очень пунктуальные)
            al.avgTurnaroundTime = 70;
            break;
            
        case AirlineID::TURKISH:
            al.name = "Turkish Airlines";
            al.code = "TK";
            al.callsign = "TURKAIR";
            al.country = "Turkey";
            al.type = AirlineType::INTERNATIONAL;
            al.hubLocation = LocationType::PARIS; // для простоты — европейский хаб
            al.delayChance = 0.07;         // 7%
            al.avgTurnaroundTime = 65;
            break;
            
        case AirlineID::RYANAIR:
            al.name = "Ryanair";
            al.code = "FR";
            al.callsign = "RYANAIR";
            al.country = "Ireland";
            al.type = AirlineType::LOW_COST;
            al.hubLocation = LocationType::LONDON;
            al.delayChance = 0.18;         // 18% (часто задерживаются)
            al.avgTurnaroundTime = 35;     // очень быстрый turnaround
            break;
            
        case AirlineID::JET2:
            al.name = "Jet2Holidays Airlines";
            al.code = "LS";
            al.callsign = "CHANNEX";
            al.country = "UK";
            al.type = AirlineType::CHARTER;
            al.hubLocation = LocationType::LONDON;
            al.delayChance = 0.10;         // 10%
            al.avgTurnaroundTime = 55;
            break;
            
        case AirlineID::UNITED:
            al.name = "United Airlines";
            al.code = "UA";
            al.callsign = "UNITED";
            al.country = "USA";
            al.type = AirlineType::INTERNATIONAL;
            al.hubLocation = LocationType::LOS_ANGELES;
            al.delayChance = 0.09;         // 9%
            al.avgTurnaroundTime = 65;
            break;
            
        case AirlineID::QATAR:
            al.name = "Qatar Airways";
            al.code = "QR";
            al.callsign = "QATARI";
            al.country = "Qatar";
            al.type = AirlineType::INTERNATIONAL;
            al.hubLocation = LocationType::ABU_DHABI; // ближний хаб
            al.delayChance = 0.05;         // 5% (очень пунктуальные)
            al.avgTurnaroundTime = 70;
            break;
            
        case AirlineID::AMERICAN:
            al.name = "American Airlines";
            al.code = "AA";
            al.callsign = "AMERICAN";
            al.country = "USA";
            al.type = AirlineType::FLAG_CARRIER;
            al.hubLocation = LocationType::LOS_ANGELES;
            al.delayChance = 0.08;         // 8%
            al.avgTurnaroundTime = 60;
            break;
            
        default:
            throw AirlineError("Invalid airline ID");
    }
    
    return al;
}

// Получить все ID авиакомпаний
vector<AirlineID> Airline::getAllAirlineIds() {
    return {
        AirlineID::AEROFLOT,
        AirlineID::EMIRATES,
        AirlineID::POBEDA,
        AirlineID::SINGAPORE,
        AirlineID::TURKISH,
        AirlineID::RYANAIR,
        AirlineID::JET2,
        AirlineID::UNITED,
        AirlineID::QATAR,
        AirlineID::AMERICAN
    };
}

// Преобразование ID в строку
string Airline::airlineIdToString(AirlineID id) {
    switch (id) {
        case AirlineID::AEROFLOT: 
            return "Aeroflot";
        case AirlineID::EMIRATES: 
            return "Emirates";
        case AirlineID::POBEDA: 
            return "Pobeda";
        case AirlineID::SINGAPORE: 
            return "Singapore Airlines";
        case AirlineID::TURKISH: 
            return "Turkish Airlines";
        case AirlineID::RYANAIR:   
            return "Ryanair";
        case AirlineID::JET2: 
            return "Jet2Holidays";
        case AirlineID::UNITED: 
            return "United Airlines";
        case AirlineID::QATAR: 
            return "Qatar Airways";
        case AirlineID::AMERICAN: 
            return "American Airlines";
        default: return "Unknown";
    }
}

// Преобразование типа в строку
string Airline::airlineTypeToString(AirlineType type) {
    switch (type) {
        case AirlineType::FLAG_CARRIER: 
            return "Flag Carrier";
        case AirlineType::LOW_COST: 
            return "Low Cost";
        case AirlineType::CHARTER: 
            return "Charter";
        case AirlineType::INTERNATIONAL: 
            return "International";
        default: 
            return "Unknown";
    }
}

// Получить авиакомпании, базирующиеся в конкретной локации
vector<AirlineID> Airline::getAirlinesByLocation(LocationType location) {
    vector<AirlineID> result;
    for (AirlineID id : getAllAirlineIds()) {
        AirlineData data = getAirlineData(id);
        if (data.hubLocation == location) {
            result.push_back(id);
        }
    }
    return result;
}

// Получить случайную авиакомпанию 
AirlineID Airline::getRandomAirline(LocationType location, bool preferLocal) {
    vector<AirlineID> local = getAirlinesByLocation(location);
    vector<AirlineID> all = getAllAirlineIds();
    
    // Создаём временный рандомайзер 
    Randomizer randomizer(0);
    
    // Если preferLocal = true, то с шансом 70% выбираем местную авиакомпанию
    if (preferLocal && !local.empty() && randomizer.checkChance(0.70)) {
        int index = randomizer.getInt(0, local.size() - 1);
        return local[index];
    }
    
    // Иначе выбираем из всех
    int index = randomizer.getInt(0, all.size() - 1);
    return all[index];
}

// Вывод информации об авиакомпании
void Airline::print() {
    cout << "    " << data.name << " [" << data.code << "]    " << endl;
    cout << "Callsign: " << data.callsign << endl;
    cout << "Country: " << data.country << endl;
    cout << "Type: " << airlineTypeToString(data.type) << endl;
    cout << "Hub: " << Location::locationTypeToString(data.hubLocation) << endl;
    cout << "Delay chance: " << (data.delayChance * 100) << "%" << endl;
    cout << "Avg turnaround: " << data.avgTurnaroundTime << " min" << endl;
}

// Перегрузка оператора вывода
ostream& operator<<(ostream& os, const Airline& airline) {
    os << airline.data.name << " [" << airline.data.code << "]";
    return os;
}