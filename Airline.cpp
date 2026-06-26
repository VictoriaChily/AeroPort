#include "Airline.h"

void Airline::serialize(std::ostream& out) const {
    auto writeStr = [&](const std::string& s) {
        size_t len = s.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(s.c_str(), len);
    };
    writeStr(name);
    out.write(reinterpret_cast<const char*>(&balance), sizeof(balance));
    size_t cnt = aircraftIds.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (int id : aircraftIds)
        out.write(reinterpret_cast<const char*>(&id), sizeof(id));
    cnt = flightIds.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (const auto& fid : flightIds) writeStr(fid);
}

void Airline::deserialize(std::istream& in) {
    auto readStr = [&](std::string& s) {
        size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        s.resize(len);
        in.read(&s[0], len);
    };
    readStr(name);
    in.read(reinterpret_cast<char*>(&balance), sizeof(balance));
    size_t cnt;
    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    aircraftIds.resize(cnt);
    for (size_t i = 0; i < cnt; i++)
        in.read(reinterpret_cast<char*>(&aircraftIds[i]), sizeof(int));
    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    flightIds.resize(cnt);
    for (auto& fid : flightIds) readStr(fid);
}
