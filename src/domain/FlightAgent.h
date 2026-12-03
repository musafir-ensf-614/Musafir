#ifndef FLIGHTAGENT_H
#define FLIGHTAGENT_H

#include "domain/User.h"

class FlightAgent : public User {
public:
    FlightAgent(int id, const QString &username, const QString &fullName,
                const QString &email, const QString &phone)
        : User(id, username, fullName, email, phone) {}

    QString role() const override { return "Flight Agent"; }
};

#endif
