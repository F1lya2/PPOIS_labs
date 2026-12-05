#include "Fixtures.h"
#include "TestSupport.h"
#include "exceptions/ActorUnavailableException.h"
#include "exceptions/RoleAlreadyAssignedException.h"
#include "exceptions/ScheduleConflictException.h"
#include "operations/PropInventory.h"
#include "production/RehearsalPlan.h"
#include "production/Understudy.h"
#include <limits>

void testRolesAndActors() {
    auto actor = performer();
    const Role lead("Captain", "Leading role", 18);
    const Role senior("General", "Supporting role", 60);
    CHECK(lead.getName() == "Captain" && lead.matchesDescription("Leading"));
    CHECK(!lead.matchesDescription("") && !lead.matchesDescription("Ending"));
    CHECK(lead.accepts(actor.getEmployee(), showDate));
    CHECK(!senior.accepts(actor.getEmployee(), showDate));
    CHECK(actor.getId() == "actor-1" && actor.displayName() == "Brown Alex");
    CHECK(actor.isAvailable(showDate));
    actor.markUnavailable(showDate);
    actor.markUnavailable(showDate);
    CHECK(!actor.isAvailable(showDate));
    CHECK(actor.canWear(Costume("Captain", "M"), "Captain"));
    CHECK(!actor.canWear(Costume("Pirate", "M"), "Captain"));

    Cast cast("The Play", showDate);
    CHECK(!cast.isReadyOn(showDate));
    THROWS(TheaterException, cast.actorFor("Captain"));
    const auto unavailable = THROWS(ActorUnavailableException, cast.assign(lead, actor));
    CHECK(unavailable.getActorName() == "Brown Alex" && unavailable.getDate() == showDate.toString());
    CHECK(actor.restoreAvailability(showDate) && !actor.restoreAvailability(showDate));
    actor.markUnavailable(Date(16, 4, 2026));

    const Genre drama("Drama", "Classics");
    const Director director(staff("Director"), drama);
    CHECK(director.isQualifiedFor(drama, showDate));
    CHECK(!director.isQualifiedFor(Genre("Comedy", ""), showDate));
    CHECK(!director.isQualifiedFor(drama, Date(13, 4, 2020)));
    THROWS(TheaterException, director.assignActor(cast, senior, actor, showDate));
    THROWS(TheaterException, director.assignActor(cast, lead, actor, Date(13, 4, 2020)));
    THROWS(TheaterException, cast.assign(senior, actor));
    director.assignActor(cast, lead, actor, showDate);
    CHECK(cast.isReadyOn(showDate) && !cast.isReadyOn(Date(16, 4, 2026)));
    CHECK(cast.actorFor("Captain").getId() == actor.getId());
    const auto assigned = THROWS(RoleAlreadyAssignedException, cast.assign(lead, actor));
    CHECK(assigned.getRoleName() == "Captain" && assigned.getCurrentActor() == "Brown Alex");
    CHECK(cast.unassign("Captain") && !cast.unassign("Captain"));

    Understudy substitute(actor, lead, 60);
    THROWS(TheaterException, substitute.creditTraining(0));
    CHECK(!substitute.canReplaceOn(showDate) && substitute.remainingTraining() == 60);
    substitute.creditTraining(30);
    CHECK(substitute.remainingTraining() == 30);
    substitute.creditTraining(40);
    CHECK(substitute.canReplaceOn(showDate) && !substitute.canReplaceOn(Date(16, 4, 2026)));
    THROWS(TheaterException, Understudy(actor, lead, 0));
    THROWS(TheaterException, Role("", "", 18));
    THROWS(TheaterException, Actor("", staff(), "M"));
}

