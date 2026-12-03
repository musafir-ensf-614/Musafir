#include "control/LoginController.h"

std::shared_ptr<User> LoginController::login(const QString &username, const QString &password,
                                             QString &error)
{
    if (username.trimmed().isEmpty() || password.isEmpty()) {
        error = "Please enter your username and password.";
        return nullptr;
    }

    QString savedHash;
    std::shared_ptr<User> user = userRepository_.findByUsername(username.trimmed(), savedHash);

    // The same message is used for a wrong username and a wrong password.
    if (!user || savedHash != User::hashPassword(password)) {
        error = "Wrong username or password.";
        return nullptr;
    }
    return user;
}
