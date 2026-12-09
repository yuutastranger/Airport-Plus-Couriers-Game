#include "Statistics.h"

Statistics::Statistics()
    : cancelled(0), rolledOver(0), notServed(0), inProgress(0),
      maxQueueTakeoff(0), maxQueueLanding(0),
      queueMinutesTakeoff(0), queueMinutesLanding(0),
      sampledMinutes(0), runwayCount(0) {
}

void Statistics::reset() {
    takeoff = OperationStats();
    landing = OperationStats();
    cancelled = rolledOver = notServed = inProgress = 0;
    maxQueueTakeoff = maxQueueLanding = 0;
    queueMinutesTakeoff = queueMinutesLanding = 0;
    sampledMinutes = 0;
    runwayCount = 0;
    runwayBusyMinutes.clear();
}

void Statistics::recountFlights(const Schedule& schedule) {
    // пересчитываем с нуля, чтобы не зависеть от порядка вызовов
    takeoff = OperationStats();
    landing = OperationStats();
    cancelled = rolledOver = notServed = inProgress = 0;

    for (FlightRequest* f : schedule.getFlights()) {
        switch (f -> getStatus()) {
            case FlightStatus::COMPLETED: {
                OperationStats& op = (f -> getOperation() == FlightOperation::TAKEOFF) ? takeoff : landing;
                int delay = f -> getStartTime() - f -> getScheduledTime();
                int wait = f -> getStartTime() - f -> getActualReadyTime();
                op.completed++;
                op.sumDelay += delay;
                op.sumQueueWait += wait;
                if (delay > op.maxDelay){
                    op.maxDelay = delay;
                }
                if (delay < op.minDelay) {
                    op.minDelay = delay;

                }
                if (wait > op.maxQueueWait) {
                    op.maxQueueWait = wait;
                }
                break;
            }
            case FlightStatus::CANCELLED: 
                cancelled++; 
                break;
            case FlightStatus::SCHEDULED: 
                rolledOver++; 
                break;
            case FlightStatus::IN_PROGRESS: 
                inProgress++; 
                break;
            default: 
                notServed++; 
                break; // READY / QUEUED / DELAYED
        }
    }
}

void Statistics::update(const Schedule& schedule,
                        int takeoffQueueSize, int landingQueueSize,
                        const vector<Runway*>& runways, int stepMinutes) {
    recountFlights(schedule);

    if (stepMinutes <= 0) return;

    if (takeoffQueueSize > maxQueueTakeoff) maxQueueTakeoff = takeoffQueueSize;
    if (landingQueueSize > maxQueueLanding) maxQueueLanding = landingQueueSize;
    queueMinutesTakeoff += (long long)takeoffQueueSize * stepMinutes;
    queueMinutesLanding += (long long)landingQueueSize * stepMinutes;

    if ((int)runwayBusyMinutes.size() != (int)runways.size()) {
        runwayBusyMinutes.assign(runways.size(), 0);
    }
    runwayCount = (int)runways.size();
    for (int i = 0; i < runwayCount; i++) {
        if (runways[i] != nullptr && runways[i] -> isRunwayOccupied()) {
            runwayBusyMinutes[i] += stepMinutes;
        }
    }

    sampledMinutes += stepMinutes;
}

double Statistics::getAverageDelayTakeoff() const {
    return takeoff.completed > 0 ? (double)takeoff.sumDelay / takeoff.completed : 0.0;
}

double Statistics::getAverageDelayLanding() const {
    return landing.completed > 0 ? (double)landing.sumDelay / landing.completed : 0.0;
}

double Statistics::getAverageQueueWait() const {
    int n = takeoff.completed + landing.completed;
    return n > 0 ? (double)(takeoff.sumQueueWait + landing.sumQueueWait) / n : 0.0;
}

double Statistics::getAverageQueueTakeoff() const {
    return sampledMinutes > 0 ? (double)queueMinutesTakeoff / sampledMinutes : 0.0;
}

double Statistics::getAverageQueueLanding() const {
    return sampledMinutes > 0 ? (double)queueMinutesLanding / sampledMinutes : 0.0;
}

double Statistics::getRunwayUtilization() const {
    if (sampledMinutes <= 0 || runwayCount <= 0) return 0.0;
    long long busy = 0;
    for (int m : runwayBusyMinutes) busy += m;
    return 100.0 * busy / ((long long)sampledMinutes * runwayCount);
}

int Statistics::getTotalIdleMinutes() const {
    long long busy = 0;
    for (int m : runwayBusyMinutes) busy += m;
    return (int)((long long)sampledMinutes * runwayCount - busy);
}

void Statistics::print(ostream& os) const {
    os << "=== Statistics ===" << endl;
    os << "Completed: " << getCompletedCount()
       << " (takeoff " << takeoff.completed
       << ", landing " << landing.completed << ")" << endl;
    os << "Cancelled: " << cancelled
       << ", rolled over: " << rolledOver
       << ", not served: " << notServed
       << ", in progress: " << inProgress << endl;

    os << "Takeoff delay: avg " << getAverageDelayTakeoff()
       << ", max " << takeoff.maxDelay << " min" << endl;
    os << "Landing delay: avg " << getAverageDelayLanding()
       << ", max " << landing.maxDelay
       << ", min " << landing.minDelay << " min" << endl;
    os << "Queue wait: avg " << getAverageQueueWait() << " min" << endl;

    os << "Takeoff queue: avg " << getAverageQueueTakeoff()
       << ", max " << maxQueueTakeoff << endl;
    os << "Landing queue: avg " << getAverageQueueLanding()
       << ", max " << maxQueueLanding << endl;

    os << "Runway utilization: " << getRunwayUtilization() << "%" << endl;
    os << "Total idle: " << getTotalIdleMinutes() << " min" << endl;
}

ostream& operator<<(ostream& os, const Statistics& s) {
    s.print(os);
    return os;
}