#include "data/PaymentRepository.h"

#include <QSqlQuery>
#include <QVariant>

#include "data/Database.h"

static const char *PAYMENT_SELECT =
    "SELECT id, reservation_id, amount, method, account, status, paid_on FROM payments ";

Payment PaymentRepository::readPayment(const QSqlQuery &q)
{
    return Payment(q.value(0).toInt(), q.value(1).toInt(), q.value(2).toDouble(),
                   q.value(3).toString(), q.value(4).toString(), q.value(5).toString(),
                   QDateTime::fromString(q.value(6).toString(), Qt::ISODate));
}

int PaymentRepository::insert(const Payment &payment)
{
    QSqlQuery q(Database::instance().connection());
    q.prepare("INSERT INTO payments (reservation_id, amount, method, account, status, paid_on) "
              "VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(payment.reservationId());
    q.addBindValue(payment.amount());
    q.addBindValue(payment.method());
    q.addBindValue(payment.account());
    q.addBindValue(payment.status());
    q.addBindValue(payment.paidOn().toString(Qt::ISODate));
    if (!q.exec())
        return 0;
    return q.lastInsertId().toInt();
}

std::vector<Payment> PaymentRepository::findAll()
{
    std::vector<Payment> list;
    QSqlQuery q(Database::instance().connection());
    q.exec(QString(PAYMENT_SELECT) + "ORDER BY id DESC");
    while (q.next())
        list.push_back(readPayment(q));
    return list;
}

std::vector<Payment> PaymentRepository::findByReservation(int reservationId)
{
    std::vector<Payment> list;
    QSqlQuery q(Database::instance().connection());
    q.prepare(QString(PAYMENT_SELECT) + "WHERE reservation_id = ? ORDER BY id");
    q.addBindValue(reservationId);
    q.exec();
    while (q.next())
        list.push_back(readPayment(q));
    return list;
}
