#include "ATCDispatcher.h"

namespace {
    OperationType toOp(FlightOperation op) {
        return op == FlightOperation::TAKEOFF ? OperationType::TAKEOFF : OperationType::LANDING;
    }
}

ATCDispatcher::ATCDispatcher(int runwayCount, RunwayMode mode, int safetyInterval) {
    if (runwayCount < 2 || runwayCount > 10) {
        throw DispatcherError("Runway count must be between 2 and 10");
    }
    for (int i = 1; i <= runwayCount; i++) {
        RunwayType type = RunwayType::UNIVERSAL;
        if (mode == RunwayMode::SPLIT) {
            type = (i <= runwayCount / 2) ? RunwayType::TAKEOFF : RunwayType::LANDING;
        }
        runways.push_back(new Runway(i, type, safetyInterval));
    }
}

ATCDispatcher::~ATCDispatcher() {
    for (Runway* r : runways) {
        delete r;
    }
}

void ATCDispatcher::enqueue(FlightRequest* f) {
    if (f == nullptr) {
        return;
    }
    if (f -> getOperation() == FlightOperation::TAKEOFF) {
        takeoffQueue.push_back(f);
    }
    else {
        landingQueue.push_back(f);
    }
    f -> setStatus(FlightStatus::QUEUED);
}

Runway* ATCDispatcher::findFreeRunway(OperationType op) {
    for (Runway* r : runways) {
        // только FREE, чтобы не проскочить интервал безопасности
        if (r -> isFree() && r -> canAccept(op)) return r;
    }
    return nullptr;
}

void ATCDispatcher::serveQueue(deque<FlightRequest*>& q, OperationType op, int currentMinute) {
    while (!q.empty()) {
        Runway* r = findFreeRunway(op);
        if (r == nullptr) break;

        FlightRequest* f = q.front();
        q.pop_front();

        f -> setStatus(FlightStatus::IN_PROGRESS);
        f -> setStartTime(currentMinute);

        if (op == OperationType::TAKEOFF)
            r -> occupyForTakeoff(f -> getFlightNumber(), f -> getOperationDuration());
        else
            r -> occupyForLanding(f -> getFlightNumber(), f -> getOperationDuration());

        active.push_back(f);
    }
}

void ATCDispatcher::completeFlight(const string& flightId, int currentMinute, bool cancelled) {
    for (auto it = active.begin(); it != active.end(); ++it) {
        if ((*it) -> getFlightNumber() == flightId) {
            (*it) -> setStatus(cancelled ? FlightStatus::CANCELLED : FlightStatus::COMPLETED);
            (*it) -> setFinishTime(currentMinute);
            active.erase(it);
            return;
        }
    }
}

bool ATCDispatcher::interruptOperation(const string& flightId, int currentMinute,
                                       int closureMinutes, const string& reason) {
    for (Runway* runway : runways) {
        if (runway -> isRunwayOccupied() && runway -> getCurrentFlightId() == flightId) {
            // close очищает номер рейса на полосе, поэтому используем переданный flightId.
            runway -> close(closureMinutes, reason);
            completeFlight(flightId, currentMinute, true);
            return true;
        }
    }

    return false;
}

void ATCDispatcher::update(int currentMinute, int stepMinutes) {
    // сначала освобождаем полосы и закрываем рейсы
    for (Runway* r : runways) {
        bool wasOccupied = r -> isRunwayOccupied();
        string fid = r -> getCurrentFlightId();
        r -> update(stepMinutes);
        if (wasOccupied && !r -> isRunwayOccupied()) {
            // если полосу закрыли (авария/погода) — рейс отменён, иначе завершён
            completeFlight(fid, currentMinute, r -> isClosed());
        }
    }

    // посадки в приоритете (топливо), потом взлёты
    serveQueue(landingQueue, OperationType::LANDING, currentMinute);
    serveQueue(takeoffQueue, OperationType::TAKEOFF, currentMinute);
}

void ATCDispatcher::print(ostream& os) const {
    os << "ATC: takeoff queue " << takeoffQueue.size()
       << ", landing queue " << landingQueue.size()
       << ", active " << active.size() << endl;
    for (Runway* r : runways) {
        os << "  " << r -> getName() << " " << Runway::runwayStatusToString(r -> getStatus()) << endl;
    }
}

ostream& operator<<(ostream& os, const ATCDispatcher& d) {
    d.print(os);
    return os;
}
