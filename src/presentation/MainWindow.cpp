#include "presentation/MainWindow.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

#include "presentation/CustomersPanel.h"
#include "presentation/FlightSearchPanel.h"
#include "presentation/FlightsAdminPanel.h"
#include "presentation/Panel.h"
#include "presentation/PaymentsPanel.h"
#include "presentation/ProfilePanel.h"
#include "presentation/ReservationsPanel.h"
#include "presentation/RoutesAircraftPanel.h"

MainWindow::MainWindow(std::shared_ptr<User> user, QWidget *parent)
    : QMainWindow(parent), user_(user), tabs_(nullptr), userLabel_(nullptr), logoutRequested_(false)
{
    setWindowTitle("Musafir - Flight Reservation System");
    resize(1180, 680);

    QLabel *title = new QLabel("Musafir");
    title->setObjectName("appTitle");
    userLabel_ = new QLabel;
    updateUserLabel();
    QPushButton *logoutButton = new QPushButton("Log Out");

    QHBoxLayout *header = new QHBoxLayout;
    header->addWidget(title);
    header->addStretch();
    header->addWidget(userLabel_);
    header->addWidget(logoutButton);

    tabs_ = new QTabWidget;
    buildTabs();

    QWidget *central = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->addLayout(header);
    layout->addWidget(tabs_);
    setCentralWidget(central);

    connect(tabs_, &QTabWidget::currentChanged, this, [this](int index) { onTabChanged(index); });
    connect(logoutButton, &QPushButton::clicked, this, [this]() {
        logoutRequested_ = true;
        close();
    });

    // Show the promotion right after the window appears, and check across month boundaries.
    QTimer::singleShot(0, this, [this]() { showPromotion(); });
    if (user_->role() == "Customer") {
        QTimer *promoTimer = new QTimer(this);
        connect(promoTimer, &QTimer::timeout, this, [this]() { showPromotion(); });
        promoTimer->start(60000);
    }
}

void MainWindow::buildTabs()
{
    QString role = user_->role();

    if (role == "Customer") {
        tabs_->addTab(new FlightSearchPanel(user_->id()), "Search Flights");
        tabs_->addTab(new ReservationsPanel(user_->id()), "My Bookings");
        ProfilePanel *profilePanel = new ProfilePanel(user_->id());
        connect(profilePanel, &ProfilePanel::profileSaved, this, [this](const QString &fullName) {
            user_->setFullName(fullName);
            updateUserLabel();
        });
        tabs_->addTab(profilePanel, "My Profile");
    } else if (role == "Flight Agent") {
        tabs_->addTab(new FlightSearchPanel(0), "Flight Schedule");
        tabs_->addTab(new CustomersPanel, "Customers");
        tabs_->addTab(new ReservationsPanel(0), "Reservations");
        tabs_->addTab(new PaymentsPanel, "Payments");
    } else if (role == "Administrator") {
        tabs_->addTab(new FlightsAdminPanel, "Flights");
        tabs_->addTab(new RoutesAircraftPanel, "Routes and Aircraft");
    }
}

void MainWindow::updateUserLabel()
{
    userLabel_->setText(user_->fullName() + "  |  " + user_->role());
}

void MainWindow::onTabChanged(int index)
{
    Panel *panel = dynamic_cast<Panel *>(tabs_->widget(index));
    if (panel)
        panel->refresh();
}

void MainWindow::showPromotion()
{
    if (user_->role() != "Customer")
        return;

    Promotion promotion;
    if (!promotionController_.promotionForCustomer(user_->id(), QDate::currentDate(), promotion))
        return;

    QMessageBox::information(this, "Promotion of the Month",
                             promotion.title() + "\n\n" + promotion.description());
}
