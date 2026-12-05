#include "Fixtures.h"
#include "TestSupport.h"
#include "core/Address.h"
#include "exceptions/InvalidAgeException.h"
#include <limits>
#include <sstream>

void testDatesAndNames() {
    const Date leapDay(29, 2, 2000);
    CHECK(leapDay.getDay() == 29);
    CHECK(leapDay.getMonth() == 2);
    CHECK(leapDay.getYear() == 2000);
    CHECK(leapDay.isLeapYear());
    CHECK(leapDay.daysInMonth() == 29);
    CHECK(leapDay.toString() == "29.2.2000");
    CHECK(leapDay == Date(29, 2, 2000));
    CHECK(leapDay < Date(1, 3, 2000));
    CHECK(!Date(28, 2, 1900).isLeapYear());
    CHECK(Date(1, 1, 2004).isLeapYear());
    CHECK(leapDay.yearsUntil(Date(28, 2, 2001)) == 0);
    CHECK(leapDay.yearsUntil(Date(1, 3, 2001)) == 1);
    THROWS(TheaterException, leapDay.yearsUntil(Date(1, 1, 2000)));
    THROWS(TheaterException, Date(29, 2, 1900));
    THROWS(TheaterException, Date(31, 4, 2026));
    THROWS(TheaterException, Date(1, 13, 2026));
    THROWS(TheaterException, Date(0, 1, 2026));
    const Name full("Anna", "Day", "Rose");
    CHECK(full.getFirstName() == "Anna");
    CHECK(full.getLastName() == "Day");
    CHECK(full.getMiddleName() == "Rose");
    CHECK(full.getFullName() == "Day Anna Rose");
    CHECK(full.matchesFamilyName("Day"));
    CHECK(!full.matchesFamilyName(""));
    CHECK(Name("Anna", "Day").getFullName() == "Day Anna");
    const Address address("Minsk", "Stage Street", "2");
    CHECK(address.getCity() == "Minsk" && address.getStreet() == "Stage Street" && address.getBuilding() == "2");
    CHECK(address.getFullAddress().find("Stage Street") != std::string::npos);
    CHECK(address.isComplete() && address.isInCity("Minsk"));
    CHECK(!Address("Minsk", "", "2").isComplete());
}

void testContactsAndPeople() {
    const ContactInfo contact("+375 (29) 123-45-67", "cast@example.org");
    CHECK(contact.getPhone().front() == '+');
    CHECK(contact.getEmail() == "cast@example.org");
    CHECK(contact.hasValidEmail());
    CHECK(contact.hasValidPhone());
    CHECK(contact.canBeContacted());
    CHECK(!ContactInfo("123x", "x@@example.org").canBeContacted());
    CHECK(!ContactInfo("", "@example.org").hasValidEmail());
    CHECK(!ContactInfo("", "a@").hasValidEmail());
    CHECK(!ContactInfo("", "a@example.").hasValidEmail());
    CHECK(!ContactInfo("", "a@.org").hasValidEmail());
    CHECK(!ContactInfo("", "a b@example.org").hasValidEmail());
    CHECK(ContactInfo("1234567", "invalid").canBeContacted());
    const auto employee = staff();
    CHECK(employee.getBirthDate() == Date(14, 4, 1990));
    CHECK(employee.getName().matchesFamilyName("Brown"));
    CHECK(employee.getAge(2026) == 36);
    CHECK(employee.ageOn(Date(13, 4, 2026)) == 35);
    CHECK(employee.completedYearsOfService(showDate) == 6);
    CHECK(employee.getHireDate() < showDate);
    CHECK(employee.getPosition() == "Actor");
    CHECK(AgeRestriction(16, "Theme").getMinAge() == 16);
    CHECK(AgeRestriction(16).isAllowed(16));
    const auto ageError = THROWS(InvalidAgeException, AgeRestriction(16, "Theme").requireAge(15));
    CHECK(ageError.getContext() == "Theme");
    CHECK(ageError.getRequiredAge() == 16 && ageError.getActualAge() == 15);
    THROWS(TheaterException, AgeRestriction(-1));
}

void testMoneyAndLoyalty() {
    const Money cash(100, currencyCode);
    CHECK(cash.getCurrency() == currencyCode);
    CHECK(cash + cash == Money(200, currencyCode));
    CHECK(cash - cash == Money(0, currencyCode));
    CHECK(cash.covers(cash.scaled(0.5)));
    CHECK(!cash.covers(cash.scaled(2)));
    CHECK(!(cash == Money(100, "RUB")));
    CHECK(cash.getAmount() == 100);
    CHECK(Money(0.1, currencyCode) + Money(0.2, currencyCode) == Money(0.3, currencyCode));
    CHECK(Money(10.019, currencyCode) == Money(10.02, currencyCode));
    CHECK(Money(19.99, currencyCode).scaled(0.67) == Money(13.39, currencyCode));
    THROWS(TheaterException, Money(1, ""));
    std::ostringstream text;
    text << cash;
    CHECK(text.str() == "100 BYN");
    THROWS(TheaterException, cash + Money(1, "RUB"));
    THROWS(TheaterException, cash - Money(1, "RUB"));
    THROWS(TheaterException, cash.covers(Money(1, "RUB")));
    THROWS(TheaterException, Money(std::numeric_limits<double>::infinity(), currencyCode));
    auto employee = staff();
    employee.applyBonus(10);
    CHECK(employee.getSalary() == Money(1100, currencyCode));
    CHECK(employee.earningsForMonths(2) == Money(2200, currencyCode));
    THROWS(TheaterException, employee.applyBonus(-1));
    THROWS(TheaterException, employee.earningsForMonths(-1));

    auto guest = visitor();
    guest.addLoyaltyPoints(100);
    CHECK(!guest.getIsRegular());
    guest.addLoyaltyPoints(1);
    CHECK(guest.getIsRegular());
    guest.redeemLoyaltyPoints(2);
    CHECK(guest.getLoyaltyPoints() == 99 && !guest.getIsRegular());
    THROWS(TheaterException, guest.addLoyaltyPoints(-1));
    THROWS(TheaterException, guest.redeemLoyaltyPoints(100));
}
