#ifndef USER_H
#define USER_H

#include <QString>

class User {
public:
    User(int id, const QString &username, const QString &fullName,
         const QString &email, const QString &phone);
    virtual ~User() = default;

    virtual QString role() const = 0;

    int id() const { return id_; }
    QString username() const { return username_; }
    QString fullName() const { return fullName_; }
    QString email() const { return email_; }
    QString phone() const { return phone_; }

    void setId(int id) { id_ = id; }
    void setFullName(const QString &fullName) { fullName_ = fullName; }
    void setEmail(const QString &email) { email_ = email; }
    void setPhone(const QString &phone) { phone_ = phone; }

    static QString hashPassword(const QString &password);

private:
    int id_;
    QString username_;
    QString fullName_;
    QString email_;
    QString phone_;
};

#endif
