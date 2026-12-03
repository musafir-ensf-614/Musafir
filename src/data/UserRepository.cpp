#include "data/UserRepository.h"

#include <QSqlQuery>
#include <QVariant>

#include "data/Database.h"
#include "domain/UserFactory.h"

std::shared_ptr<User> UserRepository::findByUsername(const QString &username, QString &passwordHash)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT id, username, password_hash, role, full_name, email, phone, address "
              "FROM users WHERE username = ?");
    q.addBindValue(username);
    if (!q.exec() || !q.next())
        return nullptr;

    passwordHash = q.value(2).toString();
    return UserFactory::create(q.value(3).toString(), q.value(0).toInt(), q.value(1).toString(),
                               q.value(4).toString(), q.value(5).toString(),
                               q.value(6).toString(), q.value(7).toString());
}

bool UserRepository::usernameExists(const QString &username)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT 1 FROM users WHERE username = ?");
    q.addBindValue(username);
    return q.exec() && q.next();
}

int UserRepository::insertCustomer(const Customer &customer, const QString &passwordHash)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO users (username, password_hash, role, full_name, email, phone, address) "
              "VALUES (?, ?, 'Customer', ?, ?, ?, ?)");
    q.addBindValue(customer.username());
    q.addBindValue(passwordHash);
    q.addBindValue(customer.fullName());
    q.addBindValue(customer.email());
    q.addBindValue(customer.phone());
    q.addBindValue(customer.address());
    if (!q.exec())
        return 0;
    return q.lastInsertId().toInt();
}

bool UserRepository::updateCustomer(const Customer &customer)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("UPDATE users SET full_name = ?, email = ?, phone = ?, address = ? "
              "WHERE id = ? AND role = 'Customer'");
    q.addBindValue(customer.fullName());
    q.addBindValue(customer.email());
    q.addBindValue(customer.phone());
    q.addBindValue(customer.address());
    q.addBindValue(customer.id());
    return q.exec();
}

std::vector<Customer> UserRepository::findCustomers(const QString &text)
{
    std::vector<Customer> customers;
    QString pattern = "%" + text.trimmed() + "%";

    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT id, username, full_name, email, phone, address FROM users "
              "WHERE role = 'Customer' AND (full_name LIKE ? OR username LIKE ? OR email LIKE ?) "
              "ORDER BY full_name");
    q.addBindValue(pattern);
    q.addBindValue(pattern);
    q.addBindValue(pattern);
    q.exec();
    while (q.next()) {
        customers.push_back(Customer(q.value(0).toInt(), q.value(1).toString(),
                                     q.value(2).toString(), q.value(3).toString(),
                                     q.value(4).toString(), q.value(5).toString()));
    }
    return customers;
}

Customer UserRepository::findCustomerById(int id, bool &found)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("SELECT id, username, full_name, email, phone, address FROM users "
              "WHERE id = ? AND role = 'Customer'");
    q.addBindValue(id);
    found = q.exec() && q.next();
    if (!found)
        return Customer(0, "", "", "", "", "");
    return Customer(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(),
                    q.value(3).toString(), q.value(4).toString(), q.value(5).toString());
}
