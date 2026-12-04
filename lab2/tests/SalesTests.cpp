#include "Fixtures.h"
#include "TestSupport.h"
#include "exceptions/InsufficientFundsException.h"
#include "exceptions/InvalidAgeException.h"
#include "exceptions/InvalidDiscountException.h"
#include "exceptions/InvalidPerformanceStateException.h"
#include "exceptions/PerformanceCancelledException.h"
#include "exceptions/SeatNotAvailableException.h"
#include "exceptions/TicketNotFoundException.h"
#include "operations/AttendanceReport.h"
#include "sales/GroupBooking.h"
#include "sales/SalesReport.h"

namespace {
int addShowing(BoxOffice& office, int start = 1080) {
    return office.getSchedule().add(play(), mainHall(), TimeSlot(showDate, start, 80), Money(25, currencyCode));
}
}

void testDiscountAndGroup() {
    const Discount promotion("STAGE", 20, purchaseDate);
    CHECK(promotion.isValidOn(purchaseDate));
    CHECK(promotion.apply(Money(25, currencyCode), purchaseDate) == Money(20, currencyCode));
    const auto expired = THROWS(InvalidDiscountException, promotion.apply(Money(25, currencyCode), showDate));
    CHECK(expired.getPromoCode() == "STAGE");
    THROWS(InvalidDiscountException, Discount("BAD", 120, showDate));
    THROWS(TheaterException, Booking(0, 1, 1));
    THROWS(TheaterException, GroupBooking(1, 1));

    BoxOffice office("City");
    const int id = addShowing(office);
    const auto& show = office.getSchedule().find(id);
    const Booking first(id, 1, 1, promotion);
    const Booking second(id, 1, 2);
    CHECK(first.getPerformanceId() == id && first.getRow() == 1 && first.getSeatNumber() == 1);
    CHECK(first.duplicates(Booking(id, 1, 1)) && !first.duplicates(second));
    THROWS(TheaterException, Booking(42, 1, 1).priceFor(show, purchaseDate));
    GroupBooking group(id, 2);
    CHECK(!group.hasMinimumSize());
    group.add(first);
    THROWS(TheaterException, group.add(first));
    THROWS(TheaterException, group.add(Booking(42, 1, 1)));
    THROWS(TheaterException, group.quote(show, purchaseDate));
    group.add(second);
    CHECK(group.hasMinimumSize());
    CHECK(group.quote(show, purchaseDate) == Money(45, currencyCode));
}

void testTicketLifecycle() {
    BoxOffice office("City");
    Wallet wallet(visitorEmail, Money(100, currencyCode));
    const int firstId = addShowing(office);
    const int secondId = addShowing(office, 1200);
    auto& first = office.getSchedule().find(firstId);
    auto& second = office.getSchedule().find(secondId);
    SalesReport sales(first);
    AttendanceReport attendance(first);
    CHECK(sales.averagePrice() == Money(0, currencyCode));
    CHECK(wallet.getOwnerId() == visitorEmail);
    const int soldFirst = office.sell(Booking(firstId, 1, 1), visitor(), wallet, purchaseDate);
    const int soldSecond = office.sell(Booking(secondId, 1, 1), visitor(), wallet, purchaseDate);
    CHECK(wallet.getBalance() == Money(50, currencyCode) && wallet.netSpent() == Money(50, currencyCode));
    const auto& ticket = office.findTicket(soldFirst);
    CHECK(ticket.getId() == soldFirst && ticket.getPerformanceId() == firstId);
    CHECK(ticket.getRow() == 1 && ticket.getSeatNumber() == 1 && !ticket.isCheckedIn());
    CHECK(ticket.matchesSeat(first, *first.getHall().findSeat(1, 1)));
    CHECK(!ticket.matchesSeat(second, *second.getHall().findSeat(1, 1)));
    CHECK(!ticket.belongsTo("") && ticket.getPrice() == Money(25, currencyCode));
    THROWS(InvalidPerformanceStateException, office.admit(soldFirst));
    first.start();
    office.admit(soldFirst);
    CHECK(office.findTicket(soldFirst).isCheckedIn());
    const auto repeated = THROWS(InvalidPerformanceStateException, office.admit(soldFirst));
    CHECK(repeated.getOperation() == "check in ticket");
    THROWS(InvalidPerformanceStateException, office.refund(soldFirst, wallet));
    THROWS(InvalidPerformanceStateException, office.sell(Booking(firstId, 1, 2), visitor(), wallet, purchaseDate));
    first.finish();
    THROWS(InvalidPerformanceStateException, office.admit(soldFirst));
    office.refund(soldSecond, wallet);
    CHECK(wallet.getBalance() == Money(75, currencyCode) && wallet.netSpent() == Money(25, currencyCode));
    CHECK(second.getHall().availableSeatCount() == 3 && first.getHall().availableSeatCount() == 2);

    const int resale = office.sell(Booking(secondId, 1, 1), visitor(), wallet, purchaseDate);
    CHECK(resale > soldSecond);
    sales.refresh(office);
    attendance.refresh(office);
    CHECK(sales.getSoldTickets() == 1 && sales.getRevenue() == Money(25, currencyCode));
    CHECK(sales.averagePrice() == Money(25, currencyCode));
    CHECK(sales.marginAfter(Money(10, currencyCode)) == Money(15, currencyCode));
    THROWS(TheaterException, sales.marginAfter(Money(-10, currencyCode)));
    CHECK(attendance.getAdmissions() == 1 && attendance.emptySeats() == 2);
    NEAR(attendance.occupancyPercent(), 100.0 / 3);
}

