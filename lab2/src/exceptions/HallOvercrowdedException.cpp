#include "exceptions/HallOvercrowdedException.h"

HallOvercrowdedException::HallOvercrowdedException(int hallCapacity, int requestedSeats)
    : TheaterException("Переполнение зала! Вместимость: " + std::to_string(hallCapacity) + ", продано: " + std::to_string(requestedSeats)),
      capacity(hallCapacity), soldTickets(requestedSeats) {}
int HallOvercrowdedException::getCapacity() const { return capacity; }
int HallOvercrowdedException::getSoldTickets() const { return soldTickets; }
