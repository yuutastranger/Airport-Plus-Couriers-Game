#pragma once
#include <string>
#include <iostream>
#include <stdexcept>
#include "../../CoreEngine/Resource.h"

using namespace std;

// Тип взлётно-посадочной полосы
enum class RunwayType {
    TAKEOFF,    // только для взлёта
    LANDING,    // только для посадки
    UNIVERSAL   // универсальная (и взлёт, и посадка)
};

// Состояние полосы
enum class RunwayStatus {
    FREE,           // свободна
    OCCUPIED,       // занята (самолёт взлетает/садится)
    COOLDOWN,       // интервал безопасности после операции
    MAINTENANCE,    // на обслуживании
    CLOSED          // закрыта (погода, авария, теракт)
};

// Тип операции, для которой используется полоса
enum class OperationType {
    TAKEOFF,
    LANDING
};

// Класс взлётно-посадочной полосы
class Runway : public Resource {
private:
    // Основные характеристики
    int runwayNumber;               // номер полосы (1, 2, 3...)
    RunwayType type;                // тип (взлёт/посадка/универсальная)
    RunwayStatus status;            // текущее состояние
    
    // Таймеры
    int timeLeftOccupied;           // минут до освобождения (если занята)
    int cooldownTimeLeft;           // минут до окончания интервала безопасности
    int closureTimeLeft;            // минут до окончания закрытия (если закрыта)
    
    // Интервал безопасности между операциями (минуты)
    int safetyInterval;
    
    // Текущая операция
    OperationType currentOperation; // что сейчас происходит (взлёт/посадка)
    string currentFlightId;         // ID рейса на полосе (если занята)
    
    // Причина закрытия (для лога)
    string closureReason;

public:
    Runway();
    Runway(int number, RunwayType runwayType, int safetyInterval = 3);

    
    int getRunwayNumber() const { return runwayNumber; }
    RunwayType getType() const { return type; }
    RunwayStatus getStatus() const { return status; }
    int getTimeLeftOccupied() const { return timeLeftOccupied; }
    int getCooldownTimeLeft() const { return cooldownTimeLeft; }
    int getClosureTimeLeft() const { return closureTimeLeft; }
    int getSafetyInterval() const { return safetyInterval; }
    OperationType getCurrentOperation() const { return currentOperation; }
    string getCurrentFlightId() const { return currentFlightId; }
    string getClosureReason() const { return closureReason; }

    bool isFree() const;                    // свободна и готова к работе
    bool isRunwayOccupied() const;                // занята
    bool isOnCooldown() const;              // в интервале безопасности
    bool isClosed() const;                  // закрыта
    bool isAvailable() const;               // доступна (свободна или на cooldown)
    
    // Может ли принять операцию данного типа
    bool canAccept(OperationType operation) const;


    void setSafetyInterval(int interval);


    
    // Занять полосу для операции
    // Возвращает true, если удалось занять
    bool occupyForTakeoff(const string& flightId, int durationMinutes);
    bool occupyForLanding(const string& flightId, int durationMinutes);
    
    // Освободить полосу (начинается cooldown)
    void release();
    
    // Закрыть полосу на N минут (погода, авария и т.д.)
    void close(int minutes, const string& reason);
    
    // Открыть полосу (снять закрытие)
    void open();
    
    // Установить на обслуживание
    void setMaintenance(int minutes);

    void update(int deltaMinutes);

    
    void print(ostream& os) const override;
    friend ostream& operator<<(ostream& os, const Runway& runway);
    
    // Преобразование enum в строку
    static string runwayTypeToString(RunwayType type);
    static string runwayStatusToString(RunwayStatus status);
    static string operationTypeToString(OperationType type);
};

// Исключения для Runway
class RunwayError : public runtime_error {
public:
    RunwayError(const string& msg) : runtime_error(msg) {}
};