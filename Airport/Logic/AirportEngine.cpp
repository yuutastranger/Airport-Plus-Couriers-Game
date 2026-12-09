#include "AirportEngine.h"

AirportEngine::AirportEngine(AirportConfig& cfg, unsigned int seed, RunwayMode mode, int flightCount):
    clock(cfg.getDispatcherStartHour(), 24, cfg.getSimulationStep(), cfg.getSimulationDays()),
    randomizer(seed),
    config(cfg),
    schedule(cfg, randomizer),
    dispatcher(cfg.getRunwayCount(), mode, 3),
    stats(),
    flightCount(flightCount),
    paused(false) {
    schedule.generate(flightCount);
}

int AirportEngine::nowMinute() {
    return (clock.getDayNumber() - 1) * 24 * 60 + clock.getCurrentMinute();
}

void AirportEngine::step() {
    if (paused || clock.isFinished()){
        return;
    }
    int step = clock.getStep();
    int now = nowMinute();

    for (FlightRequest* f : schedule.collectReady(now)) {
        dispatcher.enqueue(f);
    }
    dispatcher.update(now, step);
    stats.update(schedule, dispatcher.getTakeoffQueueSize(), dispatcher.getLandingQueueSize(),
                 dispatcher.getRunways(), step);
    clock.tick();
}

void AirportEngine::run() {
    cout << "start " << clock.formatTime() << endl;
    while (!clock.isFinished()) step();

    // добор на горизонте: рейсы, готовые в самый последний тик
    int horizon = config.getSimulationDays() * 24 * 60;
    for (FlightRequest* f : schedule.collectReady(horizon)) dispatcher.enqueue(f);
    dispatcher.update(horizon, clock.getStep());
    stats.update(schedule, dispatcher.getTakeoffQueueSize(), dispatcher.getLandingQueueSize(),
                 dispatcher.getRunways(), clock.getStep());

    cout << stats << endl;
    cout << "rolled over: " << schedule.countRolledOver(horizon) << endl;
}

bool AirportEngine::finished() {
    return clock.isFinished();
}

void AirportEngine::printState() {
    cout << clock.formatTime() << "  ";
    dispatcher.print(cout);
}