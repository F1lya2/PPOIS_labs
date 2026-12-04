#pragma once

#include "production/Director.h"
#include "schedule/Performance.h"

inline const Date showDate(15, 4, 2026);
inline const Date purchaseDate(1, 4, 2026);
inline constexpr const char* currencyCode = "BYN";
inline constexpr const char* visitorEmail = "visitor@example.org";

Employee staff(const std::string& position = "Actor", const std::string& email = "actor@example.org");
Actor performer();
Scene openingScene();
Hall mainHall();
Production play(bool published = true);
Spectator visitor(const Date& birthday = Date(15, 4, 2005));
