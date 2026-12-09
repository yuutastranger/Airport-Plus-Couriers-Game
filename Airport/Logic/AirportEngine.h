#pragma once
#include <iostream>
#include "../../CoreEngine/SimTick.h"
#include "../../CoreEngine/Randomizer.h"
#include "../Config/AirportConfig.h"
#include "Schedule.h"
#include "ATCDispatcher.h"
#include "Statistics.h"

using namespace std;

class AirportEngine {
private:
    SimClock clock;
    Randomizer randomizer;
    AirportConfig& config;
    Schedule schedule;
    ATCDispatcher dispatcher;
    Statistics stats;
    int flightCount;
    bool paused;

    int nowMinute(); // сквозная минута от 00:00 первого дня

public:
    AirportEngine(AirportConfig& cfg, unsigned int seed = 0,
                  RunwayMode mode = RunwayMode::UNIVERSAL, int flightCount = 60);

    void step();   // один тик, дёргается и из SFML
    void run();    // консольный прогон до конца
    void setPaused(bool p) { paused = p; }
    bool isPaused() const { return paused; }
    bool finished();

    SimClock& getClock() { return clock; }
    Schedule& getSchedule() { return schedule; }
    ATCDispatcher& getDispatcher() { return dispatcher; }
    Statistics& getStatistics() { return stats; }
    AirportConfig& getConfig() { return config; }
    const Schedule& getSchedule() const { return schedule; }
    const ATCDispatcher& getDispatcher() const { return dispatcher; }
    const Statistics& getStatistics() const { return stats; }

    void printState();
};