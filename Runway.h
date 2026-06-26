#pragma once
#include <string>
#include <fstream>
#include "Enums.h"

class Runway {
private:
    std::string id;
    int length;
    RunwayStatus status;
    bool hasILS;
    bool hasVIPTerminal;
    bool hasHeavyDuty;
    int occupiedByAircraftId;

public:
    Runway() : length(0), status(RunwayStatus::Free), hasILS(false),
               hasVIPTerminal(false), hasHeavyDuty(false), occupiedByAircraftId(-1) {}

    Runway(const std::string& id, int length, bool ils, bool vip, bool heavy)
        : id(id), length(length), status(RunwayStatus::Free),
          hasILS(ils), hasVIPTerminal(vip), hasHeavyDuty(heavy), occupiedByAircraftId(-1) {}

    const std::string& getId() const { return id; }
    int getLength() const { return length; }
    RunwayStatus getStatus() const { return status; }
    bool getILS() const { return hasILS; }
    bool getVIPTerminal() const { return hasVIPTerminal; }
    bool getHeavyDuty() const { return hasHeavyDuty; }
    int getOccupiedByAircraftId() const { return occupiedByAircraftId; }

    void setStatus(RunwayStatus s) { status = s; }
    void occupy(int aircraftId) {
        status = RunwayStatus::Occupied;
        occupiedByAircraftId = aircraftId;
    }
    void free() {
        status = RunwayStatus::Free;
        occupiedByAircraftId = -1;
    }

    bool isFree() const { return status == RunwayStatus::Free; }

    std::string getStatusName() const { return toString(status); }

    std::string getFlagsString() const {
        std::string flags = "";
        if (hasILS) flags += ", ILS";
        if (hasVIPTerminal) flags += ", VIP Terminal";
        if (hasHeavyDuty) flags += ", HeavyDuty";
        if (flags.empty()) return "Basic";
        return flags.substr(2);
    }

    void serialize(std::ostream& out) const;
    void deserialize(std::istream& in);
};
