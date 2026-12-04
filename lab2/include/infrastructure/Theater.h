#pragma once

#include <string>
#include <vector>
#include "infrastructure/Hall.h"
#include "infrastructure/Stage.h"
#include "infrastructure/LightningSystem.h"
#include "infrastructure/SoundSystem.h"
#include "core/Address.h"
#include "core/Employee.h"

/// Theater venue, employees and equipment.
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
    /// Register an auditorium at the venue.
    void addHall(const Hall& hall);
    /// Hire a staff member with valid contact details.
    void hireEmployee(const Employee& emp);
    /// Remove all staff members in the given position.
    void fireEmployeesByPosition(const std::string& position);
    /// Start the stage equipment and open the curtain.
    void prepareForShow();
    /// Close the curtain and turn off the stage equipment.
    void shutdownAfterShow();
    /// Check whether any hall has enough available seats.
    bool hasHallWithCapacity(int requiredCapacity) const;
    /// Sum the rated capacities of all halls.
    int getTotalCapacity() const;
    /// Record an operating expense for the day.
    void addExpense(double amount);
    /// Read the recorded operating expenses.
    double getDailyExpenses() const;
    /// Stop sound, turn on lighting and block further show preparations.
    void triggerEmergencyEvacuation();
    void resetAfterEvacuation();
    const Hall& findHall(const std::string& hallName) const;
    Money payrollForMonths(int months, const std::string& currency) const;
};
