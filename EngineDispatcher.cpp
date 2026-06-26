#include "Engine.h"
#include <iostream>
#include <iomanip>

void Engine::cmdListAirspace() {
    std::cout << "Pending Airspace Traffic (Scheduled / Delayed):\n";
    int num = 1;
    for (const auto& f : flights) {
        if (f.getStatus() == FlightStatus::Scheduled || f.getStatus() == FlightStatus::Delayed) {
            Aircraft* ac = findAircraft(f.getAircraftId());
            std::string typeName = ac ? toString(ac->getType()) : "Unknown";
            std::cout << num++ << ". " << f.getFlightId() << " [" << typeName
                      << "] - " << f.getDestination() << "\n";
        }
    }
    if (num == 1) std::cout << "  No pending flights.\n";
}

void Engine::cmdListRunways() {
    std::cout << "Airport Runways Overview:\n";
    for (const auto& r : runways) {
        std::cout << "- " << r.getId() << " (" << r.getLength() << "m, " << r.getFlagsString()
                  << ") -> Status: " << toString(r.getStatus());
        if (r.getStatus() == RunwayStatus::Occupied)
            std::cout << " (Aircraft ID: " << r.getOccupiedByAircraftId() << ")";
        std::cout << "\n";
    }
    if (runways.empty()) std::cout << "  No runways built.\n";
}

void Engine::cmdAssignRunway(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: assign-runway [flight_id] [runway_id]\n"; return; }
    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight '" << args[1] << "' not found.\n"; return; }
    if (flight->getStatus() != FlightStatus::Scheduled && flight->getStatus() != FlightStatus::Delayed) {
        std::cout << "[Error] Flight is not in Scheduled/Delayed state.\n"; return;
    }

    Runway* runway = findRunway(args[2]);
    if (!runway) { std::cout << "[Error] Runway '" << args[2] << "' not found.\n"; return; }

    if (runway->getStatus() == RunwayStatus::Occupied) {
        std::cout << "[Error] Runway " << args[2] << " is currently Occupied by another aircraft!\n";
        return;
    }
    if (runway->getStatus() == RunwayStatus::Maintenance) {
        std::cout << "[Error] Runway " << args[2] << " is under Maintenance!\n";
        return;
    }

    Aircraft* ac = findAircraft(flight->getAircraftId());
    if (!ac) { std::cout << "[Error] Aircraft not found.\n"; return; }

    std::string errMsg;
    if (!validateRunwayForAircraft(*runway, *ac, errMsg)) {
        std::cout << "[Error] Runway " << args[2] << " does not meet aircraft requirements! (" << errMsg << ").\n";
        return;
    }

    DispatcherCommand cmd;
    cmd.type = DispatcherCommand::Type::AssignRunway;
    cmd.flightId = flight->getFlightId();
    cmd.runwayId = runway->getId();
    cmd.prevFlightStatus = flight->getStatus();
    cmd.aircraftHealthBefore = ac->getHealth();
    undoStack.push_back(cmd);

    flight->setStatus(FlightStatus::Boarding);
    flight->setAssignedRunwayId(runway->getId());
    runway->occupy(ac->getId());

    std::string runwayLabel = args[2];
    if (runway->getVIPTerminal()) runwayLabel += " (VIP Terminal)";
    std::cout << "[Success] Flight " << args[1] << " assigned to " << runwayLabel
              << ". Status -> Boarding. Runway " << args[2] << " -> Occupied.\n";
}

void Engine::cmdDelayFlight(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: delay-flight [flight_id] [reason]\n"; return; }
    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight not found.\n"; return; }
    if (flight->getStatus() != FlightStatus::Scheduled && flight->getStatus() != FlightStatus::Boarding) {
        std::cout << "[Error] Cannot delay this flight (status: " << toString(flight->getStatus()) << ").\n"; return;
    }
    flight->setStatus(FlightStatus::Delayed);
    flight->setDelayReason(args[2]);
    std::cout << "[System] Flight " << args[1] << " status changed to Delayed. Notification dispatched to passengers.\n";
}

