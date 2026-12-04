#include "core/Employee.h"
#include "exceptions/TheaterException.h"

Employee::Employee(const Name& employeeName, const Date& birthday, const ContactInfo& contactDetails,
                   const Money& initialSalary, const Date& hiredOn, const std::string& jobTitle)
    : Person(employeeName, birthday, contactDetails), salary(initialSalary), hireDate(hiredOn), position(jobTitle) {}
const Money& Employee::getSalary() const { return salary; }
const Date& Employee::getHireDate() const { return hireDate; }
const std::string& Employee::getPosition() const { return position; }
void Employee::applyBonus(double percentage) {
    if (percentage < 0) throw TheaterException("Bonus cannot be negative.");
    constexpr double percentBase = 100.0;
    salary = salary + salary.scaled(percentage / percentBase);
}

Money Employee::earningsForMonths(int months) const {
    if (months < 0) throw TheaterException("Payroll period cannot be negative.");
    return salary.scaled(months);
}

int Employee::completedYearsOfService(const Date& onDate) const {
    return hireDate.yearsUntil(onDate);
}
