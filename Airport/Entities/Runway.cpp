#include <iostream>
#include "Runway.h"
using namespace std;

// Конструкторы

Runway::Runway() : 
    Resource("Runway", 1),
    runwayNumber(1),
    type(RunwayType::UNIVERSAL),
    status(RunwayStatus::FREE),
    timeLeftOccupied(0),
    cooldownTimeLeft(0),
    closureTimeLeft(0),
    safetyInterval(3),
    currentOperation(OperationType::TAKEOFF),
    currentFlightId(""),
    closureReason("") {
}

Runway::Runway(int number, RunwayType runwayType, int safetyInterval)
    : Resource("Runway " + to_string(number), 1),
      runwayNumber(number),
      type(runwayType),
      status(RunwayStatus::FREE),
      timeLeftOccupied(0),
      cooldownTimeLeft(0),
      closureTimeLeft(0),
      safetyInterval(safetyInterval),
      currentOperation(OperationType::TAKEOFF),
      currentFlightId(""),
      closureReason("") {
    if (number < 1 || number > 20) {
        throw RunwayError("Runway number must be between 1 and 20");
    }
    if (safetyInterval < 0 || safetyInterval > 30) {
        throw RunwayError("Safety interval must be between 0 and 30 minutes");
    }
}

// Проверки состояния

bool Runway::isFree() const {
    return status == RunwayStatus::FREE;
}

// Переименован метод, чтобы не конфликтовал с полем Resource::isOccupied
bool Runway::isRunwayOccupied() const {
    return status == RunwayStatus::OCCUPIED;
}

bool Runway::isOnCooldown() const {
    return status == RunwayStatus::COOLDOWN;
}

bool Runway::isClosed() const {
    return status == RunwayStatus::CLOSED || status == RunwayStatus::MAINTENANCE;
}

bool Runway::isAvailable() const {
    return status == RunwayStatus::FREE || status == RunwayStatus::COOLDOWN;
}

bool Runway::canAccept(OperationType operation) const {
    if (isClosed() || isRunwayOccupied()) {
        return false;
    }
    
    switch (type) {
        case RunwayType::TAKEOFF:
            return operation == OperationType::TAKEOFF;
        case RunwayType::LANDING:
            return operation == OperationType::LANDING;
        case RunwayType::UNIVERSAL:
            return true;
        default:
            return false;
    }
}

// Сеттеры 

void Runway::setSafetyInterval(int interval) {
    if (interval < 0 || interval > 30) {
        throw RunwayError("Safety interval must be between 0 and 30 minutes");
    }
    safetyInterval = interval;
}

// Основные операции

bool Runway::occupyForTakeoff(const string& flightId, int durationMinutes) {
    if (!canAccept(OperationType::TAKEOFF)) {
        return false;
    }
    
    status = RunwayStatus::OCCUPIED;
    occupy();  // вызывает Resource::occupy(), который делает isOccupied = true
    currentOperation = OperationType::TAKEOFF;
    currentFlightId = flightId;
    timeLeftOccupied = durationMinutes;
    
    return true;
}

bool Runway::occupyForLanding(const string& flightId, int durationMinutes) {
    if (!canAccept(OperationType::LANDING)) {
        return false;
    }
    
    status = RunwayStatus::OCCUPIED;
    occupy();  // вызывает Resource::occupy()
    currentOperation = OperationType::LANDING;
    currentFlightId = flightId;
    timeLeftOccupied = durationMinutes;
    
    return true;
}

void Runway::release() {
    if (status != RunwayStatus::OCCUPIED) {
        return;
    }
    
    currentFlightId = "";
    timeLeftOccupied = 0;
    
    if (safetyInterval > 0) {
        status = RunwayStatus::COOLDOWN;
        cooldownTimeLeft = safetyInterval;
    } else {
        status = RunwayStatus::FREE;
        Resource::isOccupied = false;  // явное обращение к полю базового класса
    }
}

