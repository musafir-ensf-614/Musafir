#include "presentation/RoutesAircraftPanel.h"

#include <QGroupBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>

#include "presentation/UiHelpers.h"

RoutesAircraftPanel::RoutesAircraftPanel(QWidget *parent) : Panel(parent)
{
    routeTable_ = Ui::createTable({"Origin", "Destination"}, this);
    originEdit_ = new QLineEdit;
    originEdit_->setPlaceholderText("Origin city");
    destinationEdit_ = new QLineEdit;
    destinationEdit_->setPlaceholderText("Destination city");
    QPushButton *addRouteButton = new QPushButton("Add Route");
    QPushButton *removeRouteButton = new QPushButton("Remove Selected Route");

    QHBoxLayout *routeInputs = new QHBoxLayout;
    routeInputs->addWidget(originEdit_);
    routeInputs->addWidget(destinationEdit_);
    routeInputs->addWidget(addRouteButton);

    QGroupBox *routeBox = new QGroupBox("Routes");
    QVBoxLayout *routeLayout = new QVBoxLayout(routeBox);
    routeLayout->addWidget(routeTable_);
    routeLayout->addLayout(routeInputs);
    routeLayout->addWidget(removeRouteButton);

    aircraftTable_ = Ui::createTable({"Model", "Total Seats"}, this);
    modelEdit_ = new QLineEdit;
    modelEdit_->setPlaceholderText("Aircraft model");
    seatsSpin_ = new QSpinBox;
    seatsSpin_->setRange(1, 900);
    seatsSpin_->setValue(150);
    seatsSpin_->setSuffix(" seats");
    QPushButton *addAircraftButton = new QPushButton("Add Aircraft");
    QPushButton *removeAircraftButton = new QPushButton("Remove Selected Aircraft");

    QHBoxLayout *aircraftInputs = new QHBoxLayout;
    aircraftInputs->addWidget(modelEdit_);
    aircraftInputs->addWidget(seatsSpin_);
    aircraftInputs->addWidget(addAircraftButton);

    QGroupBox *aircraftBox = new QGroupBox("Aircraft");
    QVBoxLayout *aircraftLayout = new QVBoxLayout(aircraftBox);
    aircraftLayout->addWidget(aircraftTable_);
    aircraftLayout->addLayout(aircraftInputs);
    aircraftLayout->addWidget(removeAircraftButton);

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(routeBox);
    layout->addWidget(aircraftBox);

    connect(addRouteButton, &QPushButton::clicked, this, [this]() { onAddRoute(); });
    connect(removeRouteButton, &QPushButton::clicked, this, [this]() { onRemoveRoute(); });
    connect(addAircraftButton, &QPushButton::clicked, this, [this]() { onAddAircraft(); });
    connect(removeAircraftButton, &QPushButton::clicked, this, [this]() { onRemoveAircraft(); });

    refresh();
}

void RoutesAircraftPanel::refresh()
{
    std::vector<Route> routes = managementController_.allRoutes();
    routeTable_->setRowCount(static_cast<int>(routes.size()));
    for (int row = 0; row < static_cast<int>(routes.size()); row++) {
        Ui::setCell(routeTable_, row, 0, routes[row].origin(), routes[row].id());
        Ui::setCell(routeTable_, row, 1, routes[row].destination());
    }

    std::vector<Aircraft> aircraft = managementController_.allAircraft();
    aircraftTable_->setRowCount(static_cast<int>(aircraft.size()));
    for (int row = 0; row < static_cast<int>(aircraft.size()); row++) {
        Ui::setCell(aircraftTable_, row, 0, aircraft[row].model(), aircraft[row].id());
        Ui::setCell(aircraftTable_, row, 1, QString::number(aircraft[row].totalSeats()));
    }
}

void RoutesAircraftPanel::onAddRoute()
{
    QString error;
    if (!managementController_.addRoute(originEdit_->text(), destinationEdit_->text(), error)) {
        Ui::showError(this, error);
        return;
    }
    originEdit_->clear();
    destinationEdit_->clear();
    refresh();
}

void RoutesAircraftPanel::onRemoveRoute()
{
    int routeId = Ui::selectedId(routeTable_);
    if (routeId == 0) {
        Ui::showError(this, "Please select a route first.");
        return;
    }
    if (!Ui::confirm(this, "Remove the selected route?"))
        return;

    QString error;
    if (!managementController_.removeRoute(routeId, error)) {
        Ui::showError(this, error);
        return;
    }
    refresh();
}

void RoutesAircraftPanel::onAddAircraft()
{
    QString error;
    if (!managementController_.addAircraft(modelEdit_->text(), seatsSpin_->value(), error)) {
        Ui::showError(this, error);
        return;
    }
    modelEdit_->clear();
    refresh();
}

void RoutesAircraftPanel::onRemoveAircraft()
{
    int aircraftId = Ui::selectedId(aircraftTable_);
    if (aircraftId == 0) {
        Ui::showError(this, "Please select an aircraft first.");
        return;
    }
    if (!Ui::confirm(this, "Remove the selected aircraft?"))
        return;

    QString error;
    if (!managementController_.removeAircraft(aircraftId, error)) {
        Ui::showError(this, error);
        return;
    }
    refresh();
}
