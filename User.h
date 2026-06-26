#pragma once
#include <string>
#include <fstream>
#include "Enums.h"

class User {
protected:
    std::string username;
    std::string password;

public:
    User() = default;
    User(const std::string& u, const std::string& p) : username(u), password(p) {}
    virtual ~User() = default;

    const std::string& getUsername() const { return username; }
    const std::string& getPassword() const { return password; }

    bool checkPassword(const std::string& p) const { return password == p; }

    virtual UserRole getRole() const = 0;
    virtual std::string getRoleName() const = 0;
    virtual void printProfile() const = 0;
    virtual void printHelp() const = 0;

    virtual void serialize(std::ostream& out) const;
    virtual void deserialize(std::istream& in);
};

class Passenger : public User {
private:
    double balance;

public:
    Passenger() : balance(0) {}
    Passenger(const std::string& u, const std::string& p) : User(u, p), balance(0) {}

    UserRole getRole() const override { return UserRole::Passenger; }
    std::string getRoleName() const override { return "Passenger"; }
    double getBalance() const { return balance; }
    void addFunds(double amount) { balance += amount; }
    void deductFunds(double amount) {
        balance -= amount;
        if (balance < 0.0) balance = 0.0;
    }

    void printProfile() const override;
    void printHelp() const override;

    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;
};

class Dispatcher : public User {
public:
    Dispatcher() = default;
    Dispatcher(const std::string& u, const std::string& p) : User(u, p) {}

    UserRole getRole() const override { return UserRole::Dispatcher; }
    std::string getRoleName() const override { return "Dispatcher"; }

    void printProfile() const override;
    void printHelp() const override;

    void serialize(std::ostream& out) const override {}
    void deserialize(std::istream& in) override {}
};

class Administrator : public User {
private:
    double airportBalance;
    static Administrator* instance;
    Administrator() : User("admin","admin"), airportBalance(0) {}

public:
    static Administrator* getInstance() {
        if (!instance) instance = new Administrator();
        return instance;
    }

    static Administrator* getOrCreate() { return getInstance(); }

    UserRole getRole() const override { return UserRole::Administrator; }
    std::string getRoleName() const override { return "Administrator"; }
    double getAirportBalance() const { return airportBalance; }
    void addTax(double amount) { airportBalance += amount; }

    void printProfile() const override;
    void printHelp() const override;

    void serialize(std::ostream& out) const override;
    void deserialize(std::istream& in) override;

    Administrator(const Administrator&) = delete;
    Administrator& operator=(const Administrator&) = delete;
};
