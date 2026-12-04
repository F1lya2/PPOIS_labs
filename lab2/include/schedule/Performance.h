#pragma once

#include "production/Production.h"
#include "infrastructure/Hall.h"
#include "schedule/TimeSlot.h"
#include "core/Money.h"

class BoxOffice;

/** @brief One scheduled showing with a separate seat map.
 * @ingroup schedule
 */
class Performance {
private:
    friend class BoxOffice;

    int id;
    Production production;
    Hall hall;
    TimeSlot slot;
    Money basePrice;
    bool started;
    bool finished;
    std::string cancellation;

    void reserveSeat(int row, int number);
    void releaseSeat(int row, int number);

public:
    Performance(int number, const Production& show, const Hall& room, const TimeSlot& time, const Money& price);
    Performance(const Performance&) = default;
    Performance(Performance&&) noexcept = default;
    Performance& operator=(const Performance&) = delete;
    Performance& operator=(Performance&&) = delete;

    int getId() const;
    bool canCancel() const;
    const Hall& getHall() const;
    const TimeSlot& getSlot() const;
    const Money& getBasePrice() const;
    const std::string& getTitle() const;
    bool isCancelled() const;
    bool conflictsWith(const Performance& other) const;
    void ensureSelling() const;
    void checkAudience(const Spectator& spectator) const;
    /** @brief Record a cancellation reason before the showing starts.
     */
    void cancel(const std::string& reason);
    /** @brief Start a scheduled showing and close ticket sales and refunds.
     */
    void start();
    void finish();
    bool isRunning() const;
    void ensureRefundable() const;
};
