#pragma once

#include "core/Genre.h"
#include "production/Cast.h"
#include "production/Rehearsal.h"

/** @brief Director supervising casting and finished rehearsals.
 * @ingroup production
 */
class Director {
private:
    Employee employee;
    Genre specialty;
    int accreditedRehearsals;

public:
    Director(const Employee& staffMember, const Genre& mainGenre);
    bool isQualifiedFor(const Genre& genre, const Date& date) const;
    void assignActor(Cast& cast, const Role& role, const Actor& actor, const Date& date) const;
    /** @brief Complete a rehearsal and update the director’s accreditation count.
     */
    void review(Rehearsal& rehearsal);
    int getAccreditedRehearsals() const;
};
