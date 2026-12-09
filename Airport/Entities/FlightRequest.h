#pragma once
#include <string>
#include <iostream>
#include <stdexcept>
#include "../../CoreEngine/Request.h"
#include "../Config/Airline.h"

using namespace std;

enum class FlightOperation {
    TAKEOFF,
    LANDING
};

enum class FlightStatus {
    SCHEDULED,       // по расписанию, ещё не готов
    READY,           // готов к операции
    QUEUED,          // в очереди
    IN_PROGRESS,     // выполняется (на полосе)
    COMPLETED,       // завершена
    DELAYED,         // задержан
    CANCELLED        // отменён
};

class FlightRequest : public Request {
private:
    string flightNumber;           // номер рейса (SU102)
    FlightOperation operation;     // взлёт или посадка
    FlightStatus status;
    
    int scheduledTime;             // время по расписанию (минуты от начала суток)
    int actualReadyTime;           // фактическое время готовности (с отклонением)
    int startTime;                 // когда началась операция
    int finishTime;                // когда закончилась
    
    int delayMinutes;              // итоговая задержка
    string delayReason;            // причина задержки
    
    AirlineID airlineId;           // авиакомпания
    string aircraftType;           // тип самолёта (B737, A320...)
    int operationDuration;         // длительность операции на полосе (минуты)

public:
    // конструкторы
    FlightRequest();
    FlightRequest(string flightNum, FlightOperation op, int scheduledTime,
                  AirlineID airline, string aircraftType, int duration);

    // геттеры
    string getFlightNumber() const { return flightNumber; }
    FlightOperation getOperation() const { return operation; }
    FlightStatus getStatus() const { return status; }
    int getScheduledTime() const { return scheduledTime; }
    int getActualReadyTime() const { return actualReadyTime; }
    int getStartTime() const { return startTime; }
    int getFinishTime() const { return finishTime; }
    int getDelayMinutes() const { return delayMinutes; }
    string getDelayReason() const { return delayReason; }
    AirlineID getAirlineId() const { return airlineId; }
    string getAircraftType() const { return aircraftType; }
    int getOperationDuration() const { return operationDuration; }

    // сеттеры
    void setStatus(FlightStatus s) { status = s; }
    void setActualReadyTime(int time) { actualReadyTime = time; }
    void setStartTime(int time) { startTime = time; }
    void setFinishTime(int time) { finishTime = time; }
    void setDelay(int minutes, const string& reason);
    void setOperationDuration(int duration) { operationDuration = duration; }

    // расчётные методы
    bool isReady(int currentTime) const;
    int calculateDelay() const;
    bool isOverdue(int currentTime) const;

    // вывод
    void print(ostream& os) const override;
    friend ostream& operator<<(ostream& os, const FlightRequest& req);

    static string operationToString(FlightOperation op);
    static string statusToString(FlightStatus status);
};

class FlightRequestError : public runtime_error {
public:
    FlightRequestError(const string& msg) : runtime_error(msg) {}
};