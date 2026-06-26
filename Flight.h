#pragma once
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include "Enums.h"
#include "Ticket.h"

class Flight {
private:
    std::string flightId;
    int         aircraftId;
    std::string destination;
    double      basePrice;
    FlightStatus status;
    std::string  delayReason;
    std::string  assignedRunwayId;

    std::vector<std::unique_ptr<Ticket>> tickets;

public:
    Flight() : aircraftId(-1), basePrice(0), status(FlightStatus::Scheduled) {}
    Flight(const std::string& fid, int aid, const std::string& dest, double price)
        : flightId(fid), aircraftId(aid), destination(dest), basePrice(price),
          status(FlightStatus::Scheduled) {}

    Flight(Flight&&) noexcept = default;
    Flight& operator=(Flight&&) noexcept = default;

    Flight(const Flight& other)
        : flightId(other.flightId), aircraftId(other.aircraftId),
          destination(other.destination), basePrice(other.basePrice),
          status(other.status), delayReason(other.delayReason),
          assignedRunwayId(other.assignedRunwayId)
    {
        for (const auto& t : other.tickets)
            tickets.push_back(t->clone());
    }

    Flight& operator=(const Flight& other) {
        if (this != &other) {
            flightId = other.flightId;
            aircraftId = other.aircraftId;
            destination = other.destination;
            basePrice = other.basePrice;
            status = other.status;
            delayReason = other.delayReason;
            assignedRunwayId = other.assignedRunwayId;
            tickets.clear();
            for (const auto& t : other.tickets)
                tickets.push_back(t->clone());
        }
        return *this;
    }

    const std::string& getFlightId()        const { return flightId; }
    int                getAircraftId()      const { return aircraftId; }
    const std::string& getDestination()     const { return destination; }
    double             getBasePrice()       const { return basePrice; }
    FlightStatus       getStatus()          const { return status; }
    const std::string& getDelayReason()     const { return delayReason; }
    const std::string& getAssignedRunwayId()const { return assignedRunwayId; }

    void setStatus(FlightStatus s)               { status = s; }
    void setDelayReason(const std::string& r)    { delayReason = r; }
    void setAssignedRunwayId(const std::string& rid){ assignedRunwayId = rid; }

    int getTicketCount() const { return (int)tickets.size(); }

    void addTicket(std::unique_ptr<Ticket> t) {
        tickets.push_back(std::move(t));
    }

    bool removeTicket(const std::string& passengerName, TicketType type) {
        for (int i = 0; i < (int)tickets.size(); i++) {
            if (tickets[i]->getPassengerName() == passengerName &&
                tickets[i]->getType() == type) {
                tickets.erase(tickets.begin() + i);
                return true;
            }
        }
        return false;
    }

    Ticket* findTicket(const std::string& passengerName) {
        for (auto& t : tickets)
            if (t->getPassengerName() == passengerName) return t.get();
        return nullptr;
    }

    const std::vector<std::unique_ptr<Ticket>>& getTickets() const { return tickets; }

    int countTicketsForPassenger(const std::string& passengerName) const {
        int cnt = 0;
        for (const auto& t : tickets)
            if (t->getPassengerName() == passengerName) cnt++;
        return cnt;
    }

    bool upgradeToVIP(const std::string& passengerName, double newPrice) {
        for (size_t i = 0; i < tickets.size(); i++) {
            if (tickets[i]->getPassengerName() == passengerName &&
                tickets[i]->getType() != TicketType::VIP) {
                double oldBaggage = tickets[i]->getBaggageWeight();
                auto vip = std::make_unique<VIPTicket>(passengerName, flightId, newPrice);
                if (oldBaggage > 20.0) vip->setBaggageWeight(oldBaggage);
                tickets[i] = std::move(vip);
                return true;
            }
        }
        return false;
    }

    double getTotalRevenue() const {
        double total = 0;
        for (const auto& t : tickets) total += t->getPaidAmount();
        return total;
    }

    std::string getStatusName() const { return toString(status); }

    void serialize(std::ostream& out) const;
    void deserialize(std::istream& in);
};
