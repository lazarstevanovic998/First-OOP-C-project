#include "Card.h"
#include <ostream>

std::uint32_t Card::nextId_ = 1;

Card::Card(const std::string& name, int magicCost)
    : name_(name), magicCost_(magicCost), id_(nextId_++) {}

Card::~Card() = default;

const std::string& Card::getName() const { return name_; }
int Card::getMagicCost() const { return magicCost_; }
std::uint32_t Card::getId() const { return id_; }

void Card::onActivated() {
    // default: nothing
}

void Card::write(std::ostream& os) const {
    os << "[" << id_ << "] "
       << "\""<< name_ << "\" "
       << "(cost: " << magicCost_ << ")";
}

std::ostream& operator<<(std::ostream& os, const Card& c) {
    c.write(os);
    return os;
}
