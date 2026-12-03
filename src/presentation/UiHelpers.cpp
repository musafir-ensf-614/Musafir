#include "presentation/UiHelpers.h"

#include <QHeaderView>
#include <QMessageBox>

namespace Ui {

QString money(double amount)
{
    return "$" + QString::number(amount, 'f', 2);
}

QString dateTime(const QDateTime &value)
{
    return value.toString("dd MMM yyyy hh:mm");
}

QTableWidget *createTable(const QStringList &headers, QWidget *parent)
{
    QTableWidget *table = new QTableWidget(parent);
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    return table;
}

void setCell(QTableWidget *table, int row, int column, const QString &text, int id)
{
    QTableWidgetItem *item = new QTableWidgetItem(text);
    item->setData(Qt::UserRole, id);
    table->setItem(row, column, item);
}

int selectedId(QTableWidget *table)
{
    int row = table->currentRow();
    if (row < 0 || table->selectedItems().isEmpty())
        return 0;
    return table->item(row, 0)->data(Qt::UserRole).toInt();
}

void showError(QWidget *parent, const QString &message)
{
    QMessageBox::warning(parent, "Musafir", message);
}

void showInfo(QWidget *parent, const QString &message)
{
    QMessageBox::information(parent, "Musafir", message);
}

bool confirm(QWidget *parent, const QString &question)
{
    return QMessageBox::question(parent, "Musafir", question) == QMessageBox::Yes;
}

}
