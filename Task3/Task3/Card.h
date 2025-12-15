#ifndef CARD_H
#define CARD_H

#include <iosfwd>
#include <string>
#include <cstdint>

class Player;

class Card {
public:
    enum class Category { MAGIC, FIGHTER };

    Card(const std::string& name, int magicCost);
    Card(const Card&) = delete;
    Card& operator=(const Card&) = delete;
    virtual ~Card();

    const std::string& getName() const;
    int getMagicCost() const;
    std::uint32_t getId() const;

    // Called when the card is moved to the "activated" collection.
    virtual void onActivated();

    virtual Card& use(Player& currentPlayer, Player& opponent) = 0;
    virtual Category getCategory() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Card& c);

protected:
    virtual void write(std::ostream& os) const;

private:
    static std::uint32_t nextId_;
    std::string name_;
    int magicCost_ = 0;
    std::uint32_t id_ = 0;
};

#endif
