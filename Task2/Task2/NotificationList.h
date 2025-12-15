#ifndef NOTIFICATION_LIST_H
#define NOTIFICATION_LIST_H

#include <iostream>
#include "Notification.h"

class NotificationList {
    class Node {
    public:
        Notification* n;
        Node* next;

        Node(Notification* n, Node* next = nullptr) : n(n), next(next) {}
    };

    Node* head = nullptr;
    int count = 0;

    void clearAll() {
        while (head) {
            Node* old = head;
            head = head->next;
            delete old->n;   // briše i obaveštenje (zahtev zadatka)
            delete old;
        }
        count = 0;
    }

public:
    NotificationList() = default;
    ~NotificationList() { clearAll(); }

    NotificationList(const NotificationList&) = delete;
    NotificationList& operator=(const NotificationList&) = delete;

    // Dodavanje na PO?ETAK liste (spec)
    NotificationList& operator+=(const Notification& notif) {
        Notification* copy = notif.clone();           // lista poseduje kopiju
        head = new Node(copy, head);
        ++count;
        return *this;
    }

    // Ispis svih NEPRO?ITANIH u redosledu u listi
    NotificationList& operator()() {
        for (Node* cur = head; cur; cur = cur->next) {
            if (!cur->n->isRead()) {
                std::cout << *(cur->n) << "\n";
            }
        }
        return *this;
    }

    // Broj nepro?itanih
    int operator+() const {
        int unread = 0;
        for (Node* cur = head; cur; cur = cur->next)
            if (!cur->n->isRead()) ++unread;
        return unread;
    }

    // Ozna?i sve kao pro?itano
    void operator!() {
        for (Node* cur = head; cur; cur = cur->next)
            if (!cur->n->isRead()) cur->n->markRead();
    }

    // Obriši sve iz liste
    void operator~() { clearAll(); }

    // Vrati NEPRO?ITANO obaveštenje sa datim id-jem
    Notification* operator[](int id) {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->n->getId() == id && !cur->n->isRead()) return cur->n;
        return nullptr;
    }

    const Notification* operator[](int id) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->n->getId() == id && !cur->n->isRead()) return cur->n;
        return nullptr;
    }

    // Ispis cele liste (svako obaveštenje “u svom bloku”)
    friend std::ostream& operator<<(std::ostream& os, const NotificationList& list) {
        for (Node* cur = list.head; cur; cur = cur->next) {
            os << *(cur->n) << "\n\n";
        }
        return os;
    }
};

#endif
