#include "FlightRequest.h"

// конструкторы
FlightRequest::FlightRequest()
    : Request("FlightReq_0", "Scheduled flight", "Origin", "Destination"),
      flightNumber("XXX000"),
      operation(FlightOperation::TAKEOFF),
      status(FlightStatus::SCHEDULED),
      scheduledTime(0),
      actualReadyTime(0),
      startTime(0),
      finishTime(0),
      delayMinutes(0),
      delayReason(""),
      airlineId(AirlineID::AEROFLOT),
      aircraftType("B737"),
      operationDuration(5) {
}

FlightRequest::FlightRequest(string flightNum, FlightOperation op, int scheduledTime,
    AirlineID airline, string aircraftType, int duration) : Request("FlightReq_" + flightNum, 
        string(operationToString(op)) + " " + flightNum,
        "Origin", 
        "Destination"),
      flightNumber(flightNum),
      operation(op),
      status(FlightStatus::SCHEDULED),
      scheduledTime(scheduledTime),
      actualReadyTime(scheduledTime),
      startTime(0),
      finishTime(0),
      delayMinutes(0),
      delayReason(""),
      airlineId(airline),
      aircraftType(aircraftType),
      operationDuration(duration) {
    if (flightNum.empty()) {
        throw FlightRequestError("Flight number cannot be empty");
    }
    if (scheduledTime < 0 || scheduledTime >= 24 * 60) {
        throw FlightRequestError("Scheduled time must be in [0, 1440)");
    }
    if (duration <= 0 || duration > 30) {
        throw FlightRequestError("Operation duration must be in (0, 30] minutes");
    }
}

// остальной код без изменений...

// сеттеры
void FlightRequest::setDelay(int minutes, const string& reason) {
    if (minutes < 0) {
        throw FlightRequestError("Delay cannot be negative");
    }
    delayMinutes = minutes;
    delayReason = reason;
    actualReadyTime = scheduledTime + minutes;
    status = FlightStatus::DELAYED;
}

// расчётные методы
bool FlightRequest::isReady(int currentTime) const {
    return status == FlightStatus::READY && actualReadyTime <= currentTime;
}

int FlightRequest::calculateDelay() const {
    if (startTime == 0) return 0;
    int plannedStart = scheduledTime;
    return startTime - plannedStart;
}

bool FlightRequest::isOverdue(int currentTime) const {
    // считается просроченным, если ждёт больше 2 часов
    return (status == FlightStatus::QUEUED || status == FlightStatus::READY) &&
           (currentTime - actualReadyTime > 120);
}

// вывод
void FlightRequest::print(ostream& os) const {
    os << "Flight " << flightNumber << " [" << operationToString(operation) << "] "
       << "by " << Airline::airlineIdToString(airlineId) << endl;
    os << "  Aircraft: " << aircraftType << endl;
    os << "  Scheduled: " << scheduledTime << " min" << endl;
    os << "  Actual ready: " << actualReadyTime << " min" << endl;
    os << "  Status: " << statusToString(status) << endl;
    if (delayMinutes > 0) {
        os << "  Delay: " << delayMinutes << " min (" << delayReason << ")" << endl;
    }
    if (startTime > 0) {
        os << "  Started at: " << startTime << " min" << endl;
    }
    if (finishTime > 0) {
        os << "  Finished at: " << finishTime << " min" << endl;
    }
}

ostream& operator<<(ostream& os, const FlightRequest& req) {
    req.print(os);
    return os;
}

string FlightRequest::operationToString(FlightOperation op) {
    switch (op) {
        case FlightOperation::TAKEOFF: return "Takeoff";
        case FlightOperation::LANDING: return "Landing";
        default: return "Unknown";
    }
}

string FlightRequest::statusToString(FlightStatus status) {
    switch (status) {
        case FlightStatus::SCHEDULED: return "SCHEDULED";
        case FlightStatus::READY: return "READY";
        case FlightStatus::QUEUED: return "QUEUED";
        case FlightStatus::IN_PROGRESS: return "IN_PROGRESS";
        case FlightStatus::COMPLETED: return "COMPLETED";
        case FlightStatus::DELAYED: return "DELAYED";
        case FlightStatus::CANCELLED: return "CANCELLED";
        default: return "UNKNOWN";
    }
}