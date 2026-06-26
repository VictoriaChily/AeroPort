#pragma once
#include <string>
#include <vector>
#include <fstream>

class Airline {
private:
    std::string name;
    double balance;
    std::vector<int> aircraftIds;
    std::vector<std::string> flightIds;

public:
    Airline() : balance(0) {}
    Airline(const std::string& name, double initialCapital)
        : name(name), balance(initialCapital) {}

    const std::string& getName() const { return name; }
    double getBalance() const { return balance; }
    const std::vector<int>& getAircraftIds() const { return aircraftIds; }
    const std::vector<std::string>& getFlightIds() const { return flightIds; }

    void addBalance(double amount) { balance += amount; }
    void deductBalance(double amount) { balance -= amount; }

    void addAircraft(int id) { aircraftIds.push_back(id); }
    void addFlight(const std::string& fid) { flightIds.push_back(fid); }

    bool ownsAircraft(int id) const {
        for (int aid : aircraftIds) if (aid == id) return true;
        return false;
    }

    void serialize(std::ostream& out) const;
    void deserialize(std::istream& in);
};