void testScriptsAndProduction() {
    const Genre drama("Drama", "Historic play");
    CHECK(drama.getTitle() == "Drama" && drama.getDescription() == "Historic play");
    CHECK(drama.matchesQuery("Historic") && !drama.matchesQuery("Comedy"));
    auto scene = openingScene();
    Prop sword("Sword", "Wood");
    scene.requireProp(sword);
    PropInventory stock("Storage", 2);
    CHECK(!scene.hasPropsAt(stock, "Stage"));
    stock.registerProp(sword);
    CHECK(scene.hasPropsAt(stock, "Storage") && !scene.hasPropsAt(stock, "Stage"));
    stock.dispatch("Sword", "Stage");
    CHECK(scene.hasPropsAt(stock, "Stage"));
    THROWS(TheaterException, scene.requireProp(sword));
    THROWS(TheaterException, Scene("Invalid", 0, 1));
    Script script(Name("Anna", "Day"), 10, 2);
    CHECK(script.getAuthor().matchesFamilyName("Day"));
    script.appendScene(scene);
    script.appendScene(Scene("Finishing", 15, 0));
    CHECK(script.runningTime() == 65 && !script.containsScene("Credits"));
    THROWS(TheaterException, script.appendScene(scene));
    THROWS(TheaterException, Script(Name("A", "B"), -1, 1));
    const Script tooLong(Name("A", "B"), std::numeric_limits<int>::max(), 2);
    THROWS(TheaterException, tooLong.runningTime());
    Script oversized(Name("A", "B"), std::numeric_limits<int>::max(), 1);
    oversized.appendScene(scene);
    THROWS(TheaterException, oversized.runningTime());

    Production production = play(false);
    CHECK(!production.isPublished() && !production.isReadyOn(showDate));
    production.publish(showDate);
    CHECK(production.isPublished() && production.isReadyOn(showDate));
    CHECK(production.getTitle() == "The Play" && production.requiredMinutes() == 40);
    production.admit(visitor(), showDate);
    THROWS(TheaterException, production.admit(visitor(Date(16, 4, 2010)), showDate));
    CHECK(production.matches("Historic") && production.matches("The Play") && !production.matches(""));
    const Cast emptyCast("The Play", showDate);
    Production empty("The Play", drama, AgeRestriction(16), script, emptyCast);
    THROWS(TheaterException, empty.publish(showDate));
    THROWS(TheaterException, Production("", drama, AgeRestriction(16), script, emptyCast));
}

void testRehearsals() {
    const auto scene = openingScene();
    THROWS(TheaterException, Rehearsal(scene, TimeSlot(showDate, 300, 29)));
    const TimeSlot slot(showDate, 300, 45);
    Rehearsal rehearsal(scene, slot);
    CHECK(rehearsal.getSceneTitle() == scene.getTitle());
    CHECK(rehearsal.getSlot().getStartMinute() == 300 && rehearsal.creditedMinutes() == 0);
    THROWS(TheaterException, rehearsal.finish());
    auto absent = performer();
    absent.markUnavailable(showDate);
    THROWS(ActorUnavailableException, rehearsal.invite(absent));
    rehearsal.invite(performer());
    THROWS(TheaterException, rehearsal.invite(performer()));

    RehearsalPlan plan("The Play", 90);
    plan.add(rehearsal);
    const auto collision = THROWS(ScheduleConflictException, plan.add(Rehearsal(Scene("Closing", 30, 0), slot)));
    CHECK(collision.getEvent1() == "Opening" && collision.getEvent2() == "Closing");
    CHECK(plan.remainingMinutes() == 90);
    Director director(staff("Director"), Genre("Drama", "Classics"));
    plan.completeOn(slot, director);
    CHECK(director.getAccreditedRehearsals() == 1);
    CHECK(plan.remainingMinutes() == 45);
    THROWS(TheaterException, plan.completeOn(slot, director));
    THROWS(TheaterException, plan.completeOn(TimeSlot(showDate, 360, 45), director));
    THROWS(TheaterException, RehearsalPlan("Empty", 0));

    rehearsal.finish();
    CHECK(rehearsal.creditedMinutes() == 45);
    THROWS(TheaterException, rehearsal.invite(performer()));
    Rehearsal past(scene, TimeSlot(Date(1, 1, 2020), 360, 45));
    past.invite(performer());
    THROWS(TheaterException, director.review(past));
}
