#pragma once

#include "core/Person.h"

/// Audience member enrolled in the loyalty program.
class Spectator : public Person {
private:
    int loyaltyPoints;
    bool isRegular;

    void updateLoyaltyStatus();

public:
    Spectator(const Name& visitorName, const Date& birthday, const ContactInfo& contactDetails);
    int getLoyaltyPoints() const;
    bool getIsRegular() const;
    /// Award points and update the regular-visitor status.
    void addLoyaltyPoints(int points);

    void redeemLoyaltyPoints(int points);
};
