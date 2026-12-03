#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QString>

class Database {
public:
    static Database &instance();

    bool open(const QString &filePath);

    void close();

    QSqlDatabase connection() const;

    QString lastError() const { return lastError_; }

    Database(const Database &) = delete;
    Database &operator=(const Database &) = delete;

private:
    Database() = default;

    bool createTables();

    bool seedData();

    bool run(const QString &sql);

    QString lastError_;
};

#endif
