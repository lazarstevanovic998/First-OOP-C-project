#ifndef SPELL_H
#define SPELL_H

#include "Card.h"

// The assignment does not define how a Spell affects players.
// Therefore, Spell remains abstract (it only fixes the category).
class Spell : public Card {
public:
    Spell(const std::string& name, int magicCost) : Card(name, magicCost) {}
    Category getCategory() const override { return Category::MAGIC; }
    // use(...) is still pure -> Spell is abstract
};

#endif
