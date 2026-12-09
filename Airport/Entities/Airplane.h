#pragma once
#include <string>
#include <iostream>
#include <stdexcept>
#include "../../CoreEngine/Agent.h"
#include "../Config/Airline.h"

using namespace std;

class Airplane : public Agent {
private:
    string aircraftType;
    AirlineID airlineId;
    int passengerCapacity;
    string currentFlightId;
    int operationDuration;
    int timeLeft; 

public:
    Airplane();
    Airplane(string name, string type, AirlineID airline, int capacity);

    string getAircraftType() const { return aircraftType; }
    AirlineID getAirlineId() const { return airlineId; }
    int getPassengerCapacity() const { return passengerCapacity; }
    string getCurrentFlightId() const { return currentFlightId; }
    int getOperationDuration() const { return operationDuration; }
    int getTimeLeft() const { return timeLeft; }

    void assignFlight(string flightId, int duration);
    void clearFlight();
    bool canTakeTask() const;

    void update(int deltaMinutes) override;

    void print(ostream& os) const override;
    friend ostream& operator<<(ostream& os, const Airplane& plane);
};

class AirplaneError : public runtime_error {
public:
    AirplaneError(const string& msg) : runtime_error(msg) {}
};