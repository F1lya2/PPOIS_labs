#pragma once

#include <string>

/// Parts of a person's full name.
class Name {
private:
    std::string firstName;
    std::string lastName;
    std::string middleName;

public:
    Name(const std::string& givenName, const std::string& familyName, const std::string& patronymic = "");
    const std::string& getFirstName() const;
    const std::string& getLastName() const;
    const std::string& getMiddleName() const;
    /// Format the family name, given name and optional patronymic as one string.
    std::string getFullName() const;

    bool matchesFamilyName(const std::string& familyName) const;
};
