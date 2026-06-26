#include "Ticket.h"
#include <iostream>
#include <fstream>
#include <stdexcept>

void Ticket::print() const {
    std::cout << "Flight: " << flightId
              << " | Type: "    << getTypeName()
              << " | Paid: "    << paidAmount    << " EUR"
              << " | Baggage: " << baggageWeight << " kg";
}

void Ticket::serialize(std::ostream& out) const {
    size_t len = passengerName.size();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(passengerName.c_str(), len);

    len = flightId.size();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(flightId.c_str(), len);

    out.write(reinterpret_cast<const char*>(&paidAmount),    sizeof(paidAmount));
    out.write(reinterpret_cast<const char*>(&baggageWeight), sizeof(baggageWeight));
}

void Ticket::deserialize(std::istream& in) {
    size_t len;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    passengerName.resize(len);
    in.read(&passengerName[0], len);

    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    flightId.resize(len);
    in.read(&flightId[0], len);

    in.read(reinterpret_cast<char*>(&paidAmount),    sizeof(paidAmount));
    in.read(reinterpret_cast<char*>(&baggageWeight), sizeof(baggageWeight));
}

void StandardTicket::serialize(std::ostream& out) const {
    TicketType t = getType();
    out.write(reinterpret_cast<const char*>(&t), sizeof(t));
    Ticket::serialize(out);
}
void StandardTicket::deserialize(std::istream& in) {
    Ticket::deserialize(in);
}

void LastMinuteTicket::serialize(std::ostream& out) const {
    TicketType t = getType();
    out.write(reinterpret_cast<const char*>(&t), sizeof(t));
    Ticket::serialize(out);
}
void LastMinuteTicket::deserialize(std::istream& in) {
    Ticket::deserialize(in);
}

void VIPTicket::serialize(std::ostream& out) const {
    TicketType t = getType();
    out.write(reinterpret_cast<const char*>(&t), sizeof(t));
    Ticket::serialize(out);
}
void VIPTicket::deserialize(std::istream& in) {
    Ticket::deserialize(in);
}

std::unique_ptr<Ticket> TicketFactory::create(
        TicketType type,
        const std::string& passenger,
        const std::string& flight,
        double basePrice)
{
    switch (type) {
        case TicketType::Standard:
            return createTyped<StandardTicket>(passenger, flight, basePrice);
        case TicketType::LastMinute:
            return createTyped<LastMinuteTicket>(passenger, flight, basePrice);
        case TicketType::VIP:
            return createTyped<VIPTicket>(passenger, flight, basePrice);
    }
    return nullptr;
}

std::unique_ptr<Ticket> TicketFactory::createOrThrow(
        TicketType type,
        const std::string& passenger,
        const std::string& flight,
        double basePrice)
{
    auto t = create(type, passenger, flight, basePrice);
    if (!t) {
        throw std::invalid_argument("TicketFactory: unknown TicketType");
    }
    return t;
}
