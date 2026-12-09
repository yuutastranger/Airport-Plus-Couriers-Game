#include "Schedule.h"
#include <algorithm>

namespace {
    // типы самолётов и время занятия полосы
    struct AircraftInfo {
        string name;
        int takeoffMinutes;
        int landingMinutes;
    };

    const AircraftInfo aircraftTypes[] = {
        { "SSJ100", 3, 4 },
        { "E190",   3, 4 },
        { "B737",   4, 5 },
        { "A320",   4, 5 },
        { "B777",   6, 7 },
        { "A380",   8, 9 }
    };

    const AircraftInfo& pickAircraft(Randomizer& rnd) {
        int count = sizeof(aircraftTypes) / sizeof(aircraftTypes[0]);
        return aircraftTypes[rnd.getInt(0, count - 1)];
    }

    string formatMinute(int m) {
    string prefix = "";
    if (m >= 24 * 60) {
        int days = m / (24 * 60);
        m = m % (24 * 60);
        prefix = "+" + to_string(days) + "d ";
    }
    int h = m / 60;
    int min = m % 60;
    string hs = (h < 10 ? "0" : "") + to_string(h);
    string ms = (min < 10 ? "0" : "") + to_string(min);
    return prefix + hs + ":" + ms;
    }
}

Schedule::Schedule(AirportConfig& cfg, Randomizer& rnd): 
    config(cfg), randomizer(rnd), nextFlightNumber(100) {}

Schedule::~Schedule() {
    clear();
}

void Schedule::clear() {
    for (FlightRequest* f : flights){
        delete f;
    }
    flights.clear();
}

void Schedule::generate(int flightCount) {
    if (flightCount < 1 || flightCount > 1000) {
        throw ScheduleError("Flight count must be between 1 and 1000");
    }
    clear();
    nextFlightNumber = randomizer.getInt(100, 900);

    for (int i = 0; i < flightCount; i++) {
        int t = randomizer.getInt(0, 24 * 60 - 1);
        flights.push_back(makeFlight(t));
    }

    sort(flights.begin(), flights.end(), [](FlightRequest* a, FlightRequest* b) {
        return a -> getScheduledTime() < b -> getScheduledTime();
    });
}

void Schedule::addFlight(FlightRequest* flight) {
    if (flight == nullptr) {
        throw ScheduleError("Cannot add null flight");
    }
    flights.push_back(flight);
}

AirlineID Schedule::pickAirline() {
    // 70% местная авиакомпания, иначе любая
    vector<AirlineID> local = Airline::getAirlinesByLocation(config.getLocation().getType());
    if (!local.empty() && randomizer.checkChance(0.7)) {
        return local[randomizer.getInt(0, (int)local.size() - 1)];
    }
    vector<AirlineID> all = Airline::getAllAirlineIds();
    return all[randomizer.getInt(0, (int)all.size() - 1)];
}

int Schedule::makeDeviation(FlightOperation op) {
    const DeviationRange& normal = config.getNormalDeviation();
    const DeviationRange& extreme = config.getExtremeDeviation();

    const DeviationRange& range = randomizer.checkChance(normal.probability) ? normal : extreme;

    // нормальное распределение: центр диапазона, +-3 сигмы покрывают диапазон
    double mean = (range.minDeviation + range.maxDeviation) / 2.0;
    double stddev = (range.maxDeviation - range.minDeviation) / 6.0;
    int dev = (int)randomizer.getNormal(mean, stddev, range.minDeviation, range.maxDeviation);

    // вылет только с задержкой, посадка может и раньше
    if (op == FlightOperation::TAKEOFF && dev < 0) {
        dev = 0;
    }
    return dev;
}

FlightRequest* Schedule::makeFlight(int scheduledTime) {
    AirlineID airlineId = pickAirline();
    AirlineData airlineData = Airline::getAirlineData(airlineId);
    const AircraftInfo& ac = pickAircraft(randomizer);
    FlightOperation op;
    if (randomizer.checkChance(0.5)) {
        op = FlightOperation::TAKEOFF;
    } 
    else {
        op = FlightOperation::LANDING;
    }


    int duration = (op == FlightOperation::TAKEOFF) ? ac.takeoffMinutes : ac.landingMinutes;
    string number = airlineData.code + to_string(nextFlightNumber++);

    FlightRequest* req = new FlightRequest(number, op, scheduledTime, airlineId, ac.name, duration);

    int ready = scheduledTime + makeDeviation(op);
    if (ready < 0) ready = 0; // раньше начала суток не бываем
    req -> setActualReadyTime(ready);

    return req;
}

vector<FlightRequest*> Schedule::collectReady(int currentMinute) {
    vector<FlightRequest*> result;
    for (FlightRequest* f : flights) {
        if (f -> getStatus() == FlightStatus::SCHEDULED && f -> getActualReadyTime() <= currentMinute) {
            f -> setStatus(FlightStatus::READY);
            result.push_back(f);
        }
    }
    return result;
}

int Schedule::countRolledOver(int horizonMinute) const {
    int count = 0;
    for (FlightRequest* f : flights) {
        if (f -> getStatus() == FlightStatus::SCHEDULED &&
            f -> getActualReadyTime() > horizonMinute) {
            count++;
        }
    }
    return count;
}

void Schedule::print(ostream& os) const {
    os << "Schedule: " << flights.size() << " flights" << endl;
    for (FlightRequest* f : flights) {
        int dev = f -> getActualReadyTime() - f -> getScheduledTime();
        os << "  " << f -> getFlightNumber()
           << " " << FlightRequest::operationToString(f -> getOperation())
           << " sched " << formatMinute(f -> getScheduledTime())
           << " ready " << formatMinute(f -> getActualReadyTime())
           << " dev " << (dev >= 0 ? "+" : "") << dev
           << " [" << f -> getAircraftType() << ", "
           << Airline::airlineIdToString(f -> getAirlineId()) << "]"
           << endl;
    }
}

ostream& operator<<(ostream& os, const Schedule& s) {
    s.print(os);
    return os;
}