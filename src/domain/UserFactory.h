#ifndef USERFACTORY_H
#define USERFACTORY_H

#include <memory>
#include <QString>

#include "domain/User.h"

class UserFactory {
public:
    static std::shared_ptr<User> create(const QString &role, int id, const QString &username,
                                        const QString &fullName, const QString &email,
                                        const QString &phone, const QString &address);
};

#endif
