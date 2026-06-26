#include "Aircraft.h"
#include <fstream>

void Aircraft::serialize(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&id), sizeof(id));
    size_t len = model.size();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(model.c_str(), len);
    out.write(reinterpret_cast<const char*>(&health), sizeof(health));
    len = airlineName.size();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(airlineName.c_str(), len);
}

void Aircraft::deserialize(std::istream& in) {
    in.read(reinterpret_cast<char*>(&id), sizeof(id));
    size_t len;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    model.resize(len);
    in.read(&model[0], len);
    in.read(reinterpret_cast<char*>(&health), sizeof(health));
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    airlineName.resize(len);
    in.read(&airlineName[0], len);
}

void PassengerPlane::serialize(std::ostream& out) const {
    Aircraft::serialize(out);
    out.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
}
void PassengerPlane::deserialize(std::istream& in) {
    Aircraft::deserialize(in);
    in.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
}

void CargoPlane::serialize(std::ostream& out) const {
    Aircraft::serialize(out);
    out.write(reinterpret_cast<const char*>(&tonnage), sizeof(tonnage));
}
void CargoPlane::deserialize(std::istream& in) {
    Aircraft::deserialize(in);
    in.read(reinterpret_cast<char*>(&tonnage), sizeof(tonnage));
}

void PrivateJet::serialize(std::ostream& out) const {
    Aircraft::serialize(out);
}
void PrivateJet::deserialize(std::istream& in) {
    Aircraft::deserialize(in);
}
