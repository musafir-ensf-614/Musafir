#ifndef RESERVATIONSPANEL_H
#define RESERVATIONSPANEL_H

#include <QTableWidget>

#include "control/BookingController.h"
#include "control/CustomerController.h"
#include "control/FlightSearchController.h"
#include "presentation/Panel.h"

class ReservationsPanel : public Panel {
public:
    // customerId is the logged-in customer, or 0 to show all reservations (agent).
    explicit ReservationsPanel(int customerId, QWidget *parent = nullptr);

    void refresh() override;

private:
    bool selectedReservation(Reservation &reservation);

    void onViewConfirmation();
    void onModifySeats();
    void onCancel();

    BookingController bookingController_;
    FlightSearchController searchController_;
    CustomerController customerController_;
    int customerId_;
    QTableWidget *table_;
};

#endif
