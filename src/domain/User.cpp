#include "domain/User.h"

#include <QCryptographicHash>

User::User(int id, const QString &username, const QString &fullName,
           const QString &email, const QString &phone)
    : id_(id), username_(username), fullName_(fullName), email_(email), phone_(phone)
{
}

QString User::hashPassword(const QString &password)
{
    QByteArray hash = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256);
    return QString(hash.toHex());
}
