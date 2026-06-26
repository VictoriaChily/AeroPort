#pragma once
#include <string>
#include <fstream>
#include "Enums.h"

class Aircraft {
protected:
    int id;
    std::string model;
    double health;
    std::string airlineName;

public:
    Aircraft() = default;
    Aircraft(int id, const std::string& model, const std::string& airline)
        : id(id), model(model), health(100.0), airlineName(airline) {}
    virtual ~Aircraft() = default;

    int getId() const { return id; }
    const std::string& getModel() const { return model; }
    double getHealth() const { return health; }
    const std::string& getAirlineName() const { return airlineName; }

    void setHealth(double h) { health = h; }
    bool isOperational() const { return health >= 20.0; }

    virtual AircraftType getType() const = 0;
    std::string getTypeName() const { return toString(getType()); }
    virtual int getCapacity() const = 0;
    virtual int getMinRunwayLength() const = 0;
    virtual bool needsHeavyDuty() const = 0;
    virtual bool needsVIPTerminal() const = 0;
    virtual double getHealthDecay() const = 0;
    virtual double computeAirportTax(double totalTicketRevenue) const = 0;

    void decreaseHealth() {
        health -= getHealthDecay();
        if (health < 0) health = 0;
    }

    virtual Aircraft* clone(int newId) const = 0;

    virtual void serialize(std::ostream& out) const;
    virtual void deserialize(std::istream& in);
};

class PassengerPlane : public Aircraft {
private:
    int capacity;
public:
    PassengerPlane() = default;
    PassengerPlane(int id, const std::string& model, const std::string& airline, int cap)
        : Aircraft(id, model, airline), capacity(cap) {}

    AircraftType getType() const override { return AircraftType::PassengerPlane; }
    int getCapacity() const override { return capacity; }
    int getMinRunwayLength() const override { return 2000; }
    bool needsHeavyDuty() const override { return false; }
    bool needsVIPTerminal() const override { return false; }
    double getHealthDecay() const override { return 35.0; }
    double computeAirportTax(double totalTicketRevenue) const override {
        return totalTicketRevenue * 0.10;
    }
    Aircraft* clone(int newId) const override {
        return new PassengerPlane(newId, model, airlineName, capacity);
    }
    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;
};

class CargoPlane : public Aircraft {
private:
    int tonnage;
public:
    CargoPlane() = default;
    CargoPlane(int id, const std::string& model, const std::string& airline, int tons)
        : Aircraft(id, model, airline), tonnage(tons) {}

    AircraftType getType() const override { return AircraftType::CargoPlane; }
    int getCapacity() const override { return tonnage; }
    int getMinRunwayLength() const override { return 3000; }
    bool needsHeavyDuty() const override { return true; }
    bool needsVIPTerminal() const override { return false; }
    double getHealthDecay() const override { return 45.0; }
    double computeAirportTax(double /*totalTicketRevenue*/) const override {
        return tonnage * 15.0;
    }
    Aircraft* clone(int newId) const override {
        return new CargoPlane(newId, model, airlineName, tonnage);
    }
    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;
};

class PrivateJet : public Aircraft {
public:
    PrivateJet() = default;
    PrivateJet(int id, const std::string& model, const std::string& airline)
        : Aircraft(id, model, airline) {}

    AircraftType getType() const override { return AircraftType::PrivateJet; }
    int getCapacity() const override { return 12; }
    int getMinRunwayLength() const override { return 1000; }
    bool needsHeavyDuty() const override { return false; }
    bool needsVIPTerminal() const override { return true; }
    double getHealthDecay() const override { return 25.0; }
    double computeAirportTax(double /*totalTicketRevenue*/) const override {
        return 5000.0;
    }
    Aircraft* clone(int newId) const override {
        return new PrivateJet(newId, model, airlineName);
    }
    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;
};
