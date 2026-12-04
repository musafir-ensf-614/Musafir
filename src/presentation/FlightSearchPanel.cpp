#include "presentation/FlightSearchPanel.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/BookingDialog.h"
#include "presentation/UiHelpers.h"

FlightSearchPanel::FlightSearchPanel(int customerId, QWidget *parent)
    : Panel(parent), customerId_(customerId)
{
    originEdit_ = new QLineEdit;
    originEdit_->setPlaceholderText("Any origin");
    destinationEdit_ = new QLineEdit;
    destinationEdit_->setPlaceholderText("Any destination");
    airlineEdit_ = new QLineEdit;
    airlineEdit_->setPlaceholderText("Any airline");

    dateCheck_ = new QCheckBox("On date");
    dateEdit_ = new QDateEdit(QDate::currentDate());
    dateEdit_->setCalendarPopup(true);
    dateEdit_->setDisplayFormat("dd MMM yyyy");
    dateEdit_->setEnabled(false);

    QPushButton *searchButton = new QPushButton("Search");
    QPushButton *clearButton = new QPushButton("Clear");

    QHBoxLayout *filters = new QHBoxLayout;
    filters->addWidget(new QLabel("From"));
    filters->addWidget(originEdit_);
    filters->addWidget(new QLabel("To"));
    filters->addWidget(destinationEdit_);
    filters->addWidget(new QLabel("Airline"));
    filters->addWidget(airlineEdit_);
    filters->addWidget(dateCheck_);
    filters->addWidget(dateEdit_);
    filters->addWidget(searchButton);
    filters->addWidget(clearButton);

    table_ = Ui::createTable({"Flight", "Airline", "From", "To", "Departure", "Arrival",
                              "Duration", "Price", "Seats Left"}, this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(filters);
    layout->addWidget(table_);

    // Refresh reruns the current search, so departed flights drop off the list.
    QPushButton *refreshButton = new QPushButton("Refresh");
    QHBoxLayout *actions = new QHBoxLayout;
    actions->addWidget(refreshButton);
    actions->addStretch();
    if (customerId_ != 0) {
        QPushButton *bookButton = new QPushButton("Book Selected Flight");
        actions->addWidget(bookButton);
        connect(bookButton, &QPushButton::clicked, this, [this]() { onBook(); });
    }
    layout->addLayout(actions);
    connect(refreshButton, &QPushButton::clicked, this, [this]() { refresh(); });

    connect(dateCheck_, &QCheckBox::toggled, dateEdit_, &QDateEdit::setEnabled);
    connect(searchButton, &QPushButton::clicked, this, [this]() { refresh(); });
    connect(clearButton, &QPushButton::clicked, this, [this]() { onClear(); });
    connect(originEdit_, &QLineEdit::returnPressed, this, [this]() { refresh(); });
    connect(destinationEdit_, &QLineEdit::returnPressed, this, [this]() { refresh(); });
    connect(airlineEdit_, &QLineEdit::returnPressed, this, [this]() { refresh(); });

    refresh();
}

void FlightSearchPanel::refresh()
{
    QDate date = dateCheck_->isChecked() ? dateEdit_->date() : QDate();
    flights_ = searchController_.searchFlights(originEdit_->text(), destinationEdit_->text(), date,
                                               airlineEdit_->text());

    table_->setRowCount(static_cast<int>(flights_.size()));
    for (int row = 0; row < static_cast<int>(flights_.size()); row++) {
        const Flight &flight = flights_[row];
        Ui::setCell(table_, row, 0, flight.flightNumber(), flight.id());
        Ui::setCell(table_, row, 1, flight.airline());
        Ui::setCell(table_, row, 2, flight.route().origin());
        Ui::setCell(table_, row, 3, flight.route().destination());
        Ui::setCell(table_, row, 4, Ui::dateTime(flight.departure()));
        Ui::setCell(table_, row, 5, Ui::dateTime(flight.arrival()));
        Ui::setCell(table_, row, 6, flight.durationText());
        Ui::setCell(table_, row, 7, Ui::money(flight.price()));
        Ui::setCell(table_, row, 8, QString::number(flight.availableSeats()));
    }
}

void FlightSearchPanel::onClear()
{
    originEdit_->clear();
    destinationEdit_->clear();
    airlineEdit_->clear();
    dateCheck_->setChecked(false);
    refresh();
}

void FlightSearchPanel::onBook()
{
    int flightId = Ui::selectedId(table_);
    if (flightId == 0) {
        Ui::showError(this, "Please select a flight first.");
        return;
    }

    // Read the flight again so the seat count is up to date.
    bool found = false;
    Flight flight = searchController_.findFlight(flightId, found);
    if (!found || flight.hasDeparted() || flight.availableSeats() <= 0) {
        Ui::showError(this, "This flight is no longer available for booking.");
        refresh();
        return;
    }

    BookingDialog dialog(flight, customerId_, this);
    dialog.exec();
    refresh();
}
