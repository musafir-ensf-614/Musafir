#ifndef UIHELPERS_H
#define UIHELPERS_H

#include <QDateTime>
#include <QString>
#include <QStringList>
#include <QTableWidget>

namespace Ui {

QString money(double amount);

QString dateTime(const QDateTime &value);

QTableWidget *createTable(const QStringList &headers, QWidget *parent);

void setCell(QTableWidget *table, int row, int column, const QString &text, int id = 0);

int selectedId(QTableWidget *table);

void showError(QWidget *parent, const QString &message);
void showInfo(QWidget *parent, const QString &message);

bool confirm(QWidget *parent, const QString &question);

}

#endif
