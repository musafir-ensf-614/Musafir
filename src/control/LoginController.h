#ifndef LOGINCONTROLLER_H
#define LOGINCONTROLLER_H

#include <memory>
#include <QString>

#include "data/UserRepository.h"
#include "domain/User.h"

class LoginController {
public:
    std::shared_ptr<User> login(const QString &username, const QString &password, QString &error);

private:
    UserRepository userRepository_;
};

#endif
