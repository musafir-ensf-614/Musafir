#include <QCoreApplication>
#include <QTemporaryDir>
#include <QDateTime>
#include <QDate>
#include <QSqlQuery>
#include <QUuid>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include "control/LoginController.h"
#include "control/SessionContext.h"
#include "control/CustomerController.h"
#include "control/FlightSearchController.h"
#include "control/FlightManagementController.h"
#include "control/BookingController.h"
#include "control/PaymentController.h"
#include "control/PromotionController.h"
#include "data/Database.h"
#include "data/PromotionRepository.h"
#include "data/PaymentRepository.h"

static void check(bool ok, const char* label) {
    if (!ok) throw std::runtime_error(label);
    std::cout << "PASS: " << label << '\n';
}
int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    QTemporaryDir temp;
    try {
        check(temp.isValid(), "Temporary database directory");
        QString file = temp.filePath("integration.sqlite");
        check(Database::instance().open(file), "Create SQLite database");
        LoginController login;
        CustomerController customers;
        BookingController bookings;
        FlightSearchController search;
        FlightManagementController admin;
        PaymentController payments;
        PromotionController promos;
        QString message;
        const QDate today = QDate::currentDate();
        const QDate month(today.year(), today.month(), 1);
        promos.selectMonthlyPromotion(month);
        check(!login.login("customer", "wrong", message), "Reject invalid login");
        for (const QString &invalidEmail : {QString("name@@example.com"),
                                            QString("first last@example.com"),
                                            QString("name@example."),
                                            QString("name@example..com")}) {
            check(!customers.registerCustomer("invalid614", "test614pass", "Invalid Email",
                                               invalidEmail, "4035551111", "Calgary", message),
                  "Reject malformed customer email");
        }
        check(customers.registerCustomer("test614", "test614pass", "Test Customer", "test614@example.com", "4035551111", "Calgary", message), "Guest registration");
        check(!customers.registerCustomer("test614", "test614pass", "Duplicate", "dup@example.com", "4035551111", "Calgary", message), "Reject duplicate username");
        auto user = login.login("customer", "customer123", message);
        check(bool(user), "Customer login");
        SessionContext::begin(user);
        bool found = false;
        Customer profile = customers.findCustomer(user->id(), found);
        check(found, "Read own profile");
        profile.setPhone("4035559999");
        check(customers.updateCustomer(profile, message), "Update own profile");
        check(customers.findCustomer(user->id(), found).phone() == "4035559999" && found, "Persist own profile");
        check(admin.allFlights().empty() && !admin.addRoute("Test", "Forbidden", message), "Customer denied admin access");
        check(payments.allPayments().empty() && bookings.allReservations().empty(), "Customer denied global records");
        auto flights = search.searchFlights("", "", QDate(), "");
        check(!flights.empty(), "List upcoming flights");
        const Flight flight = flights.front();
        auto filtered = search.searchFlights(flight.route().origin(), flight.route().destination(), flight.departure().date(), flight.airline());
        check(std::any_of(filtered.begin(),filtered.end(),[&](const Flight& f){return f.id()==flight.id();}), "Search by origin, destination, date and airline");
        check(search.searchFlights("No such city", "", QDate(), "").empty(), "Search with no matches");
        const int initial = flight.availableSeats();
        Reservation r;
        check(!bookings.createReservation(user->id(), flight.id(), initial+1, r, message), "Reject overbooking");
        check(bookings.createReservation(user->id(), flight.id(), 1, r, message), "Create pending booking");
        const int id = r.id();
        check(!bookings.confirmReservation(id, message), "Reject unpaid reservation confirmation");
        check(search.findFlight(flight.id(),found).availableSeats()==initial-1 && found, "Hold seats");
        DebitCardPayment bad("123", "1"), good("1234567812345678", "1234");
        check(!payments.processPayment(id,r.totalPrice(),bad,message), "Reject invalid payment");
        check(bookings.findReservation(id,found).isPending() && found, "Failed payment leaves booking pending");
        check(!payments.processPayment(id,r.totalPrice()+1,good,message), "Reject wrong payment amount");
        check(bookings.findReservation(id,found).isPending() && found, "Wrong amount rolls back");
        check(payments.processPayment(id,r.totalPrice(),good,message), "Approve simulated payment");
        r=bookings.findReservation(id,found);
        check(found && r.isConfirmed(), "Payment confirms booking");
        check(!bookings.modifySeats(id, 2, message), "Reject unpaid seat increase");
        check(bookings.buildConfirmation(r).contains(r.confirmationCode()), "Generate confirmation");
        double difference=0;
        check(bookings.checkSeatChange(id,2,difference,message) && difference>0, "Calculate additional seats");
        check(payments.processPayment(id,difference,good,message,2), "Pay for additional seats");
        check(bookings.findReservation(id,found).seats()==2 && found, "Modify reservation upward");
        check(bookings.modifySeats(id,1,message), "Reduce seats with refund");
        check(bookings.findReservation(id,found).seats()==1 && found, "Modify reservation downward");
        check(bookings.cancelReservation(id,message), "Cancel confirmed reservation");
        check(search.findFlight(flight.id(),found).availableSeats()==initial && found, "Restore seats after cancellation");
        check(!bookings.cancelReservation(id,message), "Reject duplicate cancellation");
        Reservation pending;
        check(bookings.createReservation(user->id(),flight.id(),1,pending,message) && bookings.cancelReservation(pending.id(),message), "Cancel unpaid reservation and release seats");
        check(search.findFlight(flight.id(),found).availableSeats()==initial && found, "Restore unpaid seat hold");
        {
            Reservation depRes;
            check(bookings.createReservation(user->id(), flight.id(), 1, depRes, message), "Create pending booking before departure");
            QSqlQuery q(Database::instance().connection());
            q.prepare("UPDATE flights SET departure = ? WHERE id = ?");
            q.addBindValue(QDateTime::currentDateTime().addDays(-1).toString(Qt::ISODate));
            q.addBindValue(flight.id());
            check(q.exec(), "Simulate flight departure");
            check(!payments.processPayment(depRes.id(), depRes.totalPrice(), good, message), "Reject payment after flight departure");
            check(bookings.findReservation(depRes.id(), found).isPending() && found, "Departed flight booking stays pending");
            q.prepare("UPDATE flights SET departure = ? WHERE id = ?");
            q.addBindValue(flight.departure().toString(Qt::ISODate));
            q.addBindValue(flight.id());
            check(q.exec() && bookings.cancelReservation(depRes.id(), message), "Restore flight and cancel test booking");
        }
        Promotion promo;
        check(!promos.promotionForCustomer(user->id(), QDate(), promo), "Ignore invalid promotion date");
        check(promos.promotionForCustomer(user->id(),month,promo), "Display monthly promotion once");
        const int promoId=promo.id();
        promos.selectMonthlyPromotion(month);
        PromotionRepository promotionRepo;
        check(promotionRepo.findForMonth(month.toString("yyyy-MM"),found).id()==promoId && found,"Keep monthly selection stable");
        check(!promos.promotionForCustomer(user->id(),month,promo), "Do not repeat monthly promotion");
        const QDate next=month.addMonths(1);
        check(promos.promotionForCustomer(user->id(),next,promo), "Allow next month promotion without restart");
        const QDate lateOpen = month.addMonths(2).addDays(14);
        promos.selectMonthlyPromotion(lateOpen);
        const QString lateMonth = lateOpen.toString("yyyy-MM");
        check(promotionRepo.findForMonth(lateMonth, found).id() > 0 && found,
              "Persist a random selection when first opening after day one");
        check(!promos.promotionForCustomer(user->id(), lateOpen, promo),
              "Do not display a promotion after day one");
        check(!promotionRepo.hasSeen(user->id(), lateMonth),
              "Do not record a view for an ineligible date");
        check(!promos.promotionForCustomer(user->id(), lateOpen.addDays(1), promo),
              "Keep promotion hidden on later openings in the same month");
        SessionContext::end();
        auto second=login.login("test614","test614pass",message);
        check(bool(second),"New customer login");
        SessionContext::begin(second);
        check(!promos.promotionForCustomer(user->id(), month, promo), "Deny another customer's promotion");
        check(promos.promotionForCustomer(second->id(), month, promo) && promo.id() == promoId,
              "Customers share the selection and each can see it once");
        bookings.findReservation(id,found);
        check(!found && !bookings.cancelReservation(id,message),"Deny access to another customer's reservation");
        check(!payments.processPayment(id,1,bad,message),"Deny another customer's payment");
        customers.findCustomer(user->id(),found);
        check(!found,"Deny access to another customer's profile");
        SessionContext::end();
        auto agent=login.login("agent","agent123",message);
        check(bool(agent),"Flight agent login");
        SessionContext::begin(agent);
        check(customers.registerCustomer("agentcust", "agentcust1", "Agent Created", "agentcust@example.com", "4035552222", "Calgary", message), "Agent can create customer profile");
        auto agentCusts = customers.findCustomers("agentcust");
        check(!agentCusts.empty(), "Agent can find created customer");
        Customer editedCust = agentCusts.front();
        editedCust.setPhone("4035553333");
        check(customers.updateCustomer(editedCust, message), "Agent can edit customer profile");
        check(customers.findCustomer(editedCust.id(), found).phone() == "4035553333" && found, "Agent customer edit persisted");
        check(!customers.findCustomers("test614").empty(),"Agent can find customer");
        check(!bookings.allReservations().empty(),"Agent can view booking history");
        // Agent modifies an existing confirmed reservation
        Reservation agentRes;
        SessionContext::begin(user);
        check(bookings.createReservation(user->id(), flight.id(), 2, agentRes, message), "Create customer booking for agent test");
        check(payments.processPayment(agentRes.id(), agentRes.totalPrice(), good, message), "Pay customer booking for agent test");
        SessionContext::begin(agent);
        check(bookings.modifySeats(agentRes.id(), 1, message), "Agent can modify existing reservation");
        check(bookings.findReservation(agentRes.id(), found).seats() == 1 && found, "Agent reservation modification persisted");
        check(bookings.cancelReservation(agentRes.id(), message), "Agent can cancel customer reservation");
        auto records=payments.allPayments();
        check(std::any_of(records.begin(),records.end(),[&](const Payment& p){return p.reservationId()==id && p.status()=="Failed";}),"Persist failed payment record");
        check(std::any_of(records.begin(),records.end(),[&](const Payment& p){return p.reservationId()==id && p.status()=="Refunded";}),"Persist refund record");
        check(!search.searchFlights("","",QDate(),"").empty(),"Agent can view schedules");
        check(!admin.addRoute("Forbidden","Test",message),"Agent denied admin operations");
        SessionContext::end();
        auto administrator=login.login("admin","admin123",message);
        check(bool(administrator),"Administrator login");
        SessionContext::begin(administrator);
        check(admin.addRoute("Test Origin","Test Destination",message),"Add route");
        check(admin.addAircraft("Test aircraft",20,message),"Add aircraft");
        auto routes=admin.allRoutes();auto aircraft=admin.allAircraft();
        auto route=std::find_if(routes.begin(),routes.end(),[](const Route& x){return x.origin()=="Test Origin";});
        auto plane=std::find_if(aircraft.begin(),aircraft.end(),[](const Aircraft& x){return x.model()=="Test aircraft";});
        check(route!=routes.end()&&plane!=aircraft.end(),"Read new route and aircraft");
        const auto departure=QDateTime::currentDateTime().addDays(10);
        const Aircraft stalePlane(plane->id(), plane->model(), 999);
        Flight created(0,"TEST614","Test Airline",*route,stalePlane,departure,departure.addSecs(3600),100,999);
        check(admin.addFlight(created,message),"Add flight");
        auto managed=admin.allFlights();auto it=std::find_if(managed.begin(),managed.end(),[](const Flight& f){return f.flightNumber()=="TEST614";});
        check(it!=managed.end(),"View new flight");
        check(it->availableSeats() == 20, "New flight uses stored aircraft capacity");
        Reservation inventoryHold;
        SessionContext::begin(user);
        check(bookings.createReservation(user->id(), it->id(), 2, inventoryHold, message),
              "Hold two seats before administrator update");
        SessionContext::begin(administrator);
        Flight changed(it->id(),it->flightNumber(),it->airline(),*route,stalePlane,departure,departure.addSecs(7200),120,999);
        check(admin.updateFlight(changed,message),"Update flight and schedule");
        FlightRepository inventory;
        check(inventory.findById(it->id(), found).availableSeats() == 18 && found,
              "Update uses stored capacity minus held seats");
        check(admin.addAircraft("One-seat test aircraft", 1, message), "Create undersized aircraft fixture");
        const auto fleet = admin.allAircraft();
        const auto small = std::find_if(fleet.begin(), fleet.end(), [](const Aircraft &a) {
            return a.model() == "One-seat test aircraft";
        });
        check(small != fleet.end(), "Load undersized aircraft fixture");
        const Aircraft staleSmall(small->id(), small->model(), 999);
        Flight undersized(it->id(),it->flightNumber(),it->airline(),*route,staleSmall,
                          departure,departure.addSecs(7200),120,999);
        check(!admin.updateFlight(undersized, message), "Reject stored capacity below held seats");
        check(inventory.findById(it->id(), found).availableSeats() == 18 && found,
              "Rejected aircraft change preserves inventory");
        check(admin.removeAircraft(small->id(), message), "Remove unused undersized aircraft");
        check(!admin.removeFlight(changed.id(), message), "Reject removal of flight with an active hold");
        SessionContext::begin(user);
        check(bookings.cancelReservation(inventoryHold.id(), message), "Release inventory hold");
        SessionContext::begin(administrator);
        // The edited flight has history and is archived. Use a separate flight to test physical deletion.
        check(admin.removeFlight(changed.id(), message), "Archive flight with cancelled booking");
        const auto unusedDeparture = departure.addDays(1);
        Flight spare(0,"TEST615","Test Airline",*route,*plane,unusedDeparture,
                     unusedDeparture.addSecs(3600),100,20);
        check(admin.addFlight(spare, message), "Create unused flight for removal");
        const auto withSpare = admin.allFlights();
        const auto spareFlight = std::find_if(withSpare.begin(), withSpare.end(), [](const Flight &f) {
            return f.flightNumber() == "TEST615";
        });
        check(spareFlight != withSpare.end() && admin.removeFlight(spareFlight->id(), message), "Remove flight");
        check(!admin.removeRoute(route->id(), message) && !admin.removeAircraft(plane->id(), message),
              "Preserve route and aircraft referenced by flight history");
        check(admin.addRoute("Unused Origin", "Unused Destination", message), "Create unused route fixture");
        const auto updatedRoutes = admin.allRoutes();
        const auto unused = std::find_if(updatedRoutes.begin(), updatedRoutes.end(), [](const Route &r) {
            return r.origin() == "Unused Origin";
        });
        check(unused != updatedRoutes.end() && admin.removeRoute(unused->id(), message), "Remove unused route");
        check(!admin.removeRoute(unused->id(), message) && !admin.removeAircraft(small->id(), message),
              "Reject repeated route and aircraft removal");
        FlightRepository flightRepo;
        check(flightRepo.deactivate(flight.id()), "Retain inactive flight for booking history");
        check(!admin.removeFlight(flight.id(), message), "Reject repeated flight removal");
        SessionContext::end();
        Database::instance().close();
        check(Database::instance().open(file),"Reopen database");
        user=login.login("customer","customer123",message);
        check(bool(user),"Login after restart");SessionContext::begin(user);
        check(bookings.findReservation(id,found).isCancelled()&&found,"Booking persisted after restart");
        check(search.findFlight(flight.id(), found).id() == flight.id() && found,
              "Historical flight details remain visible");
        Reservation inactiveBooking;
        check(!bookings.createReservation(user->id(), flight.id(), 1, inactiveBooking, message),
              "Reject booking an inactive flight");
        check(!promos.promotionForCustomer(user->id(),month,promo),"Promotion view persisted after restart");
        SessionContext::end();Database::instance().close();
        const QString faultyFile = temp.filePath("faulty.sqlite");
        const QString setupConnection = QUuid::createUuid().toString();
        {
            QSqlDatabase setup = QSqlDatabase::addDatabase("QSQLITE", setupConnection);
            setup.setDatabaseName(faultyFile);
            check(setup.open(), "Open database for seed failure test");
            QSqlQuery q(setup);
            check(q.exec("CREATE TABLE aircraft (id INTEGER PRIMARY KEY, model TEXT, total_seats INTEGER)")
                && q.exec("CREATE TRIGGER fail_seed BEFORE INSERT ON aircraft "
                          "BEGIN SELECT RAISE(ABORT, 'seed failure'); END"),
                  "Inject failure after user and route seeding");
        }
        QSqlDatabase::removeDatabase(setupConnection);
        check(!Database::instance().open(faultyFile) && Database::instance().lastError().contains("seed failure"),
              "Report database seed failure");
        {
            QSqlDatabase setup = QSqlDatabase::addDatabase("QSQLITE", setupConnection);
            setup.setDatabaseName(faultyFile);
            check(setup.open(), "Inspect database after failed seed");
            QSqlQuery q(setup);
            check(q.exec("SELECT (SELECT COUNT(*) FROM users) + (SELECT COUNT(*) FROM routes)")
                && q.next() && q.value(0).toInt() == 0, "Roll back partial seed data");
            check(q.exec("DROP TRIGGER fail_seed"), "Remove injected seed failure");
        }
        QSqlDatabase::removeDatabase(setupConnection);
        check(Database::instance().open(faultyFile) && bool(login.login("customer", "customer123", message)),
              "Retry database initialization successfully");
        Database::instance().close();
        std::cout << "All integration checks passed.\n";return 0;
    } catch(const std::exception& e) {
        std::cerr << "FAIL: " << e.what() << '\n';
        SessionContext::end();Database::instance().close();return 1;
    }
}
