#pragma once

#include "sales/BoxOffice.h"

/** @brief Revenue and ticket count for one showing.
 * @ingroup sales
 */
class SalesReport {
private:
    int performanceId;
    Money revenue;
    int soldTickets;

public:
    explicit SalesReport(const Performance& performance);
    int getSoldTickets() const;
    const Money& getRevenue() const;
    void refresh(const BoxOffice& office);
    Money averagePrice() const;
    Money marginAfter(const Money& expenses) const;
};
