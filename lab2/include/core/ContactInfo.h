#pragma once

#include <string>

/// Phone and email contact details.
class ContactInfo {
private:
    std::string phone;
    std::string email;

public:
    ContactInfo(const std::string& phoneNumber, const std::string& emailAddress);
    const std::string& getPhone() const;
    const std::string& getEmail() const;
    /// Check the structure of the email address.
    bool hasValidEmail() const;

    bool hasValidPhone() const;
    bool canBeContacted() const;
};
