#include "Engine.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

void Engine::cmdAddFunds(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: add-funds [amount]\n"; return; }
    try {
        double amount = std::stod(args[1]);
        if (amount <= 0) { std::cout << "[Error] Amount must be positive.\n"; return; }
        Passenger* p = static_cast<Passenger*>(currentUser);
        p->addFunds(amount);
        std::cout << "[System] Funds added successfully. New balance: " << p->getBalance() << " EUR\n";
    } catch (const std::invalid_argument&) {
        std::cout << "[Error] Invalid amount format.\n";
    }
}

void Engine::cmdListFlights(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: list-flights [destination]\n"; return; }
    const std::string& dest = args[1];
    std::cout << "Available flights to " << dest << ":\n";
    int num = 1;
    for (const auto& f : flights) {
        if (f.getDestination() == dest &&
            (f.getStatus() == FlightStatus::Scheduled || f.getStatus() == FlightStatus::Delayed)) {
            std::cout << num++ << ". " << f.getFlightId() << " | Status: " << toString(f.getStatus())
                      << " | Base Price: " << f.getBasePrice() << " EUR\n";
        }
    }
    if (num == 1) std::cout << "  No flights found.\n";
}

void Engine::cmdFilterFlights(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: filter-flights [max_price]\n"; return; }
    try {
        double maxPrice = std::stod(args[1]);
        std::cout << "Filtered flights (Price < " << maxPrice << " EUR):\n";
        int num = 1;
        for (const auto& f : flights) {
            if ((f.getStatus() == FlightStatus::Scheduled || f.getStatus() == FlightStatus::Delayed)
                && f.getBasePrice() < maxPrice) {
                std::cout << num++ << ". " << f.getFlightId() << " (" << f.getDestination()
                          << ") - " << f.getBasePrice() << " EUR\n";
            }
        }
        if (num == 1) std::cout << "  No flights found.\n";
    } catch (const std::invalid_argument&) {
        std::cout << "[Error] Invalid price format.\n";
    }
}

void Engine::cmdBookTicket(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        std::cout << "[Error] Usage: book-ticket [flight_id] [Standard|LastMinute|VIP]\n";
        return;
    }

    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight '" << args[1] << "' not found.\n"; return; }

    if (flight->getStatus() != FlightStatus::Scheduled &&
        flight->getStatus() != FlightStatus::Delayed) {
        std::cout << "[Error] Flight is not open for booking (status: "
                  << toString(flight->getStatus()) << ").\n";
        return;
    }

    TicketType ttype;
    if (!parseTicketType(args[2], ttype)) {
        std::cout << "[Error] Invalid ticket type. Use Standard, LastMinute or VIP.\n";
        return;
    }

    Aircraft* ac = findAircraft(flight->getAircraftId());
    if (!ac) { std::cout << "[Error] Aircraft not found.\n"; return; }

    if (ac->getType() == AircraftType::CargoPlane && ttype == TicketType::VIP) {
        std::cout << "[Error] You cannot purchase VIP tickets for Cargo flights!\n";
        return;
    }

    if (flight->getTicketCount() >= ac->getCapacity()) {
        std::cout << "[Error] No available seats/slots on this flight.\n";
        return;
    }

    Passenger* p = static_cast<Passenger*>(currentUser);

    std::unique_ptr<Ticket> ticket;
    try {
        ticket = TicketFactory::createOrThrow(ttype, p->getUsername(),
                                              flight->getFlightId(),
                                              flight->getBasePrice());
    } catch (const std::invalid_argument& ex) {
        std::cout << "[Error] " << ex.what() << "\n";
        return;
    }

    double price = ticket->getPaidAmount();

    if (p->getBalance() < price) {
        std::cout << "[Error] Insufficient funds! Your balance: " << p->getBalance()
                  << " EUR. Ticket price: " << price << " EUR.\n";
        return;
    }

    p->deductFunds(price);

    if (ac->getType() == AircraftType::CargoPlane) {
        std::cout << "[Success] Reserved 1 ton of cargo space for " << flight->getFlightId()
                  << ". Paid: " << price << " EUR. Current balance: " << p->getBalance() << " EUR\n";
    } else {
        std::cout << "[Success] " << args[2] << " ticket booked for " << flight->getFlightId()
                  << ". Paid: " << price << " EUR";
        if (ttype == TicketType::LastMinute) std::cout << " (50% discount)";
        std::cout << ". Current balance: " << p->getBalance() << " EUR\n";
    }

    flight->addTicket(std::move(ticket));
}

