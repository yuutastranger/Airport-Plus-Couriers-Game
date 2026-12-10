#pragma once
#include <vector>
#include <deque>
#include <string>
#include <iostream>
#include <stdexcept>
#include "../Entities/Runway.h"
#include "../Entities/FlightRequest.h"

using namespace std;

enum class RunwayMode {
    UNIVERSAL,  // все полосы универсальные
    SPLIT       // половина на взлёт, половина на посадку
};

class ATCDispatcher {
private:
    vector<Runway*> runways;          // владеет
    deque<FlightRequest*> takeoffQueue;  // не владеет
    deque<FlightRequest*> landingQueue;  // не владеет
    vector<FlightRequest*> active;     // на полосах сейчас, не владеет

    Runway* findFreeRunway(OperationType op);
    void serveQueue(deque<FlightRequest*>& q, OperationType op, int currentMinute);
    void completeFlight(const string& flightId, int currentMinute, bool cancelled);

public:
    ATCDispatcher(int runwayCount, RunwayMode mode = RunwayMode::UNIVERSAL, int safetyInterval = 3);
    ~ATCDispatcher();

    ATCDispatcher(const ATCDispatcher&) = delete;
    ATCDispatcher& operator=(const ATCDispatcher&) = delete;

    void enqueue(FlightRequest* f);
    void update(int currentMinute, int stepMinutes);
    bool interruptOperation(const string& flightId, int currentMinute,
                            int closureMinutes, const string& reason);

    const vector<Runway*>& getRunways() const { return runways; }
    int getTakeoffQueueSize() const { return (int)takeoffQueue.size(); }
    int getLandingQueueSize() const { return (int)landingQueue.size(); }
    int getActiveCount() const { return (int)active.size(); }

    void print(ostream& os) const;
    friend ostream& operator<<(ostream& os, const ATCDispatcher& d);
};

class DispatcherError : public runtime_error {
public:
    DispatcherError(const string& msg) : runtime_error(msg) {}
};
