#include "AirportConfig.h"


AirportConfig::AirportConfig() 
    : location(LocationType::MOSCOW),
      runwayCount(4),
      dispatcherStartHour(7),
      simulationStep(10),
      simulationDays(1) {
    applyDefaultEventChances();
    applyDefaultDeviations();
}

AirportConfig::AirportConfig(LocationType locType, int runways, int startHour, 
                             int step, int days)
    : location(locType),
      runwayCount(runways),
      dispatcherStartHour(startHour),
      simulationStep(step),
      simulationDays(days) {
    validate();
    applyDefaultEventChances();
    applyDefaultDeviations();
}

void AirportConfig::setRunwayCount(int count) {
    if (count < 2 || count > 10) {
        throw ConfigError("Runway count must be between 2 and 10");
    }
    runwayCount = count;
}

void AirportConfig::setDispatcherStartHour(int hour) {
    if (hour < 0 || hour > 23) {
        throw ConfigError("Start hour must be between 0 and 23");
    }
    dispatcherStartHour = hour;
}

void AirportConfig::setSimulationStep(int step) {
    if (step < 5 || step > 30) {
        throw ConfigError("Simulation step must be between 5 and 30 minutes");
    }
    simulationStep = step;
}

void AirportConfig::setSimulationDays(int days) {
    if (days < 1 || days > 7) {
        throw ConfigError("Simulation days must be between 1 and 7");
    }
    simulationDays = days;
}

void AirportConfig::setLocation(LocationType locType) {
    location = Location(locType);
}

void AirportConfig::setEventChances(const EventChances& chances) {
    // Проверяем, что все шансы в диапазоне [0, 1]
    if (chances.fuelDelayChance < 0 || chances.fuelDelayChance > 1 ||
        chances.droneAttackChance < 0 || chances.droneAttackChance > 1 ||
        chances.terrorChance < 0 || chances.terrorChance > 1 ||
        chances.crashChance < 0 || chances.crashChance > 1 ||
        chances.scheduledEventChance < 0 || chances.scheduledEventChance > 1) {
        throw ConfigError("Event chances must be between 0.0 and 1.0");
    }
    events = chances;
}

void AirportConfig::setNormalDeviation(int min, int max, double prob) {
    if (min >= max) {
        throw ConfigError("Min deviation must be less than max");
    }
    if (prob < 0 || prob > 1) {
        throw ConfigError("Probability must be between 0.0 and 1.0");
    }
    normalDeviation = DeviationRange(min, max, prob);
}

void AirportConfig::setExtremeDeviation(int min, int max, double prob) {
    if (min >= max) {
        throw ConfigError("Min deviation must be less than max");
    }
    if (prob < 0 || prob > 1) {
        throw ConfigError("Probability must be between 0.0 and 1.0");
    }
    extremeDeviation = DeviationRange(min, max, prob);
}


void AirportConfig::validate() const {
    if (runwayCount < 2 || runwayCount > 10) {
        throw ConfigError("Runway count must be between 2 and 10");
    }
    if (dispatcherStartHour < 0 || dispatcherStartHour > 23) {
        throw ConfigError("Start hour must be between 0 and 23");
    }
    if (simulationStep < 5 || simulationStep > 30) {
        throw ConfigError("Simulation step must be between 5 and 30 minutes");
    }
    if (simulationDays < 1 || simulationDays > 7) {
        throw ConfigError("Simulation days must be between 1 and 7");
    }
}

bool AirportConfig::isValid() const {
    try {
        validate();
        return true;
    } catch (const ConfigError&) {
        return false;
    }
}


int AirportConfig::getTotalSimulationMinutes() const {
    // Рабочий день диспетчера: с startHour до startHour + 17
    int workHours = 17;
    return workHours * 60 * simulationDays;
}

int AirportConfig::getDispatcherEndHour() const {
    int endHour = dispatcherStartHour + 17;
    if (endHour >= 24) {
        endHour -= 24;
    }
    return endHour;
}

