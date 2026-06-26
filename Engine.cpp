#include "Engine.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <algorithm>

Engine* Engine::instance = nullptr;

Engine::Engine() {
    users.push_back(Administrator::getInstance());
}

Engine* Engine::getInstance() {
    if (!instance) instance = new Engine();
    return instance;
}

Engine::~Engine() {
    for (User* u : users) {
        if (u->getRole() != UserRole::Administrator)
            delete u;
    }
    for (Aircraft* a : aircraft) delete a;
}

Flight* Engine::findFlight(const std::string& id) {
    for (auto& f : flights) if (f.getFlightId() == id) return &f;
    return nullptr;
}

Aircraft* Engine::findAircraft(int id) {
    for (auto a : aircraft) if (a->getId() == id) return a;
    return nullptr;
}

Runway* Engine::findRunway(const std::string& id) {
    for (auto& r : runways) if (r.getId() == id) return &r;
    return nullptr;
}

Hangar* Engine::findHangar(const std::string& id) {
    for (auto& h : hangars) if (h.getId() == id) return &h;
    return nullptr;
}

Airline* Engine::findAirline(const std::string& name) {
    for (auto& a : airlines) if (a.getName() == name) return &a;
    return nullptr;
}

Passenger* Engine::findPassenger(const std::string& name) {
    for (auto u : users) {
        if (u->getRole() == UserRole::Passenger && u->getUsername() == name)
            return static_cast<Passenger*>(u);
    }
    return nullptr;
}

User* Engine::findUser(const std::string& name) {
    for (auto u : users) if (u->getUsername() == name) return u;
    return nullptr;
}

bool Engine::validateRunwayForAircraft(const Runway& r, const Aircraft& a, std::string& errMsg) const {
    std::string issues;
    if (r.getLength() < a.getMinRunwayLength()) {
        issues += "Length " + std::to_string(r.getLength()) + "m < " +
                  std::to_string(a.getMinRunwayLength()) + "m";
    }
    if (a.needsHeavyDuty() && !r.getHeavyDuty()) {
        if (!issues.empty()) issues += ". ";
        issues += "Missing HeavyDuty flag";
    }
    if (a.needsVIPTerminal() && !r.getVIPTerminal()) {
        if (!issues.empty()) issues += ". ";
        issues += "Missing VIP Terminal flag";
    }
    if (!issues.empty()) {
        errMsg = issues;
        return false;
    }
    return true;
}

void Engine::refundAllPassengers(Flight& flight, bool forceRefundLastMinute) {
    for (const auto& t : flight.getTickets()) {
        if (t->isRefundable() || forceRefundLastMinute) {
            Passenger* p = findPassenger(t->getPassengerName());
            if (p) {
                p->addFunds(t->getPaidAmount());
                std::cout << "[System] Auto-refunding " << std::fixed << std::setprecision(2)
                          << t->getPaidAmount() << " EUR to passenger " << t->getPassengerName() << "...\n";
            }
        }
    }
}

static std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::string cur;
    bool inQuote = false;
    for (char c : line) {
        if (c == '"') {
            inQuote = !inQuote;
        } else if (c == ' ' && !inQuote) {
            if (!cur.empty()) { tokens.push_back(cur); cur.clear(); }
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) tokens.push_back(cur);
    return tokens;
}

void Engine::run() {
    std::cout << std::fixed << std::setprecision(2);
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;
        processCommand(line);
    }
}

