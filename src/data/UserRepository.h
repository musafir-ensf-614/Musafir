#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include <memory>
#include <vector>
#include <QString>

#include "domain/Customer.h"
#include "domain/User.h"

class UserRepository {
public:
    std::shared_ptr<User> findByUsername(const QString &username, QString &passwordHash);

    bool usernameExists(const QString &username);

    int insertCustomer(const Customer &customer, const QString &passwordHash);

    bool updateCustomer(const Customer &customer);

    std::vector<Customer> findCustomers(const QString &text);

    Customer findCustomerById(int id, bool &found);
};

#endif
