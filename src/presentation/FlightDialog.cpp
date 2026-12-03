#include "presentation/FlightDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QVBoxLayout>

#include "presentation/UiHelpers.h"

FlightDialog::FlightDialog(QWidget *parent) : QDialog(parent), flightId_(0)
{
    setWindowTitle("Add Flight");
    buildForm();

    QDateTime departure(QDate::currentDate().addDays(1), QTime(9, 0));
    departureEdit_->setDateTime(departure);
    arrivalEdit_->setDateTime(departure.addSecs(2 * 60 * 60));
}

FlightDialog::FlightDialog(const Flight &flight, QWidget *parent)
    : QDialog(parent), flightId_(flight.id())
{
    setWindowTitle("Edit Flight");
    buildForm();

    numberEdit_->setText(flight.flightNumber());
    airlineEdit_->setText(flight.airline());
    departureEdit_->setDateTime(flight.departure());
    arrivalEdit_->setDateTime(flight.arrival());
    priceSpin_->setValue(flight.price());

    for (int i = 0; i < static_cast<int>(routes_.size()); i++) {
        if (routes_[i].id() == flight.route().id())
            routeCombo_->setCurrentIndex(i);
    }
    for (int i = 0; i < static_cast<int>(aircraft_.size()); i++) {
        if (aircraft_[i].id() == flight.aircraft().id())
            aircraftCombo_->setCurrentIndex(i);
    }
}

void FlightDialog::buildForm()
{
    setMinimumWidth(440);

    numberEdit_ = new QLineEdit;
    airlineEdit_ = new QLineEdit;

    routes_ = managementController_.allRoutes();
    routeCombo_ = new QComboBox;
    for (const Route &route : routes_)
        routeCombo_->addItem(route.label());

    aircraft_ = managementController_.allAircraft();
    aircraftCombo_ = new QComboBox;
    for (const Aircraft &plane : aircraft_)
        aircraftCombo_->addItem(plane.label());

    departureEdit_ = new QDateTimeEdit;
    departureEdit_->setDisplayFormat("dd MMM yyyy hh:mm");
    departureEdit_->setCalendarPopup(true);
    arrivalEdit_ = new QDateTimeEdit;
    arrivalEdit_->setDisplayFormat("dd MMM yyyy hh:mm");
    arrivalEdit_->setCalendarPopup(true);

    priceSpin_ = new QDoubleSpinBox;
    priceSpin_->setRange(0.0, 100000.0);
    priceSpin_->setDecimals(2);
    priceSpin_->setPrefix("$ ");
    priceSpin_->setValue(199.0);

    QFormLayout *form = new QFormLayout;
    form->addRow("Flight number", numberEdit_);
    form->addRow("Airline", airlineEdit_);
    form->addRow("Route", routeCombo_);
    form->addRow("Aircraft", aircraftCombo_);
    form->addRow("Departure", departureEdit_);
    form->addRow("Arrival", arrivalEdit_);
    form->addRow("Price per seat", priceSpin_);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    connect(buttons, &QDialogButtonBox::accepted, this, [this]() { onSave(); });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void FlightDialog::onSave()
{
    Route route;
    if (routeCombo_->currentIndex() >= 0)
        route = routes_[routeCombo_->currentIndex()];
    Aircraft plane;
    if (aircraftCombo_->currentIndex() >= 0)
        plane = aircraft_[aircraftCombo_->currentIndex()];

    Flight flight(flightId_, numberEdit_->text().trimmed().toUpper(), airlineEdit_->text().trimmed(),
                  route, plane, departureEdit_->dateTime(), arrivalEdit_->dateTime(),
                  priceSpin_->value(), 0);

    QString error;
    bool ok = (flightId_ == 0) ? managementController_.addFlight(flight, error)
                               : managementController_.updateFlight(flight, error);
    if (!ok) {
        Ui::showError(this, error);
        return;
    }
    accept();
}
