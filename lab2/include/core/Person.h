#pragma once

#include "core/Name.h"
#include "core/Date.h"
#include "core/ContactInfo.h"

/** @brief Person associated with the theater.
 * @ingroup core
 */
class Person {

protected:
    Name name;
    Date birthDate;
    ContactInfo contact;

public:
    Person(const Name& personName, const Date& birthday, const ContactInfo& contactDetails);
    virtual ~Person() = default;

    const Name& getName() const;
    const Date& getBirthDate() const;
    const ContactInfo& getContact() const;
    /** @brief Estimate age using the calendar year. Use ageOn for a particular date.
     */
    int getAge(int currentYear) const;

    int ageOn(const Date& date) const;
};
