#include "User.h"
#include <iostream>

Administrator* Administrator::instance = nullptr;

void User::serialize(std::ostream& out) const {
    auto writeStr = [&](const std::string& s) {
        size_t len = s.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(s.c_str(), len);
    };
    writeStr(username);
    writeStr(password);
}

void User::deserialize(std::istream& in) {
    auto readStr = [&](std::string& s) {
        size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        s.resize(len);
        in.read(&s[0], len);
    };
    readStr(username);
    readStr(password);
}

void Passenger::printProfile() const {
    std::cout << "[Profile] User: " << username << " | Role: Passenger | Balance: "
              << balance << " EUR\n";
}

void Passenger::printHelp() const {
    std::cout << "[System] Available commands for Passenger:\n"
              << "  add-funds [amount]\n"
              << "  list-flights [destination]\n"
              << "  filter-flights [max_price]\n"
              << "  book-ticket [flight_id] [ticket_type]\n"
              << "  upgrade-ticket [flight_id] [new_ticket_type]\n"
              << "  add-baggage [flight_id] [weight]\n"
              << "  cancel-ticket [flight_id]\n"
              << "  my-tickets\n"
              << "  view-profile\n"
              << "  logout\n";
}

void Passenger::serialize(std::ostream& out) const {
    User::serialize(out);
    out.write(reinterpret_cast<const char*>(&balance), sizeof(balance));
}

void Passenger::deserialize(std::istream& in) {
    User::deserialize(in);
    in.read(reinterpret_cast<char*>(&balance), sizeof(balance));
}

void Dispatcher::printProfile() const {
    std::cout << "[Profile] User: " << username << " | Role: Dispatcher\n";
}

void Dispatcher::printHelp() const {
    std::cout << "[System] Available commands for Dispatcher:\n"
              << "  list-airspace\n"
              << "  list-runways\n"
              << "  assign-runway [flight_id] [runway_id]\n"
              << "  delay-flight [flight_id] [reason]\n"
              << "  free-runway [runway_id]\n"
              << "  undo\n"
              << "  view-profile\n"
              << "  logout\n";
}

void Administrator::printProfile() const {
    std::cout << "[Profile] User: " << username << " | Role: System Administrator | Privilege: ALL_ACCESS\n";
}

void Administrator::printHelp() const {
    std::cout << "[System] Available commands for Administrator:\n"
              << "  build-runway [id] [length] [-ils] [-vip] [-heavy]\n"
              << "  build-hangar [id] [capacity] [repair_fee]\n"
              << "  close-runway [runway_id]\n"
              << "  set-weather [SUNNY/STORM]\n"
              << "  register-airline [name] [initial_capital]\n"
              << "  buy-aircraft [airline_name] [type] [model] [capacity/tonnage]\n"
              << "  clone-aircraft [id] [count]\n"
              << "  send-to-hangar [aircraft_id] [hangar_id]\n"
              << "  schedule-flight [flight_id] [aircraft_id] [destination] [base_price]\n"
              << "  retrieve-from-hangar [aircraft_id]\n"
              << "  cancel-flight [flight_id]\n"
              << "  flight-revenue [flight_id]\n"
              << "  list-fleet [airline_name]\n"
              << "  airport-report\n"
              << "  audit-airline [airline_name]\n"
              << "  view-profile\n"
              << "  logout\n"
              << "  save\n"
              << "  load\n";
}

void Administrator::serialize(std::ostream& out) const {
    User::serialize(out);
    out.write(reinterpret_cast<const char*>(&airportBalance), sizeof(airportBalance));
}

void Administrator::deserialize(std::istream& in) {
    User::deserialize(in);
    in.read(reinterpret_cast<char*>(&airportBalance), sizeof(airportBalance));
}
