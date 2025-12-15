#include "Fighter.h"
#include "Player.h"
#include <ostream>

Fighter::Fighter(const std::string& name, int magicCost, int power)
    : Card(name, magicCost), power_(power) {}

int Fighter::getPower() const { return power_; }

void Fighter::onActivated() {
    firstUseAfterActivation_ = true;
}

bool Fighter::consumeFirstUseFlag() {
    if (firstUseAfterActivation_) {
        firstUseAfterActivation_ = false;
        return true; // first use -> skip effect
    }
    return false;
}

Card& Fighter::use(Player& /*currentPlayer*/, Player& opponent) {
    if (consumeFirstUseFlag()) {
        return *this; // no effect
    }
    opponent.changeLife(-power_);
    return *this;
}

void Fighter::write(std::ostream& os) const {
    Card::write(os);
    os << " (power: " << power_ << ")";
}
