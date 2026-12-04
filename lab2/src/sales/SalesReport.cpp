#include "sales/SalesReport.h"
#include "exceptions/TheaterException.h"
#include <utility>

SalesReport::SalesReport(const Performance& performance)
    : performanceId(performance.getId()), revenue(0, performance.getBasePrice().getCurrency()), soldTickets(0) {}

int SalesReport::getSoldTickets() const { return soldTickets; }

const Money& SalesReport::getRevenue() const { return revenue; }

void SalesReport::refresh(const BoxOffice& office) {
    Money total(0, revenue.getCurrency());
    int count = 0;
    for (const auto& entry : office.getTickets()) {
        const auto& ticket = entry.second;
        if (ticket.getPerformanceId() != performanceId) continue;
        total = total + ticket.getPrice();
        ++count;
    }
    revenue = std::move(total);
    soldTickets = count;
}

Money SalesReport::averagePrice() const {
    return soldTickets == 0 ? revenue : revenue.scaled(1.0 / soldTickets);
}

Money SalesReport::marginAfter(const Money& expenses) const {
    if (expenses.getAmount() < 0) throw TheaterException("Expenses cannot be negative.");
    return revenue - expenses;
}
