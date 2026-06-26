#pragma once
#include <string>

enum class UserRole {
    Passenger,
    Dispatcher,
    Administrator
};

enum class TicketType {
    Standard,
    LastMinute,
    VIP
};

enum class FlightStatus {
    Scheduled,
    Boarding,
    Delayed,
    Departed,
    Cancelled
};

enum class RunwayStatus {
    Free,
    Occupied,
    Maintenance
};

enum class AircraftType {
    PassengerPlane,
    CargoPlane,
    PrivateJet
};

enum class Weather {
    Sunny,
    Storm
};

std::string toString(UserRole role);
std::string toString(TicketType type);
std::string toString(FlightStatus status);
std::string toString(RunwayStatus status);
std::string toString(Weather weather);
std::string toString(AircraftType type);

bool parseUserRole(const std::string& value, UserRole& role);
bool parseTicketType(const std::string& value, TicketType& type);
bool parseFlightStatus(const std::string& value, FlightStatus& status);
bool parseRunwayStatus(const std::string& value, RunwayStatus& status);
bool parseWeather(const std::string& value, Weather& weather);
bool parseAircraftType(const std::string& value, AircraftType& type);
