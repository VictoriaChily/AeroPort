#include "Hangar.h"

void Hangar::serialize(std::ostream& out) const {
    size_t len = id.size();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(id.c_str(), len);
    out.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    out.write(reinterpret_cast<const char*>(&repairFee), sizeof(repairFee));
    size_t cnt = aircraftIds.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (int aid : aircraftIds)
        out.write(reinterpret_cast<const char*>(&aid), sizeof(aid));
}

void Hangar::deserialize(std::istream& in) {
    size_t len;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    id.resize(len);
    in.read(&id[0], len);
    in.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
    in.read(reinterpret_cast<char*>(&repairFee), sizeof(repairFee));
    size_t cnt;
    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    aircraftIds.resize(cnt);
    for (size_t i = 0; i < cnt; i++)
        in.read(reinterpret_cast<char*>(&aircraftIds[i]), sizeof(int));
}
