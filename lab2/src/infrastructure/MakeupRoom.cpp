#include "infrastructure/MakeupRoom.h"
#include "exceptions/TheaterException.h"

MakeupRoom::MakeupRoom(int number, int roomCapacity)
    : roomNumber(number), capacity(roomCapacity), isOccupied(false) {
    if (roomNumber <= 0 || capacity <= 0) throw TheaterException("Invalid dressing room dimensions.");
}
void MakeupRoom::occupy() {
    reserveFor(1);
}
void MakeupRoom::free() { isOccupied = false; }
bool MakeupRoom::getIsOccupied() const { return isOccupied; }
int MakeupRoom::getRoomNumber() const { return roomNumber; }

bool MakeupRoom::canAccommodate(int people) const {
    return !isOccupied && people > 0 && people <= capacity;
}

void MakeupRoom::reserveFor(int people) {
    if (!canAccommodate(people)) throw TheaterException("Dressing room cannot accommodate the group.");
    isOccupied = true;
}
