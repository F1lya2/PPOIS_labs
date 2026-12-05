#pragma once

#include "sales/BoxOffice.h"

/** @brief Attendance derived from checked-in tickets for one showing.
 * @ingroup operations
 */
class AttendanceReport {
private:
    int performanceId;
    int seatCount;
    int admissions;

public:
    explicit AttendanceReport(const Performance& show);
    int getAdmissions() const;
    void refresh(const BoxOffice& office);
    double occupancyPercent() const;
    int emptySeats() const;
};
