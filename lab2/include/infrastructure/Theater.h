#pragma once

#include <string>
#include <vector>
#include "infrastructure/Hall.h"
#include "infrastructure/Stage.h"
#include "infrastructure/LightningSystem.h"
#include "infrastructure/SoundSystem.h"
#include "core/Address.h"
#include "core/Employee.h"

/** @brief Theater venue, employees and equipment.
 * @ingroup infrastructure
 */
class Theater {
private:
    std::string name;
    Address address;
    std::vector<Hall> halls;
    std::vector<Employee> staff;
    Stage stage;
    LightningSystem lighting;
    SoundSystem sound;
    double dailyExpenses;
    bool evacuating;

public:
    Theater(const std::string& theaterName, const Address& venueAddress, const Stage& mainStage);
    /** @brief Register an auditorium at the venue.
     */
    void addHall(const Hall& hall);
    /** @brief Hire a staff member with valid contact details.
     */
    void hireEmployee(const Employee& emp);
    /** @brief Remove all staff members in the given position.
     */
    void fireEmployeesByPosition(const std::string& position);
    /** @brief Start the stage equipment and open the curtain.
     */
    void prepareForShow();
    /** @brief Close the curtain and turn off the stage equipment.
     */
    void shutdownAfterShow();
    /** @brief Check whether any hall has enough available seats.
     */
    bool hasHallWithCapacity(int requiredCapacity) const;
    /** @brief Sum the rated capacities of all halls.
     */
    int getTotalCapacity() const;
    /** @brief Record an operating expense for the day.
     */
    void addExpense(double amount);
    /** @brief Read the recorded operating expenses.
     */
    double getDailyExpenses() const;
    /** @brief Stop sound, turn on lighting and block further show preparations.
     */
    void triggerEmergencyEvacuation();
    /** @brief Return the venue to its normal mode and switch off stage equipment.
     */
    void resetAfterEvacuation();
    const Hall& findHall(const std::string& hallName) const;
    Money payrollForMonths(int months, const std::string& currency) const;
    const std::string& getName() const;
    const Address& getAddress() const;
    const std::vector<Employee>& getStaff() const;
    const LightningSystem& getLighting() const;
    const SoundSystem& getSound() const;
    bool isEvacuating() const;
};
