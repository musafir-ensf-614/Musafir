#include "control/CustomerController.h"
#include "control/SessionContext.h"

#include <QRegularExpression>

bool CustomerController::validateDetails(const QString &fullName, const QString &email,
                                         const QString &phone, QString &error)
{
    if (fullName.trimmed().isEmpty()) {
        error = "Please enter the full name.";
        return false;
    }
    static const QRegularExpression emailPattern(
        R"(\A[^\s@.]+(?:\.[^\s@.]+)*@[A-Za-z0-9]+(?:-[A-Za-z0-9]+)*(?:\.[A-Za-z0-9]+(?:-[A-Za-z0-9]+)*)+\z)");
    if (!emailPattern.match(email.trimmed()).hasMatch()) {
        error = "Please enter a valid email address.";
        return false;
    }
    if (phone.trimmed().isEmpty()) {
        error = "Please enter a phone number.";
        return false;
    }
    return true;
}

bool CustomerController::registerCustomer(const QString &username, const QString &password,
                                          const QString &fullName, const QString &email,
                                          const QString &phone, const QString &address,
                                          QString &error)
{
    if (!(SessionContext::isGuest() || SessionContext::isAgent())) { error = "You are not allowed to perform this operation."; return false; }
    QString cleanUsername = username.trimmed();
    if (cleanUsername.length() < 3) {
        error = "The username must have at least 3 characters.";
        return false;
    }
    if (password.length() < 6) {
        error = "The password must have at least 6 characters.";
        return false;
    }
    if (!validateDetails(fullName, email, phone, error))
        return false;
    if (userRepository_.usernameExists(cleanUsername)) {
        error = "This username is already taken.";
        return false;
    }

    Customer customer(0, cleanUsername, fullName.trimmed(), email.trimmed(), phone.trimmed(),
                      address.trimmed());
    if (userRepository_.insertCustomer(customer, User::hashPassword(password)) == 0) {
        error = "The customer could not be saved.";
        return false;
    }
    return true;
}

bool CustomerController::updateCustomer(const Customer &customer, QString &error)
{
    if (!(SessionContext::canManageCustomer(customer.id()))) { error = "You are not allowed to perform this operation."; return false; }
    if (!validateDetails(customer.fullName(), customer.email(), customer.phone(), error))
        return false;
    if (!userRepository_.updateCustomer(customer)) {
        error = "The customer could not be saved.";
        return false;
    }
    return true;
}

std::vector<Customer> CustomerController::findCustomers(const QString &text)
{
    if (!SessionContext::isAgent()) return {};
    return userRepository_.findCustomers(text);
}

Customer CustomerController::findCustomer(int id, bool &found)
{
    if (!SessionContext::canManageCustomer(id)) { found = false; return Customer(0, "", "", "", "", ""); }
    return userRepository_.findCustomerById(id, found);
}
