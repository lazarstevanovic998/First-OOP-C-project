#ifndef FIGHTER_H
#define FIGHTER_H

#include "Card.h"

class Fighter : public Card {
public:
    Fighter(const std::string& name, int magicCost, int power);
    ~Fighter() override = default;

    int getPower() const;

    // Compare by power
    friend bool operator>(const Fighter& a, const Fighter& b) { return a.power_ > b.power_; }

    Category getCategory() const override { return Category::FIGHTER; }

    // Default fighter behavior:
    // - first use after activation: no effect
    // - later uses: subtract opponent life by `power`
    Card& use(Player& currentPlayer, Player& opponent) override;

    void onActivated() override;

protected:
    // For derived classes (e.g., Wizard) to implement the "first use does nothing" rule.
    bool consumeFirstUseFlag();

    void write(std::ostream& os) const override;

private:
    int power_ = 0;
    bool firstUseAfterActivation_ = true;
};

#endif