void Engine::cmdFreeRunway(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: free-runway [runway_id]\n"; return; }
    Runway* runway = findRunway(args[1]);
    if (!runway) { std::cout << "[Error] Runway not found.\n"; return; }
    if (runway->getStatus() != RunwayStatus::Occupied) {
        std::cout << "[Error] Runway " << args[1] << " is not occupied.\n"; return;
    }

    Flight* flight = nullptr;
    for (auto& f : flights) {
        if (f.getAssignedRunwayId() == args[1] && f.getStatus() == FlightStatus::Boarding) {
            flight = &f;
            break;
        }
    }
    if (!flight) { std::cout << "[Error] No boarding flight found on runway " << args[1] << ".\n"; return; }

    Aircraft* ac = findAircraft(flight->getAircraftId());
    if (!ac) { std::cout << "[Error] Aircraft not found.\n"; return; }

    Airline* airline = findAirline(ac->getAirlineName());

    double totalRevenue = flight->getTotalRevenue();
    double airportTax = ac->computeAirportTax(totalRevenue);
    double profit = totalRevenue - airportTax;

    DispatcherCommand cmd;
    cmd.type = DispatcherCommand::Type::FreeRunway;
    cmd.flightId = flight->getFlightId();
    cmd.runwayId = runway->getId();
    cmd.prevFlightStatus = FlightStatus::Boarding;
    cmd.aircraftHealthBefore = ac->getHealth();
    cmd.airlineBalanceBefore = airline ? airline->getBalance() : 0;
    cmd.airportBalanceBefore = Administrator::getInstance()->getAirportBalance();
    undoStack.push_back(cmd);

    runway->free();
    flight->setStatus(FlightStatus::Departed);
    flight->setAssignedRunwayId("");
    ac->decreaseHealth();
    Administrator::getInstance()->addTax(airportTax);
    if (airline) airline->addBalance(profit);

    std::cout << "[System] Runway " << args[1] << " freed. Flight " << flight->getFlightId()
              << " status -> Departed.\n";
    std::string ticketSummary;
    if (ac->getType() == AircraftType::PassengerPlane || ac->getType() == AircraftType::PrivateJet) {
        int stdCnt = 0, lmCnt = 0, vipCnt = 0;
        for (const auto& t : flight->getTickets()) {
            if (t->getType() == TicketType::Standard)   stdCnt++;
            else if (t->getType() == TicketType::LastMinute) lmCnt++;
            else if (t->getType() == TicketType::VIP)    vipCnt++;
        }
        std::string parts;
        if (stdCnt > 0) parts += "Standard";
        if (lmCnt > 0)  { if (!parts.empty()) parts += ", "; parts += "LastMinute"; }
        if (vipCnt > 0) { if (!parts.empty()) parts += ", "; parts += "VIP"; }
        if (!parts.empty()) ticketSummary = " (" + parts + ")";
    }
    std::cout << "[Finance] Ticket Sales: " << totalRevenue << " EUR" << ticketSummary << ". ";

    if (ac->getType() == AircraftType::CargoPlane) {
        std::cout << "Cargo Tax Deducted (" << ac->getCapacity() << "t * 15 EUR): "
                  << airportTax << " EUR. Profit for " << ac->getAirlineName()
                  << ": " << profit << " EUR.\n";
    } else if (ac->getType() == AircraftType::PrivateJet) {
        std::cout << "Airport Tax Deducted (flat): " << airportTax << " EUR. Profit for "
                  << ac->getAirlineName() << ": " << profit << " EUR.\n";
    } else {
        std::cout << "Airport Tax Deducted (10%): " << airportTax << " EUR. Profit for "
                  << ac->getAirlineName() << ": " << profit << " EUR.\n";
    }

    std::cout << "[Health] Aircraft ID: " << ac->getId() << " health decreased by "
              << (int)ac->getHealthDecay() << "%. Current Health: " << ac->getHealth() << "%\n";
}

void Engine::cmdUndo() {
    if (undoStack.empty()) {
        std::cout << "[System] Nothing to undo.\n";
        return;
    }

    DispatcherCommand cmd = undoStack.back();
    undoStack.pop_back();

    if (cmd.type == DispatcherCommand::Type::AssignRunway) {
        Flight* flight = findFlight(cmd.flightId);
        Runway* runway = findRunway(cmd.runwayId);
        std::cout << "[System] Reverting last command (assign-runway " << cmd.runwayId << ")...\n";
        if (flight) flight->setStatus(cmd.prevFlightStatus);
        if (flight) flight->setAssignedRunwayId("");
        if (runway) runway->free();
        std::cout << "[System] Flight " << cmd.flightId << " status reverted to "
                  << toString(cmd.prevFlightStatus)
                  << ". Runway " << cmd.runwayId << " reverted to Free.\n";
    } else {
        Flight* flight = findFlight(cmd.flightId);
        Runway* runway = findRunway(cmd.runwayId);
        std::cout << "[System] Reverting last command (free-runway " << cmd.runwayId << ")...\n";
        if (flight) {
            flight->setStatus(FlightStatus::Boarding);
            flight->setAssignedRunwayId(cmd.runwayId);
        }
        Aircraft* ac = flight ? findAircraft(flight->getAircraftId()) : nullptr;
        if (ac) {
            ac->setHealth(cmd.aircraftHealthBefore);
            Airline* airline = findAirline(ac->getAirlineName());
            if (airline) {
                double totalRevenue = flight->getTotalRevenue();
                double airportTax = ac->computeAirportTax(totalRevenue);
                double profit = totalRevenue - airportTax;
                airline->deductBalance(profit);
            }
        }
        Administrator::getInstance()->addTax(-(Administrator::getInstance()->getAirportBalance() - cmd.airportBalanceBefore));
        if (runway) {
            runway->occupy(ac ? ac->getId() : -1);
        }
        std::cout << "[System] Flight " << cmd.flightId << " status reverted to Boarding. "
                  << "Runway " << cmd.runwayId << " reverted to Occupied. "
                  << "Finances and Health states restored!\n";
    }
}
