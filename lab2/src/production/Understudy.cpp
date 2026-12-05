#include "production/Understudy.h"
#include "exceptions/TheaterException.h"
#include <algorithm>
#include <limits>

Understudy::Understudy(const Actor& substitute, const Role& character, int trainingTarget)
    : understudy(substitute), role(character), requiredMinutes(trainingTarget), trainedMinutes(0) {
    if (requiredMinutes <= 0) throw TheaterException("Understudy needs a positive training target.");
}

void Understudy::creditTraining(int minutes) {
    if (minutes <= 0 || minutes > std::numeric_limits<int>::max() - trainedMinutes) {
        throw TheaterException("Invalid training duration.");
    }
    trainedMinutes += minutes;
}

int Understudy::remainingTraining() const {
    return std::max(0, requiredMinutes - trainedMinutes);
}

bool Understudy::canReplaceOn(const Date& date) const {
    return remainingTraining() == 0 && understudy.isAvailable(date) && role.accepts(understudy.getEmployee(), date);
}
