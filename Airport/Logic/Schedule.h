#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>
#include "../Config/AirportConfig.h"
#include "../Config/Airline.h"
#include "../Entities/FlightRequest.h"
#include "../../CoreEngine/Randomizer.h"

using namespace std;

class Schedule {
private:
    AirportConfig& config;
    Randomizer& randomizer;
    vector<FlightRequest*> flights; // sorted by scheduledTime, Schedule владеет ими
    int nextFlightNumber;

    AirlineID pickAirline();
    int makeDeviation(FlightOperation op);
    FlightRequest* makeFlight(int scheduledTime);

public:
    Schedule(AirportConfig& cfg, Randomizer& rnd);
    ~Schedule();

    // копирование запрещено, иначе двойное удаление заявок
    Schedule(const Schedule&) = delete;
    Schedule& operator=(const Schedule&) = delete;

    void generate(int flightCount);
    void addFlight(FlightRequest* flight); // забирает владение
    void clear();

    // отдаёт заявки, готовые к currentMinute, и переводит их в READY
    vector<FlightRequest*> collectReady(int currentMinute);
    int countRolledOver(int horizonMinute) const;
    const vector<FlightRequest*>& getFlights() const { return flights; }
    int getFlightCount() const { 
        return (int)flights.size(); 
    }

    void print(ostream& os) const;
    friend ostream& operator<<(ostream& os, const Schedule& s);
};

class ScheduleError : public runtime_error {
public:
    ScheduleError(const string& msg) : runtime_error(msg) {}
};