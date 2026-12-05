#include "core/Person.h"

Person::Person(const Name& personName, const Date& birthday, const ContactInfo& contactDetails)
    : name(personName), birthDate(birthday), contact(contactDetails) {}
const Name& Person::getName() const { return name; }
const Date& Person::getBirthDate() const { return birthDate; }
const ContactInfo& Person::getContact() const { return contact; }
int Person::getAge(int currentYear) const {
    return currentYear - birthDate.getYear();
}

int Person::ageOn(const Date& date) const {
    return birthDate.yearsUntil(date);
}
