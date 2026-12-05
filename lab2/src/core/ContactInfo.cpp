#include "core/ContactInfo.h"
#include <string_view>

ContactInfo::ContactInfo(const std::string& phoneNumber, const std::string& emailAddress) : phone(phoneNumber), email(emailAddress) {}
const std::string& ContactInfo::getPhone() const { return phone; }
const std::string& ContactInfo::getEmail() const { return email; }
bool ContactInfo::hasValidEmail() const {
    const auto atSign = email.find('@');
    if (atSign == 0 || atSign == std::string::npos || atSign == email.size() - 1) return false;
    const auto domainDot = email.find('.', atSign + 1);
    return domainDot != std::string::npos && domainDot > atSign + 1 && domainDot + 1 < email.size()
        && email.find('@', atSign + 1) == std::string::npos && email.find_first_of(" \t\r\n") == std::string::npos;
}

bool ContactInfo::hasValidPhone() const {
    constexpr int minimumDigits = 7;
    constexpr int maximumDigits = 15;
    int digits = 0;
    for (std::size_t index = 0; index < phone.size(); ++index) {
        const char character = phone[index];
        if (character >= '0' && character <= '9') {
            ++digits;
        } else if (!(character == '+' && index == 0) && std::string_view(" ()-").find(character) == std::string_view::npos) {
            return false;
        }
    }
    return digits >= minimumDigits && digits <= maximumDigits;
}

bool ContactInfo::canBeContacted() const {
    return hasValidEmail() || hasValidPhone();
}
