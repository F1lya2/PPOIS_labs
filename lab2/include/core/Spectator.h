#pragma once

#include "core/Person.h"

/** @brief Audience member enrolled in the loyalty program.
 * @ingroup core
 */
class Spectator : public Person {
private:
    int loyaltyPoints;
    bool isRegular;

    void updateLoyaltyStatus();

public:
    Spectator(const Name& visitorName, const Date& birthday, const ContactInfo& contactDetails);
    int getLoyaltyPoints() const;
    bool getIsRegular() const;
    /** @brief Award points and update the regular-visitor status.
     */
    void addLoyaltyPoints(int points);

    void redeemLoyaltyPoints(int points);
};
