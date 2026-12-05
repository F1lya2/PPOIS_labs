#include "Fixtures.h"

Employee staff(const std::string& position, const std::string& email) {
    return Employee(Name("Alex", "Brown"), Date(14, 4, 1990), ContactInfo("+375291234567", email),
                    Money(1000, currencyCode), Date(14, 4, 2020), position);
}

Actor performer() {
    return Actor("actor-1", staff(), "M");
}

Scene openingScene() {
    return Scene("Opening", 30, 2);
}

Hall mainHall() {
    Hall hall("Main Hall", 4);
    hall.addSeat(Seat(1, 1, "Standard"));
    hall.addSeat(Seat(1, 2, "Standard"));
    hall.addSeat(Seat(2, 1, "Premium"));
    return hall;
}

Production play(bool published) {
    const Genre genre("Drama", "Historic play");
    Script script(Name("Anna", "Day"), 10, 1);
    script.appendScene(openingScene());
    Cast cast("The Play", showDate);
    cast.assign(Role("Captain", "Leading role", 18), performer());
    Production production("The Play", genre, AgeRestriction(16), script, cast);
    if (published) production.publish(showDate);
    return production;
}

Spectator visitor(const Date& birthday) {
    return Spectator(Name("Sam", "White"), birthday, ContactInfo("", visitorEmail));
}
