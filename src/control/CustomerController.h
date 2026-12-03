#ifndef CUSTOMERCONTROLLER_H
#define CUSTOMERCONTROLLER_H

#include <vector>
#include <QString>

#include "data/UserRepository.h"
#include "domain/Customer.h"

class CustomerController {
public:
    bool registerCustomer(const QString &username, const QString &password,
                          const QString &fullName, const QString &email, const QString &phone,
                          const QString &address, QString &error);

    bool updateCustomer(const Customer &customer, QString &error);

    std::vector<Customer> findCustomers(const QString &text);

    Customer findCustomer(int id, bool &found);

private:
    bool validateDetails(const QString &fullName, const QString &email, const QString &phone,
                         QString &error);

    UserRepository userRepository_;
};

#endif
