#include "Engine.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

static Runway buildRunway(const std::string& id, int length, bool ils, bool vip, bool heavy) {
    return Runway(id, length, ils, vip, heavy);
}

void Engine::cmdBuildRunway(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: build-runway [id] [length] [-ils] [-vip] [-heavy]\n"; return; }
    const std::string& rid = args[1];
    if (findRunway(rid)) { std::cout << "[Error] Runway '" << rid << "' already exists.\n"; return; }
    int len = std::stoi(args[2]);
    bool ils = false, vip = false, heavy = false;
    for (size_t i = 3; i < args.size(); i++) {
        std::string flag = args[i];
        std::transform(flag.begin(), flag.end(), flag.begin(), ::tolower);
        if (flag == "-ils" || flag == "ils") ils = true;
        else if (flag == "-vip" || flag == "vip") vip = true;
        else if (flag == "-heavy" || flag == "heavy" || flag == "heavyduty" || flag == "-heavyduty") heavy = true;
    }
    runways.push_back(buildRunway(rid, len, ils, vip, heavy));
    std::cout << "[System] Runway " << rid << " (" << len << "m, " << runways.back().getFlagsString()
              << ") built successfully.\n";
}

void Engine::cmdBuildHangar(const std::vector<std::string>& args) {
    if (args.size() < 4) { std::cout << "[Error] Usage: build-hangar [id] [capacity] [repair_fee]\n"; return; }
    const std::string& hid = args[1];
    if (findHangar(hid)) { std::cout << "[Error] Hangar '" << hid << "' already exists.\n"; return; }
    int cap = std::stoi(args[2]);
    double fee = std::stod(args[3]);
    hangars.push_back(Hangar(hid, cap, fee));
    std::cout << "[System] Hangar " << hid << " built successfully (Capacity: " << cap
              << ", Repair Fee: " << fee << " EUR).\n";
}

void Engine::cmdCloseRunway(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: close-runway [runway_id]\n"; return; }
    Runway* runway = findRunway(args[1]);
    if (!runway) { std::cout << "[Error] Runway not found.\n"; return; }
    if (runway->getStatus() == RunwayStatus::Maintenance) {
        std::cout << "[Error] Runway already in Maintenance.\n"; return;
    }
    for (auto& f : flights) {
        if (f.getAssignedRunwayId() == args[1] && f.getStatus() == FlightStatus::Boarding) {
            f.setStatus(FlightStatus::Scheduled);
            f.setAssignedRunwayId("");
            std::cout << "[System] Flight " << f.getFlightId() << " returned to Scheduled.\n";
        }
    }
    runway->free();
    runway->setStatus(RunwayStatus::Maintenance);
    std::cout << "[System] Runway " << args[1] << " is now closed. Status -> Maintenance.\n";
}

void Engine::cmdSetWeather(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: set-weather [SUNNY|STORM]\n"; return; }
    const std::string& w = args[1];

    Weather newWeather;
    if (!parseWeather(w, newWeather)) {
        std::cout << "[Error] Weather must be SUNNY or STORM.\n"; return;
    }

    if (newWeather == Weather::Sunny) {
        weather = Weather::Sunny;
        std::cout << "[System] Weather set to SUNNY.\n";
        return;
    }

    weather = Weather::Storm;
    std::cout << "[ALERT] Global Weather Conditions changed to STORM!\n";
    std::cout << "[Observer] Verifying airport infrastructure for safe landing conditions...\n";

    bool hasActiveILS = false;
    for (const auto& r : runways) {
        if (r.getILS() && r.getStatus() != RunwayStatus::Maintenance) {
            hasActiveILS = true;
            break;
        }
    }

    if (!hasActiveILS) {
        std::string inMaintenance;
        for (const auto& r : runways) {
            if (r.getILS() && r.getStatus() == RunwayStatus::Maintenance) {
                if (!inMaintenance.empty()) inMaintenance += ", ";
                inMaintenance += r.getId();
            }
        }
        std::string suffix;
        if (!inMaintenance.empty()) suffix = " (" + inMaintenance + " is currently in Maintenance)";
        std::cout << "[System] WARNING: No active runways with ILS available!" << suffix << "\n";
        for (auto& f : flights) {
            if (f.getStatus() == FlightStatus::Scheduled ||
                f.getStatus() == FlightStatus::Delayed   ||
                f.getStatus() == FlightStatus::Boarding) {
                if (f.getStatus() == FlightStatus::Boarding && !f.getAssignedRunwayId().empty()) {
                    Runway* r = findRunway(f.getAssignedRunwayId());
                    if (r) r->free();
                    f.setAssignedRunwayId("");
                }
                std::cout << "[Observer] Flight " << f.getFlightId() << " Cancelled due to severe weather!\n";
                f.setStatus(FlightStatus::Cancelled);
                std::cout << "[System] Auto-refunding passengers for flight " << f.getFlightId() << "...\n";
                refundAllPassengers(f, true);
            }
        }
    }
}

