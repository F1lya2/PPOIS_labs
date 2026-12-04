#include "core/Spectator.h"
#include "exceptions/TheaterException.h"
#include <limits>

Spectator::Spectator(const Name& visitorName, const Date& birthday, const ContactInfo& contactDetails)
    : Person(visitorName, birthday, contactDetails), loyaltyPoints(0), isRegular(false) {}
int Spectator::getLoyaltyPoints() const { return loyaltyPoints; }
bool Spectator::getIsRegular() const { return isRegular; }
void Spectator::addLoyaltyPoints(int points) {
    if (points < 0 || points > std::numeric_limits<int>::max() - loyaltyPoints) {
        throw TheaterException("Invalid loyalty point award.");
    }
    loyaltyPoints += points;
    updateLoyaltyStatus();
}

void Spectator::redeemLoyaltyPoints(int points) {
    if (points <= 0 || points > loyaltyPoints) throw TheaterException("Invalid loyalty redemption.");
    loyaltyPoints -= points;
    updateLoyaltyStatus();
}

void Spectator::updateLoyaltyStatus() {
    constexpr int regularStatusThreshold = 100;
    isRegular = loyaltyPoints > regularStatusThreshold;
}
