#pragma once
#include <string>
#include <vector>
#include <memory>
#include <ostream>
#include "Enums.h"

class Ticket {
protected:
    std::string passengerName;
    std::string flightId;
    double paidAmount;
    double baggageWeight;

public:
    Ticket() = default;
    Ticket(const std::string& passenger, const std::string& flight, double amount)
        : passengerName(passenger), flightId(flight), paidAmount(amount), baggageWeight(0.0) {}

    virtual ~Ticket() = default;

    Ticket(const Ticket&) = default;
    Ticket& operator=(const Ticket&) = default;
    Ticket(Ticket&&) noexcept = default;
    Ticket& operator=(Ticket&&) noexcept = default;

    const std::string& getPassengerName() const { return passengerName; }
    const std::string& getFlightId()      const { return flightId; }
    double getPaidAmount()    const { return paidAmount; }
    double getBaggageWeight() const { return baggageWeight; }

    void setPaidAmount(double a)    { paidAmount = a; }
    void setBaggageWeight(double w) { baggageWeight = w; }
    void addBaggageWeight(double w) { baggageWeight += w; }

    virtual TicketType  getType()       const = 0;
    virtual std::string getTypeName()   const = 0;
    virtual bool        isRefundable()  const = 0;
    virtual double      computePrice(double basePrice) const = 0;

    bool operator==(const Ticket& other) const {
        return passengerName == other.passengerName &&
               flightId      == other.flightId      &&
               getType()     == other.getType();
    }

    virtual std::unique_ptr<Ticket> clone() const = 0;

    virtual void print() const;

    virtual void serialize(std::ostream& out) const;
    virtual void deserialize(std::istream& in);
};


class StandardTicket : public Ticket {
public:
    StandardTicket() = default;
    StandardTicket(const std::string& passenger, const std::string& flight, double amount)
        : Ticket(passenger, flight, amount) {}

    TicketType  getType()      const override { return TicketType::Standard; }
    std::string getTypeName()  const override { return "Standard"; }
    bool        isRefundable() const override { return true; }
    double      computePrice(double basePrice) const override { return basePrice; }

    std::unique_ptr<Ticket> clone() const override {
        return std::make_unique<StandardTicket>(*this);
    }

    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;
};

class LastMinuteTicket : public Ticket {
public:
    LastMinuteTicket() = default;
    LastMinuteTicket(const std::string& passenger, const std::string& flight, double amount)
        : Ticket(passenger, flight, amount) {}

    TicketType  getType()      const override { return TicketType::LastMinute; }
    std::string getTypeName()  const override { return "LastMinute"; }
    bool        isRefundable() const override { return false; }
    double      computePrice(double basePrice) const override { return basePrice * 0.5; }

    std::unique_ptr<Ticket> clone() const override {
        return std::make_unique<LastMinuteTicket>(*this);
    }

    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;
};

class VIPTicket : public Ticket {
public:
    VIPTicket() = default;
    VIPTicket(const std::string& passenger, const std::string& flight, double amount)
        : Ticket(passenger, flight, amount) { baggageWeight = 20.0; }

    TicketType  getType()      const override { return TicketType::VIP; }
    std::string getTypeName()  const override { return "VIP"; }
    bool        isRefundable() const override { return true; }
    double      computePrice(double basePrice) const override { return basePrice * 2.0; }

    std::unique_ptr<Ticket> clone() const override {
        return std::make_unique<VIPTicket>(*this);
    }

    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;
};

class TicketFactory {
public:
    template<typename T>
    static std::unique_ptr<Ticket> createTyped(
            const std::string& passenger,
            const std::string& flight,
            double basePrice)
    {
        T dummy;
        double price = dummy.computePrice(basePrice);
        return std::make_unique<T>(passenger, flight, price);
    }

    static std::unique_ptr<Ticket> create(
            TicketType type,
            const std::string& passenger,
            const std::string& flight,
            double basePrice);

    static std::unique_ptr<Ticket> createOrThrow(
            TicketType type,
            const std::string& passenger,
            const std::string& flight,
            double basePrice);
};

template<typename TicketBase>
class TicketCollection {
private:
    std::vector<std::unique_ptr<TicketBase>> items;
public:
    void add(std::unique_ptr<TicketBase> t) {
        items.push_back(std::move(t));
    }

    TicketCollection() = default;
    TicketCollection(TicketCollection&&) noexcept = default;
    TicketCollection& operator=(TicketCollection&&) noexcept = default;

    TicketCollection(const TicketCollection& other) {
        for (const auto& t : other.items)
            items.push_back(t->clone());
    }
    TicketCollection& operator=(const TicketCollection& other) {
        if (this != &other) {
            items.clear();
            for (const auto& t : other.items)
                items.push_back(t->clone());
        }
        return *this;
    }

    size_t size() const { return items.size(); }
    bool   empty() const { return items.empty(); }

    TicketBase*       operator[](size_t i)       { return items[i].get(); }
    const TicketBase* operator[](size_t i) const { return items[i].get(); }

    auto begin()       { return items.begin(); }
    auto end()         { return items.end(); }
    auto begin() const { return items.cbegin(); }
    auto end()   const { return items.cend(); }

    void remove(size_t i) {
        if (i < items.size()) items.erase(items.begin() + i);
    }

    friend std::ostream& operator<<(std::ostream& os, const TicketCollection<TicketBase>& col) {
        for (size_t i = 0; i < col.items.size(); ++i) {
            os << static_cast<int>(i+1) << ". ";
            col.items[i]->print();
            os << '\n';
        }
        return os;
    }
};