void Engine::processCommand(const std::string& line) {
    auto args = tokenize(line);
    if (args.empty()) return;
    const std::string& cmd = args[0];

    if (cmd == "login")    { cmdLogin(args); return; }
    if (cmd == "register") { cmdRegister(args); return; }
    if (cmd == "save")     { cmdSave(); return; }
    if (cmd == "load")     { cmdLoad(); return; }
    if (cmd == "exit" || cmd == "quit") { cmdSave(); exit(0); }

    if (!currentUser) {
        std::cout << "[Error] You must be logged in to use this command.\n";
        return;
    }

    if (cmd == "logout")       { cmdLogout(); return; }
    if (cmd == "help")         { currentUser->printHelp(); return; }
    if (cmd == "view-profile") { currentUser->printProfile(); return; }

    UserRole role = currentUser->getRole();

    if (role == UserRole::Passenger) {
        if (cmd == "add-funds")     { cmdAddFunds(args); return; }
        if (cmd == "list-flights")  { cmdListFlights(args); return; }
        if (cmd == "filter-flights"){ cmdFilterFlights(args); return; }
        if (cmd == "book-ticket")   { cmdBookTicket(args); return; }
        if (cmd == "upgrade-ticket"){ cmdUpgradeTicket(args); return; }
        if (cmd == "add-baggage")   { cmdAddBaggage(args); return; }
        if (cmd == "cancel-ticket") { cmdCancelTicket(args); return; }
        if (cmd == "my-tickets")    { cmdMyTickets(); return; }
    }

    if (role == UserRole::Dispatcher) {
        if (cmd == "list-airspace") { cmdListAirspace(); return; }
        if (cmd == "list-runways")  { cmdListRunways(); return; }
        if (cmd == "assign-runway") { cmdAssignRunway(args); return; }
        if (cmd == "delay-flight")  { cmdDelayFlight(args); return; }
        if (cmd == "free-runway")   { cmdFreeRunway(args); return; }
        if (cmd == "undo")          { cmdUndo(); return; }
    }

    if (role == UserRole::Administrator) {
        if (cmd == "build-runway")       { cmdBuildRunway(args); return; }
        if (cmd == "build-hangar")       { cmdBuildHangar(args); return; }
        if (cmd == "close-runway")       { cmdCloseRunway(args); return; }
        if (cmd == "set-weather")        { cmdSetWeather(args); return; }
        if (cmd == "register-airline")   { cmdRegisterAirline(args); return; }
        if (cmd == "buy-aircraft")       { cmdBuyAircraft(args); return; }
        if (cmd == "clone-aircraft")     { cmdCloneAircraft(args); return; }
        if (cmd == "send-to-hangar")     { cmdSendToHangar(args); return; }
        if (cmd == "schedule-flight")    { cmdScheduleFlight(args); return; }
        if (cmd == "retrieve-from-hangar"){ cmdRetrieveFromHangar(args); return; }
        if (cmd == "cancel-flight")      { cmdCancelFlight(args); return; }
        if (cmd == "flight-revenue")     { cmdFlightRevenue(args); return; }
        if (cmd == "list-fleet")         { cmdListFleet(args); return; }
        if (cmd == "airport-report")     { cmdAirportReport(); return; }
        if (cmd == "audit-airline")      { cmdAuditAirline(args); return; }
    }

    std::cout << "[Error] Unknown command '" << cmd << "' or insufficient permissions.\n";
}

void Engine::cmdLogin(const std::vector<std::string>& args) {
    if (args.size() < 3) { std::cout << "[Error] Usage: login [username] [password]\n"; return; }
    if (currentUser) { std::cout << "[Error] Already logged in. Please logout first.\n"; return; }
    User* u = findUser(args[1]);
    if (!u || !u->checkPassword(args[2])) {
        std::cout << "[Error] Invalid credentials. Please try again.\n";
        return;
    }
    currentUser = u;
    std::cout << "[System] Successfully logged in. Role: ";
    if (u->getRole() == UserRole::Administrator) std::cout << "System Administrator";
    else std::cout << toString(u->getRole());
    std::cout << ".\n";
}

void Engine::cmdRegister(const std::vector<std::string>& args) {
    if (args.size() < 4) {
        std::cout << "[Error] Usage: register [username] [password] [Passenger|Dispatcher]\n";
        return;
    }
    const std::string& uname = args[1];
    const std::string& pass = args[2];
    const std::string& roleStr = args[3];

    if (roleStr == "Administrator") {
        std::cout << "[Error] Cannot register a second Administrator.\n";
        return;
    }
    UserRole parsedRole;
    if (!parseUserRole(roleStr, parsedRole) || parsedRole == UserRole::Administrator) {
        std::cout << "[Error] Role must be Passenger or Dispatcher.\n";
        return;
    }
    if (findUser(uname)) {
        std::cout << "[Error] Username '" << uname << "' is already taken.\n";
        return;
    }

    User* newUser = nullptr;
    if (parsedRole == UserRole::Passenger) newUser = new Passenger(uname, pass);
    else                                   newUser = new Dispatcher(uname, pass);
    users.push_back(newUser);
    std::cout << "[System] User '" << uname << "' registered successfully (Role: " << roleStr << ").\n";
}

void Engine::cmdLogout() {
    if (!currentUser) return;
    undoStack.clear();
    currentUser = nullptr;
    std::cout << "[System] Logged out successfully.\n";
}
