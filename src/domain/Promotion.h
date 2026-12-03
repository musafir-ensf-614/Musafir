#ifndef PROMOTION_H
#define PROMOTION_H

#include <QString>

class Promotion {
public:
    Promotion() : id_(0) {}
    Promotion(int id, const QString &title, const QString &description)
        : id_(id), title_(title), description_(description) {}

    int id() const { return id_; }
    QString title() const { return title_; }
    QString description() const { return description_; }

private:
    int id_;
    QString title_;
    QString description_;
};

#endif
