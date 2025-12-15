#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Wizard.h"
#include "Fighter.h"
#include "CardCollection.h"
#include "Player.h"

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Cards allocated on stack for a simple demo.
    Wizard w1("Gandalf", 20, 15);
    Fighter f1("Soldier", 5, 6);
    Fighter f2("Archer", 5, 3);

    Wizard w2("Saruman", 20, 10);
    Fighter f3("Orc", 5, 4);

    // Decks
    CardCollection deck1;
    deck1.add(&w1).add(&f1).add(&f2);

    CardCollection deck2;
    deck2.add(&w2).add(&f3);

    Player p1("Pera", 100, 100, deck1);
    Player p2("Mika", 100, 100, deck2);

    // Draw all cards to hand for this demo.
    while (p1.drawRandomToHand()) {}
    while (p2.drawRandomToHand()) {}

    // Activate first affordable card for each player
    p1.activateFirstAffordable();
    p2.activateFirstAffordable();

    // Use activated cards twice to demonstrate "first use does nothing" for fighters.
    std::cout << "Before use: P2 life = " << p2.getLife() << "\n";
    p1.useActivatedByIndex(0, p2); // first use -> no effect for Fighter/Wizard
    std::cout << "After 1st use: P2 life = " << p2.getLife() << "\n";
    p1.useActivatedByIndex(0, p2); // second use -> Wizard effect if activated card is a Wizard
    std::cout << "After 2nd use: P2 life = " << p2.getLife() << "\n\n";

    std::cout << "P2 activated cards:\n" << p2.activatedCards() << "\n";
    std::cout << "P2 graveyard cards:\n" << p2.graveyardCards() << "\n";

    return 0;
}
