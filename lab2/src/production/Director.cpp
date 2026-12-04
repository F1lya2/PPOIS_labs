#include "production/Director.h"
#include "exceptions/TheaterException.h"

Director::Director(const Employee& staffMember, const Genre& mainGenre)
    : employee(staffMember), specialty(mainGenre), accreditedRehearsals(0) {}

bool Director::isQualifiedFor(const Genre& genre, const Date& date) const {
    return specialty.getTitle() == genre.getTitle() && !(date < employee.getHireDate());
}

void Director::assignActor(Cast& cast, const Role& role, const Actor& actor, const Date& date) const {
    if (date < employee.getHireDate()) throw TheaterException("Director has not been hired on this date.");
    cast.assign(role, actor);
}

void Director::review(Rehearsal& rehearsal) {
    if (rehearsal.getSlot().getDate() < employee.getHireDate()) throw TheaterException("Director cannot review this rehearsal.");
    rehearsal.finish();
    ++accreditedRehearsals;
}

int Director::getAccreditedRehearsals() const { return accreditedRehearsals; }