void Engine::cmdRegisterAirline(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: register-airline [name] [initial_capital]\n"; return; }
    if (findAirline(args[1])) { std::cout << "[Error] Airline '" << args[1] << "' already exists.\n"; return; }
    double cap = std::stod(args[2]);
    airlines.push_back(Airline(args[1], cap));
    std::cout << "[System] Airline '" << args[1] << "' registered. Corporate Balance: " << cap << " EUR.\n";
}

void Engine::cmdBuyAircraft(const std::vector<std::string>& args) {
    if (args.size() < 5) {
        std::cout << "[Error] Usage: buy-aircraft [airline_name] [type] [model] [capacity/tonnage]\n"; return;
    }
    Airline* airline = findAirline(args[1]);
    if (!airline) { std::cout << "[Error] Airline '" << args[1] << "' not found.\n"; return; }

    const double cost = 10000.0;
    if (airline->getBalance() < cost) {
        std::cout << "[Error] Airline has insufficient funds.\n"; return;
    }

    const std::string& typeStr = args[2];
    const std::string& model = args[3];
    int capOrTons = std::stoi(args[4]);

    AircraftType parsedType;
    if (!parseAircraftType(typeStr, parsedType)) {
        std::cout << "[Error] Unknown aircraft type.\n"; return;
    }

    Aircraft* ac = nullptr;
    int newId = nextAircraftId++;

    if (parsedType == AircraftType::PassengerPlane) {
        ac = new PassengerPlane(newId, model, args[1], capOrTons);
    } else if (parsedType == AircraftType::CargoPlane) {
        ac = new CargoPlane(newId, model, args[1], capOrTons);
    } else {
        ac = new PrivateJet(newId, model, args[1]);
    }

    aircraft.push_back(ac);
    airline->addAircraft(newId);
    airline->deductBalance(cost);
    std::cout << "[System] Purchased " << toString(parsedType) << " (ID: " << newId << "). "
              << args[1] << " balance: " << airline->getBalance() << " EUR.\n";
}

void Engine::cmdCloneAircraft(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: clone-aircraft [id] [count]\n"; return; }
    int id = std::stoi(args[1]);
    int count = std::stoi(args[2]);
    Aircraft* original = findAircraft(id);
    if (!original) { std::cout << "[Error] Aircraft ID " << id << " not found.\n"; return; }

    Airline* airline = findAirline(original->getAirlineName());
    if (!airline) { std::cout << "[Error] Airline not found.\n"; return; }

    const double costEach = 10000.0;
    if (airline->getBalance() < costEach * count) {
        std::cout << "[Error] Insufficient funds to clone " << count << " aircraft.\n"; return;
    }

    for (int i = 0; i < count; i++) {
        int newId = nextAircraftId++;
        Aircraft* clone = original->clone(newId);
        aircraft.push_back(clone);
        airline->addAircraft(newId);
        airline->deductBalance(costEach);
        std::cout << "[System] Aircraft ID: " << id << " successfully cloned. New Aircraft ID: "
                  << newId << ". " << airline->getName() << " balance: " << airline->getBalance() << " EUR.\n";
    }
}

void Engine::cmdSendToHangar(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: send-to-hangar [aircraft_id] [hangar_id]\n"; return; }
    int aid = std::stoi(args[1]);
    Aircraft* ac = findAircraft(aid);
    if (!ac) { std::cout << "[Error] Aircraft not found.\n"; return; }

    Hangar* hangar = findHangar(args[2]);
    if (!hangar) { std::cout << "[Error] Hangar not found.\n"; return; }

    if (hangar->isFull()) {
        std::cout << "[Error] Hangar " << args[2] << " is at maximum capacity ("
                  << hangar->getCurrentCount() << "/" << hangar->getCapacity() << " slots occupied)!\n";
        return;
    }

    Airline* airline = findAirline(ac->getAirlineName());
    if (!airline || airline->getBalance() < hangar->getRepairFee()) {
        std::cout << "[Error] Airline cannot afford the repair fee.\n"; return;
    }

    hangar->addAircraft(aid);
    airline->deductBalance(hangar->getRepairFee());
    std::cout << "[Success] Aircraft ID: " << aid << " admitted to Hangar " << args[2]
              << ". " << hangar->getRepairFee() << " EUR deducted from "
              << ac->getAirlineName() << " balance.\n";
}

void Engine::cmdScheduleFlight(const std::vector<std::string>& args) {
    if (args.size() < 5) {
        std::cout << "[Error] Usage: schedule-flight [flight_id] [aircraft_id] [destination] [base_price]\n"; return;
    }
    if (findFlight(args[1])) { std::cout << "[Error] Flight ID '" << args[1] << "' already exists.\n"; return; }
    int aid = std::stoi(args[2]);
    Aircraft* ac = findAircraft(aid);
    if (!ac) { std::cout << "[Error] Aircraft not found.\n"; return; }
    if (!ac->isOperational()) {
        std::cout << "[Error] Aircraft " << aid << " health is too low (<= 20%). Send it to a hangar first.\n"; return;
    }
    double price = std::stod(args[4]);

    flights.push_back(Flight(args[1], aid, args[3], price));

    Airline* airline = findAirline(ac->getAirlineName());
    if (airline) airline->addFlight(args[1]);

    std::cout << "[System] " << toString(ac->getType()) << " Flight " << args[1]
              << " to " << args[3] << " is now Scheduled.\n";
}

