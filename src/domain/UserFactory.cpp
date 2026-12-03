#include "domain/UserFactory.h"

#include "domain/Administrator.h"
#include "domain/Customer.h"
#include "domain/FlightAgent.h"

std::shared_ptr<User> UserFactory::create(const QString &role, int id, const QString &username,
                                          const QString &fullName, const QString &email,
                                          const QString &phone, const QString &address)
{
    if (role == "Customer")
        return std::make_shared<Customer>(id, username, fullName, email, phone, address);
    if (role == "Flight Agent")
        return std::make_shared<FlightAgent>(id, username, fullName, email, phone);
    if (role == "Administrator")
        return std::make_shared<Administrator>(id, username, fullName, email, phone);
    return nullptr;
}
