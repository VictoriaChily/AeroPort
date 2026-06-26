#include "Flight.h"
#include <stdexcept>

void Flight::serialize(std::ostream& out) const {
    auto writeStr = [&](const std::string& s) {
        size_t len = s.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(s.c_str(), len);
    };

    writeStr(flightId);
    out.write(reinterpret_cast<const char*>(&aircraftId), sizeof(aircraftId));
    writeStr(destination);
    out.write(reinterpret_cast<const char*>(&basePrice), sizeof(basePrice));
    out.write(reinterpret_cast<const char*>(&status),    sizeof(status));
    writeStr(delayReason);
    writeStr(assignedRunwayId);

    size_t cnt = tickets.size();
    out.write(reinterpret_cast<const char*>(&cnt), sizeof(cnt));
    for (const auto& t : tickets) {
        t->serialize(out);
    }
}

void Flight::deserialize(std::istream& in) {
    auto readStr = [&](std::string& s) {
        size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        s.resize(len);
        in.read(&s[0], len);
    };

    readStr(flightId);
    in.read(reinterpret_cast<char*>(&aircraftId), sizeof(aircraftId));
    readStr(destination);
    in.read(reinterpret_cast<char*>(&basePrice), sizeof(basePrice));
    in.read(reinterpret_cast<char*>(&status),    sizeof(status));
    readStr(delayReason);
    readStr(assignedRunwayId);

    size_t cnt;
    in.read(reinterpret_cast<char*>(&cnt), sizeof(cnt));
    tickets.clear();
    for (size_t i = 0; i < cnt; i++) {
        TicketType type;
        in.read(reinterpret_cast<char*>(&type), sizeof(type));

        std::unique_ptr<Ticket> t;
        switch (type) {
            case TicketType::Standard:
                t = std::make_unique<StandardTicket>();  break;
            case TicketType::LastMinute:
                t = std::make_unique<LastMinuteTicket>(); break;
            case TicketType::VIP:
                t = std::make_unique<VIPTicket>();        break;
            default:
                throw std::runtime_error("Flight::deserialize: unknown TicketType");
        }
        t->deserialize(in);
        tickets.push_back(std::move(t));
    }
}
