#pragma once
#include <vector>
#include <iostream>
#include "Schedule.h"
#include "../Entities/Runway.h"

using namespace std;

// агрегаты по одному типу операции
struct OperationStats {
    int completed;
    int sumDelay;      // старт - расписание
    int maxDelay;
    int minDelay;      // для посадок бывает отрицательным
    int sumQueueWait;  // старт - готовность
    int maxQueueWait;

    OperationStats()
        : completed(0), sumDelay(0), maxDelay(0), minDelay(0),
          sumQueueWait(0), maxQueueWait(0) {}
};

class Statistics {
private:
    OperationStats takeoff;
    OperationStats landing;

    int cancelled;
    int rolledOver;   // не успели стать готовыми к концу горизонта
    int notServed;    // готовы, но не получили полосу
    int inProgress;   // стартовали, но не финишировали к концу

    int maxQueueTakeoff;
    int maxQueueLanding;
    long long queueMinutesTakeoff;  // сумма size*step для среднего по времени
    long long queueMinutesLanding;

    int sampledMinutes;
    int runwayCount;
    vector<int> runwayBusyMinutes;

    void recountFlights(const Schedule& schedule);

public:
    Statistics();

    // один вызов на тик: пересчитывает рейсы и копит очереди/занятость
    void update(const Schedule& schedule,
                int takeoffQueueSize, int landingQueueSize,
                const vector<Runway*>& runways, int stepMinutes);
    void reset();

    int getCompletedCount() const { return takeoff.completed + landing.completed; }
    int getCompletedTakeoffs() const { return takeoff.completed; }
    int getCompletedLandings() const { return landing.completed; }
    int getCancelled() const { return cancelled; }
    int getRolledOver() const { return rolledOver; }
    int getNotServed() const { return notServed; }
    int getInProgress() const { return inProgress; }

    double getAverageDelayTakeoff() const;
    int getMaxDelayTakeoff() const { return takeoff.maxDelay; }
    double getAverageDelayLanding() const;
    int getMaxDelayLanding() const { return landing.maxDelay; }
    double getAverageQueueWait() const;

    double getAverageQueueTakeoff() const;
    int getMaxQueueTakeoff() const { return maxQueueTakeoff; }
    double getAverageQueueLanding() const;
    int getMaxQueueLanding() const { return maxQueueLanding; }

    double getRunwayUtilization() const;  // процент
    int getTotalIdleMinutes() const;

    void print(ostream& os) const;
    friend ostream& operator<<(ostream& os, const Statistics& s);
};