void Engine::cmdUpgradeTicket(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: upgrade-ticket [flight_id] [new_type]\n"; return; }
    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight not found.\n"; return; }
    if (flight->getStatus() != FlightStatus::Scheduled && flight->getStatus() != FlightStatus::Delayed) {
        std::cout << "[Error] Flight is not in a bookable state.\n"; return;
    }

    Passenger* p = static_cast<Passenger*>(currentUser);
    Ticket* t = flight->findTicket(p->getUsername());
    if (!t) { std::cout << "[Error] You have no ticket for this flight.\n"; return; }

    TicketType newType;
    if (args[2] != "VIP" || !parseTicketType(args[2], newType)) {
        std::cout << "[Error] Can only upgrade to VIP.\n"; return;
    }

    if (t->getType() == TicketType::VIP) {
        std::cout << "[Error] Ticket is already VIP.\n"; return;
    }

    VIPTicket dummy;
    double newPrice = dummy.computePrice(flight->getBasePrice());
    double diff = newPrice - t->getPaidAmount();
    if (diff < 0) diff = 0;

    if (p->getBalance() < diff) {
        std::cout << "[Error] Insufficient funds. Need " << diff << " EUR more.\n"; return;
    }

    p->deductFunds(diff);
    std::string oldTypeName = t->getTypeName();
    flight->upgradeToVIP(p->getUsername(), newPrice);
    std::cout << "[Success] " << oldTypeName
              << " ticket upgraded to VIP (+20kg free baggage). Paid difference: "
              << diff << " EUR. Current balance: " << p->getBalance() << " EUR\n";
}

void Engine::cmdAddBaggage(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: add-baggage [flight_id] [weight]\n"; return; }
    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight not found.\n"; return; }
    if (flight->getStatus() != FlightStatus::Scheduled && flight->getStatus() != FlightStatus::Delayed) {
        std::cout << "[Error] Cannot add baggage after boarding.\n"; return;
    }

    try {
        double weight = std::stod(args[2]);
        if (weight <= 0) { std::cout << "[Error] Weight must be positive.\n"; return; }

        Passenger* p = static_cast<Passenger*>(currentUser);
        Ticket* t = flight->findTicket(p->getUsername());
        if (!t) { std::cout << "[Error] You have no ticket for this flight.\n"; return; }

        double fee = weight * 5.0;
        if (p->getBalance() < fee) {
            std::cout << "[Error] Insufficient funds. Fee: " << fee << " EUR.\n"; return;
        }

        p->deductFunds(fee);
        t->addBaggageWeight(weight);
        std::cout << "[Success] Added " << weight << " kg baggage to " << args[1]
                  << " ticket. Fee: " << fee << " EUR. Current balance: " << p->getBalance() << " EUR\n";
    } catch (const std::invalid_argument&) {
        std::cout << "[Error] Invalid weight format.\n";
    }
}

void Engine::cmdCancelTicket(const std::vector<std::string>& args) {
    if (args.size() < 2) { std::cout << "[Error] Usage: cancel-ticket [flight_id]\n"; return; }
    Flight* flight = findFlight(args[1]);
    if (!flight) { std::cout << "[Error] Flight not found.\n"; return; }
    if (flight->getStatus() != FlightStatus::Scheduled && flight->getStatus() != FlightStatus::Delayed) {
        std::cout << "[Error] Cannot cancel ticket for a flight that is not Scheduled/Delayed.\n"; return;
    }

    Passenger* p = static_cast<Passenger*>(currentUser);
    int count = flight->countTicketsForPassenger(p->getUsername());
    if (count == 0) { std::cout << "[Error] You have no tickets for this flight.\n"; return; }

    Ticket* toCancel = nullptr;
    for (const auto& t : flight->getTickets()) {
        if (t->getPassengerName() == p->getUsername()) {
            if (t->getType() == TicketType::VIP)      { toCancel = t.get(); break; }
            if (t->getType() == TicketType::Standard)   toCancel = t.get();
        }
    }

    if (!toCancel) {
        std::cout << "[Error] Your remaining ticket for " << args[1]
                  << " is 'LastMinute' type, which is non-refundable!\n";
        return;
    }

    if (count > 1) {
        std::cout << "[System] Multiple tickets found for " << args[1]
                  << ". Auto-selecting the highest class refundable ticket ("
                  << toCancel->getTypeName() << ")...\n";
    }

    double refund = toCancel->getPaidAmount();
    TicketType cancelled = toCancel->getType();
    std::string cancelledName = toCancel->getTypeName();
    flight->removeTicket(p->getUsername(), cancelled);
    p->addFunds(refund);
    std::cout << "[Success] " << cancelledName << " ticket for " << args[1]
              << " cancelled. Refunded: " << refund << " EUR. Current balance: " << p->getBalance() << " EUR\n";
}

void Engine::cmdMyTickets() {
    Passenger* p = static_cast<Passenger*>(currentUser);
    std::cout << "Your active tickets:\n";
    int num = 1;
    for (const auto& f : flights) {
        for (const auto& t : f.getTickets()) {
            if (t->getPassengerName() == p->getUsername()) {
                std::cout << num++ << ". Flight: " << f.getFlightId()
                          << " | Type: "    << t->getTypeName()
                          << " | Paid: "    << t->getPaidAmount()    << " EUR"
                          << " | Baggage: " << t->getBaggageWeight() << " kg"
                          << " | Status: "  << toString(f.getStatus()) << "\n";
            }
        }
    }
    if (num == 1) std::cout << "  No tickets found.\n";
}
