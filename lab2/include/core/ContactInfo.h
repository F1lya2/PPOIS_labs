#pragma once

#include <string>

/** @brief Phone and email contact details.
 * @ingroup core
 */
class ContactInfo {
private:
    std::string phone;
    std::string email;

public:
    ContactInfo(const std::string& phoneNumber, const std::string& emailAddress);
    const std::string& getPhone() const;
    const std::string& getEmail() const;
    /** @brief Check the structure of the email address.
     */
    bool hasValidEmail() const;

    bool hasValidPhone() const;
    bool canBeContacted() const;
};