void Engine::cmdRetrieveFromHangar(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: retrieve-from-hangar [aircraft_id]\n"; return; }
    int aid = std::stoi(args[1]);
    Aircraft* ac = findAircraft(aid);
    if (!ac) { std::cout << "[Error] Aircraft not found.\n"; return; }

    Hangar* hangar = nullptr;
    for (auto& h : hangars) {
        if (h.containsAircraft(aid)) { hangar = &h; break; }
    }
    if (!hangar) { std::cout << "[Error] Aircraft is not in any hangar.\n"; return; }

    hangar->removeAircraft(aid);
    ac->setHealth(100.0);
    std::cout << "[Success] Aircraft ID: " << aid << " retrieved from Hangar "
              << hangar->getId() << ". Health restored to 100%.\n";
}

void Engine::cmdCancelFlight(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: cancel-flight [flight_id]\n"; return; }
    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight not found.\n"; return; }
    if (flight->getStatus() == FlightStatus::Departed) {
        std::cout << "[Error] Flight " << args[1] << " has already Departed. It cannot be cancelled.\n"; return;
    }
    if (flight->getStatus() == FlightStatus::Cancelled) {
        std::cout << "[Error] Flight is already cancelled.\n"; return;
    }

    if (flight->getStatus() == FlightStatus::Boarding) {
        Runway* r = findRunway(flight->getAssignedRunwayId());
        if (r) r->free();
    }

    flight->setStatus(FlightStatus::Cancelled);
    std::cout << "[System] Flight " << args[1] << " cancelled. Auto-refunding passengers...\n";
    refundAllPassengers(*flight, true);
}

void Engine::cmdFlightRevenue(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: flight-revenue [flight_id]\n"; return; }
    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight not found.\n"; return; }

    Aircraft* ac = findAircraft(flight->getAircraftId());
    double total = flight->getTotalRevenue();
    double tax = ac ? ac->computeAirportTax(total) : 0;
    double net = total - tax;

    std::cout << "=== Flight Revenue Report: " << args[1] << " ===\n";
    std::cout << "Total Ticket Revenue: " << total << " EUR\n";
    std::cout << "Airport Tax Deducted: " << tax << " EUR\n";
    std::cout << "Net Profit for Airline: " << net << " EUR\n";
}

void Engine::cmdListFleet(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: list-fleet [airline_name]\n"; return; }
    Airline* airline = findAirline(args[1]);
    if (!airline) { std::cout << "[Error] Airline not found.\n"; return; }

    std::cout << "Fleet Overview for " << args[1] << ":\n";
    int num = 1;
    for (int aid : airline->getAircraftIds()) {
        Aircraft* ac = findAircraft(aid);
        if (ac) {
            std::cout << num++ << ". " << toString(ac->getType()) << " (ID: " << aid
                      << ") - Health: " << ac->getHealth() << "%\n";
        }
    }
}

void Engine::cmdAirportReport() {
    double passengerTax = 0, cargoTax = 0, privateTax = 0;

    for (const auto& f : flights) {
        if (f.getStatus() != FlightStatus::Departed) continue;
        Aircraft* ac = findAircraft(f.getAircraftId());
        if (!ac) continue;

        double total = f.getTotalRevenue();
        double tax = ac->computeAirportTax(total);

        switch (ac->getType()) {
            case AircraftType::PassengerPlane: passengerTax += tax; break;
            case AircraftType::CargoPlane:     cargoTax += tax;     break;
            case AircraftType::PrivateJet:     privateTax += tax;   break;
        }
    }

    std::cout << "=== Global Airport Financial Report ===\n";
    std::cout << "Taxes from Passenger Flights: " << passengerTax << " EUR\n";
    std::cout << "Taxes from Cargo Flights: " << cargoTax << " EUR\n";
    std::cout << "Taxes from Private Flights: " << privateTax << " EUR\n";
    std::cout << "---------------------------------------\n";
    std::cout << "Total Airport Revenue Generated: " << (passengerTax + cargoTax + privateTax) << " EUR\n";
}

void Engine::cmdAuditAirline(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: audit-airline [airline_name]\n"; return; }
    Airline* airline = findAirline(args[1]);
    if (!airline) { std::cout << "[Error] Airline not found.\n"; return; }

    int departed = 0, cancelled = 0;
    for (const auto& f : flights) {
        Aircraft* ac = findAircraft(f.getAircraftId());
        if (!ac || ac->getAirlineName() != args[1]) continue;
        if (f.getStatus() == FlightStatus::Departed) departed++;
        if (f.getStatus() == FlightStatus::Cancelled) cancelled++;
    }

    std::cout << "=== Airline Audit Report: " << args[1] << " ===\n";
    std::cout << "Total Owned Aircraft: " << airline->getAircraftIds().size() << "\n";
    std::cout << "Completed Flights (Departed): " << departed << "\n";
    std::cout << "Cancelled Flights: " << cancelled << "\n";
    std::cout << "Current Corporate Balance: " << airline->getBalance() << " EUR\n";
}
