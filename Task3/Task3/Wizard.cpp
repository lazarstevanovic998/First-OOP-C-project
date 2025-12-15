#include "Wizard.h"
#include "Player.h"
#include "CardCollection.h"
#include <ostream>

Wizard::Wizard(const std::string& name, int magicCost, int power)
    : Fighter(name, magicCost, power) {}

void Wizard::write(std::ostream& os) const {
    Fighter::write(os);
    os << " - WIZARD";
}

Card& Wizard::use(Player& /*currentPlayer*/, Player& opponent) {
    // As a fighter, the first use after activation does nothing.
    if (consumeFirstUseFlag()) {
        return *this;
    }

    // Deal damage to opponent: doubled power.
    opponent.changeLife(-2 * getPower());

    // Find opponent's activated fighter with minimum power (first in case of ties).
    Fighter* minFighter = nullptr;
    std::uint32_t minId = 0;

    CardCollection& activated = opponent.activatedCards();
    const int n = activated.size();
    for (int i = 0; i < n; ++i) {
        Card* c = activated[i];
        auto* f = dynamic_cast<Fighter*>(c);
        if (!f) continue;

        if (!minFighter || f->getPower() < minFighter->getPower()) {
            minFighter = f;
            minId = f->getId();
        }
    }

    if (minFighter && minFighter->getPower() < getPower()) {
        Card* removed = activated.removeById(minId);
        if (removed) {
            opponent.graveyardCards().add(removed);
        }
    }

    return *this;
}
