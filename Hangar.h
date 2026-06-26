#pragma once
#include <string>
#include <vector>
#include <fstream>

class Hangar {
private:
    std::string id;
    int capacity;
    double repairFee;
    std::vector<int> aircraftIds;

public:
    Hangar() : capacity(0), repairFee(0) {}
    Hangar(const std::string& id, int cap, double fee)
        : id(id), capacity(cap), repairFee(fee) {}

    const std::string& getId() const { return id; }
    int getCapacity() const { return capacity; }
    double getRepairFee() const { return repairFee; }
    int getCurrentCount() const { return (int)aircraftIds.size(); }
    bool isFull() const { return (int)aircraftIds.size() >= capacity; }

    bool addAircraft(int aircraftId) {
        if (isFull()) return false;
        aircraftIds.push_back(aircraftId);
        return true;
    }

    bool removeAircraft(int aircraftId) {
        for (int i = 0; i < (int)aircraftIds.size(); i++) {
            if (aircraftIds[i] == aircraftId) {
                aircraftIds.erase(aircraftIds.begin() + i);
                return true;
            }
        }
        return false;
    }

    bool containsAircraft(int aircraftId) const {
        for (int id : aircraftIds)
            if (id == aircraftId) return true;
        return false;
    }

    void serialize(std::ostream& out) const;
    void deserialize(std::istream& in);
};
