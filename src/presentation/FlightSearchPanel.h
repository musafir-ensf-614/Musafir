#ifndef FLIGHTSEARCHPANEL_H
#define FLIGHTSEARCHPANEL_H

#include <vector>
#include <QCheckBox>
#include <QDateEdit>
#include <QLineEdit>
#include <QTableWidget>

#include "control/FlightSearchController.h"
#include "presentation/Panel.h"

class FlightSearchPanel : public Panel {
public:
    // customerId is the logged-in customer, or 0 when the user cannot book (agent).
    explicit FlightSearchPanel(int customerId, QWidget *parent = nullptr);

    void refresh() override;

private:
    void onClear();

    void onBook();

    FlightSearchController searchController_;
    int customerId_;
    std::vector<Flight> flights_;

    QLineEdit *originEdit_;
    QLineEdit *destinationEdit_;
    QLineEdit *airlineEdit_;
    QCheckBox *dateCheck_;
    QDateEdit *dateEdit_;
    QTableWidget *table_;
};

#endif
