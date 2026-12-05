#include "operations/AttendanceReport.h"

AttendanceReport::AttendanceReport(const Performance& show)
    : performanceId(show.getId()), seatCount(static_cast<int>(show.getHall().getSeats().size())), admissions(0) {}

int AttendanceReport::getAdmissions() const { return admissions; }

void AttendanceReport::refresh(const BoxOffice& office) {
    admissions = 0;
    for (const auto& entry : office.getTickets()) {
        const Ticket& ticket = entry.second;
        if (ticket.getPerformanceId() == performanceId && ticket.isCheckedIn()) ++admissions;
    }
}

double AttendanceReport::occupancyPercent() const {
    constexpr double percentBase = 100.0;
    return percentBase * admissions / seatCount;
}

int AttendanceReport::emptySeats() const { return seatCount - admissions; }