double AirportConfig::getTotalBadWeatherChance() const {
    return location.getTotalBadWeatherChance();
}



void AirportConfig::applyDefaultEventChances() {

    events.fuelDelayChance = 0.06;          // 6%
    events.droneAttackChance = 0.10;        // 10% на день
    events.terrorChance = 0.001;            // 0.1%
    events.crashChance = 0.001;             // 0.1%
    events.scheduledEventChance = 0.08;     // 8%
}

void AirportConfig::applyDefaultDeviations() {
    normalDeviation = DeviationRange(-60, 120, 0.80);    // 80% случаев
    extremeDeviation = DeviationRange(-180, 360, 0.20);  // 20% случаев
}


void AirportConfig::print() {
    cout << "========================================" << endl;
    cout << "       AIRPORT CONFIGURATION" << endl;
    cout << "========================================" << endl;
    
    cout << "\n[Location]" << endl;
    cout << "  Airport: " << location.getName() << " (" << location.getCode() << ")" << endl;
    cout << "  Country: " << location.getCountry() << endl;
    cout << "  Timezone: UTC" << (location.getTimezone() >= 0 ? "+" : "") 
         << location.getTimezone() << endl;
    
    cout << "\n[Infrastructure]" << endl;
    cout << "  Runways: " << runwayCount << endl;
    
    cout << "\n[Simulation Parameters]" << endl;
    cout << "  Dispatcher start: " << dispatcherStartHour << ":00" << endl;
    cout << "  Dispatcher end: " << getDispatcherEndHour() << ":00" << endl;
    cout << "  Simulation step: " << simulationStep << " minutes" << endl;
    cout << "  Simulation days: " << simulationDays << endl;
    cout << "  Total simulation time: " << getTotalSimulationMinutes() << " minutes" << endl;
    
    cout << "\n[Weather]" << endl;
    cout << "  Rain chance: " << (location.getRainChance() * 100) << "%" << endl;
    cout << "  Fog chance: " << (location.getFogChance() * 100) << "%" << endl;
    cout << "  Snow chance: " << (location.getSnowChance() * 100) << "%" << endl;
    if (location.getSandstormChance() > 0) {
        cout << "  Sandstorm chance: " << (location.getSandstormChance() * 100) << "%" << endl;
    }
    cout << "  Total bad weather: " << (getTotalBadWeatherChance() * 100) << "%" << endl;
    
    cout << "\n[Events]" << endl;
    printEventChances();
    
    cout << "\n[Schedule Deviations]" << endl;
    printDeviationRanges();
    
    cout << "\n========================================" << endl;
}

void AirportConfig::printEventChances() const {
    cout << "  Fuel delay: " << (events.fuelDelayChance * 100) << "%" << endl;
    cout << "  Drone attack (per day): " << (events.droneAttackChance * 100) << "%" << endl;
    cout << "  Terror threat: " << (events.terrorChance * 100) << "%" << endl;
    cout << "  Crash: " << (events.crashChance * 100) << "%" << endl;
    cout << "  Scheduled event (general): " << (events.scheduledEventChance * 100) << "%" << endl;
}

void AirportConfig::printDeviationRanges() const {
    cout << "  Normal range: [" << normalDeviation.minDeviation 
         << ", " << normalDeviation.maxDeviation 
         << "] min (" << (normalDeviation.probability * 100) << "% chance)" << endl;
    cout << "  Extreme range: [" << extremeDeviation.minDeviation 
         << ", " << extremeDeviation.maxDeviation 
         << "] min (" << (extremeDeviation.probability * 100) << "% chance)" << endl;
}

ostream& operator<<(ostream& os, const AirportConfig& config) {
    os << config.location.getName() << " (" << config.location.getCode() << "), "
       << config.runwayCount << " runways, "
       << "start " << config.dispatcherStartHour << ":00";
    return os;
}