void testPurchaseAndRefundErrors() {
    BoxOffice office("City");
    const int id = addShowing(office);
    const Booking booking(id, 1, 1);
    const auto& show = office.getSchedule().find(id);
    Wallet small(visitorEmail, Money(1, currencyCode));
    const auto funds = THROWS(InsufficientFundsException, office.sell(booking, visitor(), small, purchaseDate));
    CHECK(funds.getRequiredFunds() == 25 && funds.getAvailableFunds() == 1);
    CHECK(small.getBalance() == Money(1, currencyCode) && show.getHall().availableSeatCount() == 3);
    THROWS(TheaterException, Wallet("", Money(25, currencyCode)));
    THROWS(TheaterException, small.pay(Money(-1, currencyCode)));
    THROWS(TheaterException, small.credit(Money(-1, currencyCode)));
    THROWS(TheaterException, small.credit(Money(1, "RUB")));

    Wallet wallet(visitorEmail, Money(100, currencyCode));
    const auto age = THROWS(InvalidAgeException, office.sell(booking, visitor(Date(16, 4, 2010)), wallet, purchaseDate));
    CHECK(age.getActualAge() == 15);
    Wallet stranger("other@example.org", Money(100, currencyCode));
    THROWS(TheaterException, office.sell(booking, visitor(), stranger, purchaseDate));
    THROWS(TheaterException, office.sell(booking, visitor(), wallet, Date(16, 4, 2026)));
    const auto missingSeat = THROWS(SeatNotAvailableException, office.sell(Booking(id, 3, 1), visitor(), wallet, purchaseDate));
    CHECK(missingSeat.getSeatNumber() == 1 && missingSeat.getHallName() == "Main Hall");
    const Discount expired("EARLY", 20, Date(31, 3, 2026));
    THROWS(InvalidDiscountException, office.sell(Booking(id, 1, 1, expired), visitor(), wallet, purchaseDate));
    CHECK(office.getTickets().empty() && wallet.getBalance() == Money(100, currencyCode));

    const int ticket = office.sell(booking, visitor(), wallet, purchaseDate);
    CHECK(ticket == 1);
    THROWS(SeatNotAvailableException, office.sell(booking, visitor(), wallet, purchaseDate));
    THROWS(TheaterException, office.refund(ticket, stranger));
    CHECK(show.getHall().availableSeatCount() == 2);
    office.refund(ticket, wallet);
    CHECK(wallet.getBalance() == Money(100, currencyCode) && show.getHall().availableSeatCount() == 3);
    const auto missing = THROWS(TicketNotFoundException, office.refund(ticket, wallet));
    CHECK(missing.getTicketId() == ticket);
    THROWS(TicketNotFoundException, office.admit(ticket));
}

void testCancellation() {
    BoxOffice office("City");
    Wallet wallet(visitorEmail, Money(100, currencyCode));
    const int id = addShowing(office);
    const Booking booking(id, 2, 1);
    const Discount promo("STAGE", 20, purchaseDate);
    const int ticket = office.sell(Booking(id, 2, 1, promo), visitor(), wallet, purchaseDate);
    auto& show = office.getSchedule().find(id);
    show.cancel("Weather warning");
    THROWS(PerformanceCancelledException, office.sell(booking, visitor(), wallet, purchaseDate));
    THROWS(InvalidPerformanceStateException, show.cancel("Another reason"));
    THROWS(InvalidPerformanceStateException, office.admit(ticket));
    office.refund(ticket, wallet);
    CHECK(wallet.getBalance() == Money(100, currencyCode));
    CHECK(office.getTickets().empty() && show.getHall().availableSeatCount() == 3);
}
