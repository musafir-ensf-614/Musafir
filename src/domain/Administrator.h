#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H

#include "domain/User.h"

class Administrator : public User {
public:
    Administrator(int id, const QString &username, const QString &fullName,
                  const QString &email, const QString &phone)
        : User(id, username, fullName, email, phone) {}

    QString role() const override { return "Administrator"; }
};

#endif
