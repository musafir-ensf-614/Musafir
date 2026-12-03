#include "data/Database.h"

#include <QDate>
#include <QDateTime>
#include <QList>
#include <QSqlError>
#include <QSqlQuery>
#include <QTime>
#include <QVariant>

#include "domain/User.h"

static const char *CONNECTION_NAME = "musafir";

Database &Database::instance()
{
    static Database database;
    return database;
}

bool Database::open(const QString &filePath)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", CONNECTION_NAME);
    db.setDatabaseName(filePath);
    if (!db.open()) {
        lastError_ = db.lastError().text();
    } else if (run("PRAGMA foreign_keys = ON") && createTables() && seedData()) {
        lastError_.clear();
        return true;
    }
    db = QSqlDatabase();
    close();
    return false;
}

void Database::close()
{
    {
        QSqlDatabase db = QSqlDatabase::database(CONNECTION_NAME, false);
        if (db.isValid())
            db.close();
    }
    QSqlDatabase::removeDatabase(CONNECTION_NAME);
}

QSqlDatabase Database::connection() const
{
    return QSqlDatabase::database(CONNECTION_NAME);
}

bool Database::run(const QString &sql)
{
    QSqlQuery query(connection());
    if (!query.exec(sql)) {
        lastError_ = query.lastError().text();
        return false;
    }
    return true;
}

bool Database::createTables()
{
    bool ok = true;

    ok = ok && run("CREATE TABLE IF NOT EXISTS users ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "username TEXT NOT NULL UNIQUE, "
                   "password_hash TEXT NOT NULL, "
                   "role TEXT NOT NULL, "
                   "full_name TEXT NOT NULL, "
                   "email TEXT, "
                   "phone TEXT, "
                   "address TEXT)");

    ok = ok && run("CREATE TABLE IF NOT EXISTS routes ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "origin TEXT NOT NULL, "
                   "destination TEXT NOT NULL)");

    ok = ok && run("CREATE TABLE IF NOT EXISTS aircraft ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "model TEXT NOT NULL, "
                   "total_seats INTEGER NOT NULL)");

    // active = 0 means the flight was removed but is kept for booking history.
    ok = ok && run("CREATE TABLE IF NOT EXISTS flights ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "flight_number TEXT NOT NULL, "
                   "airline TEXT NOT NULL, "
                   "route_id INTEGER NOT NULL REFERENCES routes(id), "
                   "aircraft_id INTEGER NOT NULL REFERENCES aircraft(id), "
                   "departure TEXT NOT NULL, "
                   "arrival TEXT NOT NULL, "
                   "price REAL NOT NULL, "
                   "available_seats INTEGER NOT NULL, "
                   "active INTEGER NOT NULL DEFAULT 1)");

    ok = ok && run("CREATE TABLE IF NOT EXISTS reservations ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "customer_id INTEGER NOT NULL REFERENCES users(id), "
                   "flight_id INTEGER NOT NULL REFERENCES flights(id), "
                   "seats INTEGER NOT NULL, "
                   "total_price REAL NOT NULL, "
                   "status TEXT NOT NULL, "
                   "booked_on TEXT NOT NULL)");

    ok = ok && run("CREATE TABLE IF NOT EXISTS payments ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "reservation_id INTEGER NOT NULL REFERENCES reservations(id), "
                   "amount REAL NOT NULL, "
                   "method TEXT NOT NULL, "
                   "account TEXT, "
                   "status TEXT NOT NULL, "
                   "paid_on TEXT NOT NULL)");

    ok = ok && run("CREATE TABLE IF NOT EXISTS promotions ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "title TEXT NOT NULL, "
                   "description TEXT NOT NULL)");

    ok = ok && run("CREATE TABLE IF NOT EXISTS monthly_promotion ("
                   "year_month TEXT PRIMARY KEY, "
                   "promotion_id INTEGER NOT NULL REFERENCES promotions(id))");

    ok = ok && run("CREATE TABLE IF NOT EXISTS promotion_views ("
                   "customer_id INTEGER NOT NULL REFERENCES users(id), "
                   "year_month TEXT NOT NULL, "
                   "PRIMARY KEY (customer_id, year_month))");

    return ok;
}

