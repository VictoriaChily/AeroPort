#include "Engine.h"
#include <iostream>
#include <fstream>
#include <iomanip>

static const char* SAVE_FILE = "aeroport_data.bin";

void Engine::cmdSave() {
    std::ofstream out(SAVE_FILE, std::ios::binary);
    if (!out) { std::cout << "[Error] Cannot open save file.\n"; return; }

    out.write(reinterpret_cast<const char*>(&nextAircraftId), sizeof(nextAircraftId));
    out.write(reinterpret_cast<const char*>(&weather), sizeof(weather));

    Administrator::getInstance()->serialize(out);

    size_t cnt = 0;
    for (auto u : users) if (u->getRole() != UserRole::Administrator) cnt++;
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (auto u : users) {
        if (u->getRole() == UserRole::Administrator) continue;
        UserRole role = u->getRole();
        out.write(reinterpret_cast<const char*>(&role), sizeof(role));
        if (role == UserRole::Passenger) {
            static_cast<Passenger*>(u)->serialize(out);
        } else {
            u->User::serialize(out);
        }
    }

    cnt = aircraft.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (auto ac : aircraft) {
        AircraftType t = ac->getType();
        out.write(reinterpret_cast<const char*>(&t), sizeof(t));
        ac->serialize(out);
    }

    cnt = flights.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (auto& f : flights) f.serialize(out);

    cnt = runways.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (auto& r : runways) r.serialize(out);

    cnt = hangars.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (auto& h : hangars) h.serialize(out);

    cnt = airlines.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (auto& a : airlines) a.serialize(out);

    std::cout << "[System] AeroPort application state successfully serialized and saved to '"
              << SAVE_FILE << "'.\n";
}

void Engine::cmdLoad() {
    std::ifstream in(SAVE_FILE, std::ios::binary);
    if (!in) {
        std::cout << "[System] No save file found. Starting a fresh instance of AeroPort System.\n";
        return;
    }

    for (auto u : users) {
        if (u->getRole() != UserRole::Administrator) delete u;
    }
    users.clear();
    for (auto ac : aircraft) delete ac;
    aircraft.clear();
    flights.clear();
    runways.clear();
    hangars.clear();
    airlines.clear();
    currentUser = nullptr;

    in.read(reinterpret_cast<char*>(&nextAircraftId), sizeof(nextAircraftId));
    in.read(reinterpret_cast<char*>(&weather), sizeof(weather));

    Administrator::getInstance()->deserialize(in);
    users.push_back(Administrator::getInstance());

    size_t cnt;
    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    for (size_t i = 0; i < cnt; i++) {
        UserRole role;
        in.read(reinterpret_cast<char*>(&role), sizeof(role));
        if (role == UserRole::Passenger) {
            Passenger* p = new Passenger();
            p->deserialize(in);
            users.push_back(p);
        } else {
            Dispatcher* d = new Dispatcher();
            d->User::deserialize(in);
            users.push_back(d);
        }
    }

    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    for (size_t i = 0; i < cnt; i++) {
        AircraftType t;
        in.read(reinterpret_cast<char*>(&t), sizeof(t));
        Aircraft* ac = nullptr;
        if (t == AircraftType::PassengerPlane) ac = new PassengerPlane();
        else if (t == AircraftType::CargoPlane) ac = new CargoPlane();
        else ac = new PrivateJet();
        ac->deserialize(in);
        aircraft.push_back(ac);
    }

    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    flights.resize(cnt);
    for (auto& f : flights) f.deserialize(in);

    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    runways.resize(cnt);
    for (auto& r : runways) r.deserialize(in);

    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    hangars.resize(cnt);
    for (auto& h : hangars) h.deserialize(in);

    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    airlines.resize(cnt);
    for (auto& a : airlines) a.deserialize(in);

    std::cout << "[System] State loaded successfully from '" << SAVE_FILE << "'.\n";
}
