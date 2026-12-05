#include "schedule/Performance.h"
#include "exceptions/TheaterException.h"
#include "exceptions/InvalidPerformanceStateException.h"
#include "exceptions/PerformanceCancelledException.h"

Performance::Performance(int number, const Production& show, const Hall& room, const TimeSlot& time, const Money& price)
    : id(number), production(show), hall(room), slot(time), basePrice(price), started(false), finished(false) {
    if (id <= 0 || price.getAmount() < 0) throw TheaterException("Invalid performance ID or price.");
    if (!production.isReadyOn(time.getDate()) || production.requiredMinutes() > time.getDuration()) {
        throw TheaterException("Production is not ready or does not fit the time slot.", show.getTitle());
    }
    if (hall.availableSeatCount() != static_cast<int>(hall.getSeats().size()) || hall.getSeats().empty()) {
        throw TheaterException("A showing requires an unused, nonempty seating plan.", hall.getName());
    }
}

int Performance::getId() const { return id; }

const Hall& Performance::getHall() const { return hall; }

const TimeSlot& Performance::getSlot() const { return slot; }

const Money& Performance::getBasePrice() const { return basePrice; }

const std::string& Performance::getTitle() const { return production.getTitle(); }

bool Performance::isCancelled() const { return !cancellation.empty(); }

bool Performance::conflictsWith(const Performance& other) const {
    return !isCancelled() && !other.isCancelled() && hall.getName() == other.hall.getName() && slot.overlaps(other.slot);
}

void Performance::ensureSelling() const {
    if (isCancelled()) throw PerformanceCancelledException(getTitle(), cancellation);
    if (started) throw InvalidPerformanceStateException("sell ticket", getTitle());
}

void Performance::checkAudience(const Spectator& spectator) const {
    production.admit(spectator, slot.getDate());
}

bool Performance::canCancel() const {
    return !started && !isCancelled();
}

void Performance::cancel(const std::string& reason) {
    if (!canCancel() || reason.empty()) throw InvalidPerformanceStateException("cancel", getTitle());
    cancellation = reason;
}

void Performance::start() {
    if (isCancelled()) throw PerformanceCancelledException(getTitle(), cancellation);
    if (started) throw InvalidPerformanceStateException("start", getTitle());
    started = true;
}

void Performance::finish() {
    if (!isRunning()) throw InvalidPerformanceStateException("finish", getTitle());
    finished = true;
}

bool Performance::isRunning() const { return started && !finished; }

void Performance::ensureRefundable() const {
    if (started) throw InvalidPerformanceStateException("refund", getTitle());
}

void Performance::reserveSeat(int row, int number) {
    ensureSelling();
    hall.reserveSeat(row, number);
}

void Performance::releaseSeat(int row, int number) {
    hall.releaseSeat(row, number);
}
