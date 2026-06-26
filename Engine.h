#pragma once
#include <string>
#include <vector>
#include <memory>
#include "User.h"
#include "Aircraft.h"
#include "Flight.h"
#include "Runway.h"
#include "Hangar.h"
#include "Airline.h"
#include "Enums.h"

struct DispatcherCommand {
    enum class Type { AssignRunway, FreeRunway };
    Type type;
    std::string flightId;
    std::string runwayId;
    FlightStatus prevFlightStatus;
    double aircraftHealthBefore;
    double airlineBalanceBefore;
    double airportBalanceBefore;
};

class Engine {
private:
    static Engine* instance;
    Engine();

    User* currentUser = nullptr;
    Weather weather = Weather::Sunny;
    int nextAircraftId = 1;

    std::vector<User*> users;
    std::vector<Aircraft*> aircraft;
    std::vector<Flight> flights;
    std::vector<Runway> runways;
    std::vector<Hangar> hangars;
    std::vector<Airline> airlines;

    std::vector<DispatcherCommand> undoStack;

    Flight* findFlight(const std::string& id);
    Aircraft* findAircraft(int id);
    Runway* findRunway(const std::string& id);
    Hangar* findHangar(const std::string& id);
    Airline* findAirline(const std::string& name);
    Passenger* findPassenger(const std::string& name);
    User* findUser(const std::string& name);

    void refundAllPassengers(Flight& flight, bool forceRefundLastMinute = false);
    bool validateRunwayForAircraft(const Runway& r, const Aircraft& a, std::string& errMsg) const;

public:
    static Engine* getInstance();
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    void run();

    void processCommand(const std::string& line);

    void cmdLogin(const std::vector<std::string>& args);
    void cmdRegister(const std::vector<std::string>& args);
    void cmdSave();
    void cmdLoad();
    void cmdLogout();

    void cmdAddFunds(const std::vector<std::string>& args);
    void cmdListFlights(const std::vector<std::string>& args);
    void cmdFilterFlights(const std::vector<std::string>& args);
    void cmdBookTicket(const std::vector<std::string>& args);
    void cmdUpgradeTicket(const std::vector<std::string>& args);
    void cmdAddBaggage(const std::vector<std::string>& args);
    void cmdCancelTicket(const std::vector<std::string>& args);
    void cmdMyTickets();

    void cmdListAirspace();
    void cmdListRunways();
    void cmdAssignRunway(const std::vector<std::string>& args);
    void cmdDelayFlight(const std::vector<std::string>& args);
    void cmdFreeRunway(const std::vector<std::string>& args);
    void cmdUndo();

    void cmdBuildRunway(const std::vector<std::string>& args);
    void cmdBuildHangar(const std::vector<std::string>& args);
    void cmdCloseRunway(const std::vector<std::string>& args);
    void cmdSetWeather(const std::vector<std::string>& args);
    void cmdRegisterAirline(const std::vector<std::string>& args);
    void cmdBuyAircraft(const std::vector<std::string>& args);
    void cmdCloneAircraft(const std::vector<std::string>& args);
    void cmdSendToHangar(const std::vector<std::string>& args);
    void cmdScheduleFlight(const std::vector<std::string>& args);
    void cmdRetrieveFromHangar(const std::vector<std::string>& args);
    void cmdCancelFlight(const std::vector<std::string>& args);
    void cmdFlightRevenue(const std::vector<std::string>& args);
    void cmdListFleet(const std::vector<std::string>& args);
    void cmdAirportReport();
    void cmdAuditAirline(const std::vector<std::string>& args);
};
