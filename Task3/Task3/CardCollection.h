#ifndef CARD_COLLECTION_H
#define CARD_COLLECTION_H

#include <iosfwd>
#include <cstdint>

class Card;

class CardCollection {
    struct Node {
        Card* card = nullptr;
        Node* next = nullptr;
        Node(Card* c, Node* n = nullptr) : card(c), next(n) {}
    };

public:
    CardCollection() = default;
    ~CardCollection();

    CardCollection(const CardCollection& other);
    CardCollection& operator=(const CardCollection& other);

    CardCollection(CardCollection&& other) noexcept;
    CardCollection& operator=(CardCollection&& other) noexcept;

    CardCollection& add(Card* c);

    int size() const;

    // Get by index / id
    Card* operator[](int index);
    const Card* operator[](int index) const;

    Card* operator[](std::uint32_t id);
    const Card* operator[](std::uint32_t id) const;

    // Remove by index / id
    Card* operator()(int index);               // remove by index
    Card* operator()(std::uint32_t id);        // remove by id

    // Remove random card
    Card* operator~();

    // Explicit removal helpers (used by Wizard)
    Card* removeAt(int index);
    Card* removeById(std::uint32_t id);

    friend std::ostream& operator<<(std::ostream& os, const CardCollection& col);

private:
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    int count_ = 0;

    void clearNodes();
    void copyFrom(const CardCollection& other);
    Node* nodeAt(int index) const;
};

#endif
