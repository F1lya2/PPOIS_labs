#pragma once

#include "core/Person.h"
#include "core/Money.h"

/** @brief Theater employee.
 * @ingroup core
 */
class Employee : public Person {

protected:
    Money salary;
    Date hireDate;
    std::string position;

public:
    Employee(const Name& employeeName, const Date& birthday, const ContactInfo& contactDetails,
             const Money& initialSalary, const Date& hiredOn, const std::string& jobTitle);
    const Money& getSalary() const;
    const Date& getHireDate() const;
    const std::string& getPosition() const;
    /** @brief Add a bonus percentage to the current salary in its own currency.
     */
    void applyBonus(double percentage);

    Money earningsForMonths(int months) const;
    int completedYearsOfService(const Date& onDate) const;
};
