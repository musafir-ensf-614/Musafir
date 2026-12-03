#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "domain/User.h"

class Customer : public User {
public:
    Customer(int id, const QString &username, const QString &fullName,
             const QString &email, const QString &phone, const QString &address)
        : User(id, username, fullName, email, phone), address_(address) {}

    QString role() const override { return "Customer"; }

    QString address() const { return address_; }
    void setAddress(const QString &address) { address_ = address; }

private:
    QString address_;
};

#endif
