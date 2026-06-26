#include "Runway.h"

void Runway::serialize(std::ostream& out) const {
    size_t len = id.size();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(id.c_str(), len);
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out.write(reinterpret_cast<const char*>(&status), sizeof(status));
    out.write(reinterpret_cast<const char*>(&hasILS), sizeof(hasILS));
    out.write(reinterpret_cast<const char*>(&hasVIPTerminal), sizeof(hasVIPTerminal));
    out.write(reinterpret_cast<const char*>(&hasHeavyDuty), sizeof(hasHeavyDuty));
    out.write(reinterpret_cast<const char*>(&occupiedByAircraftId), sizeof(occupiedByAircraftId));
}

void Runway::deserialize(std::istream& in) {
    size_t len;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    id.resize(len);
    in.read(&id[0], len);
    in.read(reinterpret_cast<char*>(&length), sizeof(length));
    in.read(reinterpret_cast<char*>(&status), sizeof(status));
    in.read(reinterpret_cast<char*>(&hasILS), sizeof(hasILS));
    in.read(reinterpret_cast<char*>(&hasVIPTerminal), sizeof(hasVIPTerminal));
    in.read(reinterpret_cast<char*>(&hasHeavyDuty), sizeof(hasHeavyDuty));
    in.read(reinterpret_cast<char*>(&occupiedByAircraftId), sizeof(occupiedByAircraftId));
}
