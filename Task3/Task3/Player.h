#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "CardCollection.h"

class Card;

class Player {
public:
    Player(const std::string& name, int lifeEnergy, int magicEnergy, const CardCollection& deck);

    const std::string& getName() const;
    int getLife() const;
    int getMagic() const;

    void changeLife(int delta);
    void changeMagic(int delta);

    const CardCollection& deckCards() const;
    const CardCollection& handCards() const;
    const CardCollection& activatedCards() const;
    const CardCollection& graveyardCards() const;

    CardCollection& deckCards();
    CardCollection& handCards();
    CardCollection& activatedCards();
    CardCollection& graveyardCards();

    // Helper: draw a random card from deck to hand
    bool drawRandomToHand();

    // Activate the first card from hand that is affordable (cost <= magic).
    // Activation moves the card to activated cards and reduces magic.
    // This does NOT automatically "use" the card; call useActivatedByIndex().
    bool activateFirstAffordable();

    // Use an activated card by index (calls Card::use)
    bool useActivatedByIndex(int index, Player& opponent);

private:
    std::string name_;
    int life_ = 0;
    int magic_ = 0;

    CardCollection deck_;
    CardCollection hand_;
    CardCollection activated_;
    CardCollection graveyard_;
};

#endif
