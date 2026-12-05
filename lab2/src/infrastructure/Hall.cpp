#include "infrastructure/Hall.h"
#include "exceptions/HallOvercrowdedException.h"
#include "exceptions/SeatNotAvailableException.h"
#include <algorithm>

Hall::Hall(const std::string& hallName, int maximumCapacity) : name(hallName), capacity(maximumCapacity) {
    if (name.empty() || capacity <= 0) throw TheaterException("Hall name and a positive capacity are required.");
}
const std::string& Hall::getName() const { return name; }
int Hall::getCapacity() const { return capacity; }
const std::vector<Seat>& Hall::getSeats() const { return seats; }
void Hall::addSeat(const Seat& seat) {
    const int nextCount = static_cast<int>(seats.size()) + 1;
    if (nextCount > capacity) throw HallOvercrowdedException(capacity, nextCount);
    if (findSeat(seat.getRow(), seat.getNumber())) throw TheaterException("Seat coordinates already exist in this hall.");
    seats.push_back(seat);
}
Seat* Hall::findAvailableSeat(int row) {
    for (auto& seat : seats) {
        if (seat.getRow() == row && !seat.getIsBooked()) {
            return &seat;
        }
    }
    return nullptr;
}

const Seat* Hall::findSeat(int row, int number) const {
    for (const auto& seat : seats) {
        if (seat.matchesPosition(row, number)) return &seat;
    }
    return nullptr;
}

int Hall::countSeatsInCategory(const std::string& category) const {
    return static_cast<int>(std::count_if(seats.begin(), seats.end(), [&](const Seat& seat) {
        return seat.getCategory() == category;
    }));
}

int Hall::availableSeatCount() const {
    return static_cast<int>(std::count_if(seats.begin(), seats.end(), [](const Seat& seat) {
        return !seat.getIsBooked();
    }));
}

void Hall::reserveSeat(int row, int number) {
    auto& seat = requireSeat(row, number);
    if (seat.getIsBooked()) throw SeatNotAvailableException(number, name);
    seat.book();
}

void Hall::releaseSeat(int row, int number) {
    requireSeat(row, number).free();
}

Seat& Hall::requireSeat(int row, int number) {
    for (auto& seat : seats) {
        if (seat.matchesPosition(row, number)) return seat;
    }
    throw SeatNotAvailableException(number, name);
}
