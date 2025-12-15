#include "CardCollection.h"
#include "Card.h"
#include <ostream>
#include <cstdlib>

CardCollection::~CardCollection() {
    clearNodes();
}

void CardCollection::clearNodes() {
    while (head_) {
        Node* old = head_;
        head_ = head_->next;
        delete old;
    }
    tail_ = nullptr;
    count_ = 0;
}

void CardCollection::copyFrom(const CardCollection& other) {
    // Copy nodes (shallow copy of Card*), because Card itself is non-copyable.
    for (Node* cur = other.head_; cur; cur = cur->next) {
        add(cur->card);
    }
}

CardCollection::CardCollection(const CardCollection& other) {
    copyFrom(other);
}

CardCollection& CardCollection::operator=(const CardCollection& other) {
    if (this != &other) {
        clearNodes();
        copyFrom(other);
    }
    return *this;
}

CardCollection::CardCollection(CardCollection&& other) noexcept
    : head_(other.head_), tail_(other.tail_), count_(other.count_) {
    other.head_ = other.tail_ = nullptr;
    other.count_ = 0;
}

CardCollection& CardCollection::operator=(CardCollection&& other) noexcept {
    if (this != &other) {
        clearNodes();
        head_ = other.head_;
        tail_ = other.tail_;
        count_ = other.count_;
        other.head_ = other.tail_ = nullptr;
        other.count_ = 0;
    }
    return *this;
}

CardCollection& CardCollection::add(Card* c) {
    Node* n = new Node(c);
    if (!head_) head_ = tail_ = n;
    else {
        tail_->next = n;
        tail_ = n;
    }
    ++count_;
    return *this;
}

int CardCollection::size() const { return count_; }

CardCollection::Node* CardCollection::nodeAt(int index) const {
    if (index < 0 || index >= count_) return nullptr;
    Node* cur = head_;
    for (int i = 0; i < index; ++i) cur = cur->next;
    return cur;
}

Card* CardCollection::operator[](int index) {
    Node* n = nodeAt(index);
    return n ? n->card : nullptr;
}

const Card* CardCollection::operator[](int index) const {
    Node* n = nodeAt(index);
    return n ? n->card : nullptr;
}

Card* CardCollection::operator[](std::uint32_t id) {
    for (Node* cur = head_; cur; cur = cur->next)
        if (cur->card && cur->card->getId() == id) return cur->card;
    return nullptr;
}

const Card* CardCollection::operator[](std::uint32_t id) const {
    for (Node* cur = head_; cur; cur = cur->next)
        if (cur->card && cur->card->getId() == id) return cur->card;
    return nullptr;
}

Card* CardCollection::removeAt(int index) {
    if (index < 0 || index >= count_) return nullptr;

    Node* prev = nullptr;
    Node* cur = head_;
    for (int i = 0; i < index; ++i) {
        prev = cur;
        cur = cur->next;
    }

    Card* removedCard = cur->card;

    if (!prev) head_ = cur->next;
    else prev->next = cur->next;

    if (cur == tail_) tail_ = prev;

    delete cur;
    --count_;
    return removedCard;
}

Card* CardCollection::removeById(std::uint32_t id) {
    Node* prev = nullptr;
    Node* cur = head_;

    while (cur) {
        if (cur->card && cur->card->getId() == id) {
            Card* removedCard = cur->card;

            if (!prev) head_ = cur->next;
            else prev->next = cur->next;

            if (cur == tail_) tail_ = prev;

            delete cur;
            --count_;
            return removedCard;
        }
        prev = cur;
        cur = cur->next;
    }
    return nullptr;
}

Card* CardCollection::operator()(int index) { return removeAt(index); }
Card* CardCollection::operator()(std::uint32_t id) { return removeById(id); }

Card* CardCollection::operator~() {
    if (count_ <= 0) return nullptr;
    int index = std::rand() % count_;
    return removeAt(index);
}

std::ostream& operator<<(std::ostream& os, const CardCollection& col) {
    for (CardCollection::Node* cur = col.head_; cur; cur = cur->next) {
        if (cur->card) os << *(cur->card) << "\n";
    }
    return os;
}
