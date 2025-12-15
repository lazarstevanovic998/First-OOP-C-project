#include "Player.h"
#include "Card.h"

Player::Player(const std::string& name, int lifeEnergy, int magicEnergy, const CardCollection& deck)
    : name_(name), life_(lifeEnergy), magic_(magicEnergy), deck_(deck) {}

const std::string& Player::getName() const { return name_; }
int Player::getLife() const { return life_; }
int Player::getMagic() const { return magic_; }

void Player::changeLife(int delta) { life_ += delta; }
void Player::changeMagic(int delta) { magic_ += delta; }

const CardCollection& Player::deckCards() const { return deck_; }
const CardCollection& Player::handCards() const { return hand_; }
const CardCollection& Player::activatedCards() const { return activated_; }
const CardCollection& Player::graveyardCards() const { return graveyard_; }

CardCollection& Player::deckCards() { return deck_; }
CardCollection& Player::handCards() { return hand_; }
CardCollection& Player::activatedCards() { return activated_; }
CardCollection& Player::graveyardCards() { return graveyard_; }

bool Player::drawRandomToHand() {
    Card* c = ~deck_;
    if (!c) return false;
    hand_.add(c);
    return true;
}

bool Player::activateFirstAffordable() {
    const int n = hand_.size();
    for (int i = 0; i < n; ++i) {
        Card* c = hand_[i];
        if (!c) continue;

        if (c->getMagicCost() <= magic_) {
            c = hand_.removeAt(i);
            if (!c) return false;

            magic_ -= c->getMagicCost();
            c->onActivated();
            activated_.add(c);
            return true;
        }
    }
    return false;
}

bool Player::useActivatedByIndex(int index, Player& opponent) {
    Card* c = activated_[index];
    if (!c) return false;
    c->use(*this, opponent);
    return true;
}
