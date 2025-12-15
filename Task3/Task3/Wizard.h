#ifndef WIZARD_H
#define WIZARD_H

#include "Fighter.h"

class Wizard : public Fighter {
public:
    Wizard(const std::string& name, int magicCost, int power);
    ~Wizard() override = default;

    Card& use(Player& currentPlayer, Player& opponent) override;

protected:
    void write(std::ostream& os) const override;
};

#endif