void Runway::close(int minutes, const string& reason) {
    if (minutes <= 0) {
        throw RunwayError("Closure time must be positive");
    }
    
    if (status == RunwayStatus::OCCUPIED) {
        currentFlightId = "";
        timeLeftOccupied = 0;
    }
    
    status = RunwayStatus::CLOSED;
    Resource::isOccupied = false;  // явное обращение к полю базового класса
    closureTimeLeft = minutes;
    closureReason = reason;
}

void Runway::open() {
    if (status == RunwayStatus::CLOSED || status == RunwayStatus::MAINTENANCE) {
        status = RunwayStatus::FREE;
        closureTimeLeft = 0;
        closureReason = "";
    }
}

void Runway::setMaintenance(int minutes) {
    if (minutes <= 0) {
        throw RunwayError("Maintenance time must be positive");
    }
    
    if (status == RunwayStatus::OCCUPIED) {
        currentFlightId = "";
        timeLeftOccupied = 0;
    }
    
    status = RunwayStatus::MAINTENANCE;
    Resource::isOccupied = false;  // явное обращение к полю базового класса
    closureTimeLeft = minutes;
    closureReason = "Maintenance";
}

//  Обновление состояния 

void Runway::update(int deltaMinutes) {
    switch (status) {
        case RunwayStatus::OCCUPIED:
            timeLeftOccupied -= deltaMinutes;
            if (timeLeftOccupied <= 0) {
                release();
            }
            break;
            
        case RunwayStatus::COOLDOWN:
            cooldownTimeLeft -= deltaMinutes;
            if (cooldownTimeLeft <= 0) {
                status = RunwayStatus::FREE;
                Resource::isOccupied = false;  // явное обращение к полю базового класса
                cooldownTimeLeft = 0;
            }
            break;
            
        case RunwayStatus::CLOSED:
        case RunwayStatus::MAINTENANCE:
            closureTimeLeft -= deltaMinutes;
            if (closureTimeLeft <= 0) {
                open();
            }
            break;
            
        case RunwayStatus::FREE:
            break;
    }
}

// Вывод 

void Runway::print(ostream& os) const {
    os << "Runway " << runwayNumber << " [" << runwayTypeToString(type) << "]" << endl;
    os << "  Status: " << runwayStatusToString(status) << endl;
    
    if (status == RunwayStatus::OCCUPIED) {
        os << "  Flight: " << currentFlightId << endl;
        os << "  Operation: " << operationTypeToString(currentOperation) << endl;
        os << "  Time left: " << timeLeftOccupied << " min" << endl;
    }
    else if (status == RunwayStatus::COOLDOWN) {
        os << "  Cooldown: " << cooldownTimeLeft << " min" << endl;
    }
    else if (status == RunwayStatus::CLOSED || status == RunwayStatus::MAINTENANCE) {
        os << "  Reason: " << closureReason << endl;
        os << "  Time left: " << closureTimeLeft << " min" << endl;
    }
    else if (status == RunwayStatus::FREE) {
        os << "  Ready for: ";
        if (type == RunwayType::UNIVERSAL) {
            os << "takeoff/landing";
        } else {
            os << runwayTypeToString(type);
        }
        os << endl;
    }
}

ostream& operator<<(ostream& os, const Runway& runway) {
    runway.print(os);
    return os;
}

//  Преобразование enum в строку

string Runway::runwayTypeToString(RunwayType type) {
    switch (type) {
        case RunwayType::TAKEOFF: return "Takeoff";
        case RunwayType::LANDING: return "Landing";
        case RunwayType::UNIVERSAL: return "Universal";
        default: return "Unknown";
    }
}

string Runway::runwayStatusToString(RunwayStatus status) {
    switch (status) {
        case RunwayStatus::FREE: return "FREE";
        case RunwayStatus::OCCUPIED: return "OCCUPIED";
        case RunwayStatus::COOLDOWN: return "COOLDOWN";
        case RunwayStatus::MAINTENANCE: return "MAINTENANCE";
        case RunwayStatus::CLOSED: return "CLOSED";
        default: return "UNKNOWN";
    }
}

string Runway::operationTypeToString(OperationType type) {
    switch (type) {
        case OperationType::TAKEOFF: return "Takeoff";
        case OperationType::LANDING: return "Landing";
        default: return "Unknown";
    }
}