bool Database::seedData()
{
    QSqlDatabase db = connection();

    {
        QSqlQuery check(db);
        if (!check.exec("SELECT COUNT(*) FROM users") || !check.next()) {
            lastError_ = check.lastError().text();
            return false;
        }
        if (check.value(0).toInt() > 0)
            return true;
    }

    if (!db.transaction()) {
        lastError_ = db.lastError().text();
        return false;
    }
    auto executeInsert = [&](QSqlQuery &query) {
        if (query.exec())
            return true;
        lastError_ = query.lastError().text();
        db.rollback();
        return false;
    };

    struct SeedUser { const char *username; const char *password; const char *role;
                      const char *name; const char *email; const char *phone; const char *address; };
    const SeedUser users[] = {
        {"admin", "admin123", "Administrator", "Aarav Shah", "admin@musafir.ca", "403-555-0100", ""},
        {"agent", "agent123", "Flight Agent", "Meera Joshi", "agent@musafir.ca", "403-555-0101", ""},
        {"customer", "customer123", "Customer", "Riya Mehta", "riya@example.com", "403-555-0102",
         "12 Bow Trail SW, Calgary"},
    };
    for (const SeedUser &u : users) {
        QSqlQuery q(db);
        q.prepare("INSERT INTO users (username, password_hash, role, full_name, email, phone, address) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?)");
        q.addBindValue(u.username);
        q.addBindValue(User::hashPassword(u.password));
        q.addBindValue(u.role);
        q.addBindValue(u.name);
        q.addBindValue(u.email);
        q.addBindValue(u.phone);
        q.addBindValue(u.address);
        if (!executeInsert(q))
            return false;
    }

    // Retain the generated keys so initialization also works after a rolled back attempt.
    const char *routes[][2] = {
        {"Calgary", "Toronto"}, {"Toronto", "Calgary"}, {"Calgary", "Vancouver"},
        {"Vancouver", "Calgary"}, {"Calgary", "Montreal"}, {"Toronto", "Vancouver"},
        {"Calgary", "Delhi"}, {"Calgary", "London"},
    };
    QList<int> routeIds;
    for (const auto &r : routes) {
        QSqlQuery q(db);
        q.prepare("INSERT INTO routes (origin, destination) VALUES (?, ?)");
        q.addBindValue(r[0]);
        q.addBindValue(r[1]);
        if (!executeInsert(q))
            return false;
        routeIds.append(q.lastInsertId().toInt());
    }

    struct SeedAircraft { const char *model; int seats; };
    const SeedAircraft aircraft[] = {
        {"Boeing 737-800", 160}, {"Airbus A320", 150}, {"Boeing 787-9", 290}, {"De Havilland Q400", 78},
    };
    QList<int> aircraftIds;
    for (const SeedAircraft &a : aircraft) {
        QSqlQuery q(db);
        q.prepare("INSERT INTO aircraft (model, total_seats) VALUES (?, ?)");
        q.addBindValue(a.model);
        q.addBindValue(a.seats);
        if (!executeInsert(q))
            return false;
        aircraftIds.append(q.lastInsertId().toInt());
    }

    // Sample flights. Dates are set a few days after today so they are always upcoming.
    struct SeedFlight { const char *number; const char *airline; int routeId; int aircraftId;
                        int dayOffset; int hour; int minute; int durationMinutes; double price; };
    const SeedFlight flights[] = {
        {"AC101", "Air Canada", 1, 1, 2, 7, 30, 235, 329.00},
        {"WS210", "WestJet", 1, 2, 2, 13, 15, 240, 289.00},
        {"AC102", "Air Canada", 2, 1, 5, 9, 0, 255, 339.00},
        {"WS305", "WestJet", 3, 4, 1, 8, 45, 95, 149.00},
        {"AC215", "Air Canada", 3, 2, 3, 17, 20, 90, 169.00},
        {"WS306", "WestJet", 4, 4, 4, 11, 10, 85, 139.00},
        {"AC330", "Air Canada", 5, 2, 6, 6, 50, 260, 359.00},
        {"PD440", "Porter Airlines", 6, 2, 7, 10, 30, 300, 399.00},
        {"AI188", "Air India", 7, 3, 9, 21, 45, 840, 1249.00},
        {"AC850", "Air Canada", 8, 3, 10, 18, 5, 530, 899.00},
        {"WS001", "WestJet", 8, 3, 14, 19, 30, 525, 849.00},
        {"F8710", "Flair Airlines", 1, 1, 12, 15, 40, 240, 199.00},
        {"F8520", "Flair Airlines", 3, 1, 15, 12, 0, 92, 99.00},
        {"AI189", "Air India", 7, 3, 20, 22, 15, 845, 1199.00},
        {"PD441", "Porter Airlines", 6, 2, 21, 14, 0, 305, 379.00},
        {"WS212", "WestJet", 2, 2, 25, 16, 30, 250, 309.00},
    };
    QDate today = QDate::currentDate();
    for (const SeedFlight &f : flights) {
        QDateTime departure(today.addDays(f.dayOffset), QTime(f.hour, f.minute));
        QDateTime arrival = departure.addSecs(f.durationMinutes * 60);
        int seats = aircraft[f.aircraftId - 1].seats;

        QSqlQuery q(db);
        q.prepare("INSERT INTO flights (flight_number, airline, route_id, aircraft_id, departure, "
                  "arrival, price, available_seats, active) VALUES (?, ?, ?, ?, ?, ?, ?, ?, 1)");
        q.addBindValue(f.number);
        q.addBindValue(f.airline);
        q.addBindValue(routeIds.at(f.routeId - 1));
        q.addBindValue(aircraftIds.at(f.aircraftId - 1));
        q.addBindValue(departure.toString(Qt::ISODate));
        q.addBindValue(arrival.toString(Qt::ISODate));
        q.addBindValue(f.price);
        q.addBindValue(seats);
        if (!executeInsert(q))
            return false;
    }

    const char *promotions[][2] = {
        {"Mountain Getaway Sale", "Save 15% on flights between Calgary and Vancouver this month."},
        {"Family Travel Offer", "Book 4 or more seats on one flight and get free seat selection."},
        {"Early Bird Deal", "Book 30 days ahead and enjoy lower fares on all Canadian routes."},
        {"Student Saver", "Students get one extra checked bag for free on every flight this month."},
        {"Long Haul Special", "Fly to Delhi or London this month and get a free meal upgrade."},
        {"Weekend Escape", "Special weekend fares from Calgary to Toronto and Montreal."},
    };
    for (const auto &p : promotions) {
        QSqlQuery q(db);
        q.prepare("INSERT INTO promotions (title, description) VALUES (?, ?)");
        q.addBindValue(p[0]);
        q.addBindValue(p[1]);
        if (!executeInsert(q))
            return false;
    }

    if (db.commit())
        return true;
    lastError_ = db.lastError().text();
    db.rollback();
    return false;
}
