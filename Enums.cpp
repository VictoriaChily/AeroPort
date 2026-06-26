#include "Enums.h"


std::string toString(UserRole role) {
    switch (role) {
        case UserRole::Passenger:      return "Passenger";
        case UserRole::Dispatcher:     return "Dispatcher";
        case UserRole::Administrator:  return "Administrator";
    }
    return "Unknown";
}

std::string toString(TicketType type) {
    switch (type) {
        case TicketType::Standard:    return "Standard";
        case TicketType::LastMinute:  return "LastMinute";
        case TicketType::VIP:         return "VIP";
    }
    return "Unknown";
}

std::string toString(FlightStatus status) {
    switch (status) {
        case FlightStatus::Scheduled:  return "Scheduled";
        case FlightStatus::Boarding:   return "Boarding";
        case FlightStatus::Delayed:    return "Delayed";
        case FlightStatus::Departed:   return "Departed";
        case FlightStatus::Cancelled:  return "Cancelled";
    }
    return "Unknown";
}

std::string toString(RunwayStatus status) {
    switch (status) {
        case RunwayStatus::Free:         return "Free";
        case RunwayStatus::Occupied:     return "Occupied";
        case RunwayStatus::Maintenance:  return "Maintenance";
    }
    return "Unknown";
}

std::string toString(Weather weather) {
    switch (weather) {
        case Weather::Sunny:  return "SUNNY";
        case Weather::Storm:  return "STORM";
    }
    return "Unknown";
}

std::string toString(AircraftType type) {
    switch (type) {
        case AircraftType::PassengerPlane:  return "PassengerPlane";
        case AircraftType::CargoPlane:      return "CargoPlane";
        case AircraftType::PrivateJet:      return "PrivateJet";
    }
    return "Unknown";
}


bool parseUserRole(const std::string& value, UserRole& role) {
    if (value == "Passenger")     { role = UserRole::Passenger;     return true; }
    if (value == "Dispatcher")    { role = UserRole::Dispatcher;    return true; }
    if (value == "Administrator") { role = UserRole::Administrator; return true; }
    return false;
}

bool parseTicketType(const std::string& value, TicketType& type) {
    if (value == "Standard")   { type = TicketType::Standard;   return true; }
    if (value == "LastMinute") { type = TicketType::LastMinute; return true; }
    if (value == "VIP")        { type = TicketType::VIP;        return true; }
    return false;
}

bool parseFlightStatus(const std::string& value, FlightStatus& status) {
    if (value == "Scheduled") { status = FlightStatus::Scheduled; return true; }
    if (value == "Boarding")  { status = FlightStatus::Boarding;  return true; }
    if (value == "Delayed")   { status = FlightStatus::Delayed;   return true; }
    if (value == "Departed")  { status = FlightStatus::Departed;  return true; }
    if (value == "Cancelled") { status = FlightStatus::Cancelled; return true; }
    return false;
}

bool parseRunwayStatus(const std::string& value, RunwayStatus& status) {
    if (value == "Free")        { status = RunwayStatus::Free;        return true; }
    if (value == "Occupied")    { status = RunwayStatus::Occupied;    return true; }
    if (value == "Maintenance") { status = RunwayStatus::Maintenance; return true; }
    return false;
}

bool parseWeather(const std::string& value, Weather& weather) {
    if (value == "SUNNY" || value == "Sunny") { weather = Weather::Sunny; return true; }
    if (value == "STORM" || value == "Storm") { weather = Weather::Storm; return true; }
    return false;
}

bool parseAircraftType(const std::string& value, AircraftType& type) {
    if (value == "PassengerPlane") { type = AircraftType::PassengerPlane; return true; }
    if (value == "CargoPlane")     { type = AircraftType::CargoPlane;     return true; }
    if (value == "PrivateJet")     { type = AircraftType::PrivateJet;     return true; }
    return false;
}
