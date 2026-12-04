#include "presentation/FlightsAdminPanel.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/FlightDialog.h"
#include "presentation/UiHelpers.h"

FlightsAdminPanel::FlightsAdminPanel(QWidget *parent) : Panel(parent)
{
    table_ = Ui::createTable({"Flight", "Airline", "Route", "Departure", "Arrival", "Aircraft",
                              "Price", "Seats Left"}, this);

    QPushButton *addButton = new QPushButton("Add Flight");
    QPushButton *editButton = new QPushButton("Edit Flight");
    QPushButton *removeButton = new QPushButton("Remove Flight");
    QPushButton *refreshButton = new QPushButton("Refresh");
    QHBoxLayout *actions = new QHBoxLayout;
    actions->addWidget(refreshButton);
    actions->addStretch();
    actions->addWidget(addButton);
    actions->addWidget(editButton);
    actions->addWidget(removeButton);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(table_);
    layout->addLayout(actions);

    connect(addButton, &QPushButton::clicked, this, [this]() { onAdd(); });
    connect(editButton, &QPushButton::clicked, this, [this]() { onEdit(); });
    connect(removeButton, &QPushButton::clicked, this, [this]() { onRemove(); });
    connect(refreshButton, &QPushButton::clicked, this, [this]() { refresh(); });

    refresh();
}

void FlightsAdminPanel::refresh()
{
    flights_ = managementController_.allFlights();

    table_->setRowCount(static_cast<int>(flights_.size()));
    for (int row = 0; row < static_cast<int>(flights_.size()); row++) {
        const Flight &flight = flights_[row];
        Ui::setCell(table_, row, 0, flight.flightNumber(), flight.id());
        Ui::setCell(table_, row, 1, flight.airline());
        Ui::setCell(table_, row, 2, flight.route().label());
        Ui::setCell(table_, row, 3, Ui::dateTime(flight.departure()));
        Ui::setCell(table_, row, 4, Ui::dateTime(flight.arrival()));
        Ui::setCell(table_, row, 5, flight.aircraft().model());
        Ui::setCell(table_, row, 6, Ui::money(flight.price()));
        Ui::setCell(table_, row, 7, QString::number(flight.availableSeats()));
    }
}

void FlightsAdminPanel::onAdd()
{
    FlightDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted)
        refresh();
}

void FlightsAdminPanel::onEdit()
{
    int flightId = Ui::selectedId(table_);
    if (flightId == 0) {
        Ui::showError(this, "Please select a flight first.");
        return;
    }
    for (const Flight &flight : flights_) {
        if (flight.id() == flightId) {
            FlightDialog dialog(flight, this);
            if (dialog.exec() == QDialog::Accepted)
                refresh();
            return;
        }
    }
}

void FlightsAdminPanel::onRemove()
{
    int flightId = Ui::selectedId(table_);
    if (flightId == 0) {
        Ui::showError(this, "Please select a flight first.");
        return;
    }
    if (!Ui::confirm(this, "Remove the selected flight?"))
        return;

    QString error;
    if (!managementController_.removeFlight(flightId, error)) {
        Ui::showError(this, error);
        return;
    }
    refresh();
}
