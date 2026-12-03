#ifndef BOOKINGSAVEPOINT_H
#define BOOKINGSAVEPOINT_H
#include "data/Database.h"
#include <QSqlQuery>
// SQLite savepoints also work inside a larger payment transaction.
class BookingSavepoint {
    QSqlDatabase db = Database::instance().connection();
    bool active = false;
public:
    BookingSavepoint(const BookingSavepoint&) = delete;
    BookingSavepoint& operator=(const BookingSavepoint&) = delete;
    BookingSavepoint() { QSqlQuery q(db); active = q.exec("SAVEPOINT booking_change"); }
    bool ready() const { return active; }
    bool commit() { QSqlQuery q(db); if (!q.exec("RELEASE SAVEPOINT booking_change")) return false; active = false; return true; }
    ~BookingSavepoint() { if (active) { QSqlQuery q(db); q.exec("ROLLBACK TO SAVEPOINT booking_change"); q.exec("RELEASE SAVEPOINT booking_change"); } }
};
#endif
