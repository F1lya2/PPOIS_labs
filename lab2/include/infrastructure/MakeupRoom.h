#pragma once

/// Dressing room with a capacity limit.
class MakeupRoom {
private:
    int roomNumber;
    int capacity;
    bool isOccupied;

public:
    MakeupRoom(int number, int roomCapacity);
    void occupy();
    void free();
    bool getIsOccupied() const;
    int getRoomNumber() const;

    bool canAccommodate(int people) const;
    void reserveFor(int people);
};
