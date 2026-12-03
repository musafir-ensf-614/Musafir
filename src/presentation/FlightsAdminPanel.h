#ifndef FLIGHTSADMINPANEL_H
#define FLIGHTSADMINPANEL_H

#include <vector>
#include <QTableWidget>

#include "control/FlightManagementController.h"
#include "presentation/Panel.h"

class FlightsAdminPanel : public Panel {
public:
    explicit FlightsAdminPanel(QWidget *parent = nullptr);

    void refresh() override;

private:
    void onAdd();
    void onEdit();
    void onRemove();

    FlightManagementController managementController_;
    std::vector<Flight> flights_;
    QTableWidget *table_;
};

#endif
