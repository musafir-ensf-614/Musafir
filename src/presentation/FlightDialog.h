#ifndef FLIGHTDIALOG_H
#define FLIGHTDIALOG_H

#include <vector>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QDialog>
#include <QDoubleSpinBox>
#include <QLineEdit>

#include "control/FlightManagementController.h"
#include "domain/Flight.h"

class FlightDialog : public QDialog {
public:
    explicit FlightDialog(QWidget *parent = nullptr);

    FlightDialog(const Flight &flight, QWidget *parent = nullptr);

private:
    void buildForm();

    void onSave();

    FlightManagementController managementController_;
    int flightId_; // 0 means a new flight
    std::vector<Route> routes_;
    std::vector<Aircraft> aircraft_;

    QLineEdit *numberEdit_;
    QLineEdit *airlineEdit_;
    QComboBox *routeCombo_;
    QComboBox *aircraftCombo_;
    QDateTimeEdit *departureEdit_;
    QDateTimeEdit *arrivalEdit_;
    QDoubleSpinBox *priceSpin_;
};

#endif
