#ifndef ROUTESAIRCRAFTPANEL_H
#define ROUTESAIRCRAFTPANEL_H

#include <QLineEdit>
#include <QSpinBox>
#include <QTableWidget>

#include "control/FlightManagementController.h"
#include "presentation/Panel.h"

class RoutesAircraftPanel : public Panel {
public:
    explicit RoutesAircraftPanel(QWidget *parent = nullptr);

    void refresh() override;

private:
    void onAddRoute();
    void onRemoveRoute();
    void onAddAircraft();
    void onRemoveAircraft();

    FlightManagementController managementController_;

    QTableWidget *routeTable_;
    QLineEdit *originEdit_;
    QLineEdit *destinationEdit_;

    QTableWidget *aircraftTable_;
    QLineEdit *modelEdit_;
    QSpinBox *seatsSpin_;
};

#endif
