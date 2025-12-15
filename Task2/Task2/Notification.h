#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <ctime>
#include <iostream>
#include <string>

class User;

class Notification {
protected:
    static int nextId;

    int id;
    std::time_t createdAt;
    bool isReadFlag;
    const User* author;

    virtual void write(std::ostream& os) const;

public:
    explicit Notification(const User* u);
    Notification(const Notification& other);
    Notification& operator=(const Notification& other);
    virtual ~Notification();

    int getId() const;
    const User* getUser() const;
    bool isRead() const;

    void markRead();

    virtual void writeSpecific(std::ostream& os) const = 0;

    // Omogućava da lista "poseduje" kopiju (polimorfno)
    virtual Notification* clone() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Notification& n);
};

class Post : public Notification {
private:
    std::string text;

public:
    Post(const User* u, const std::string& text);
    void writeSpecific(std::ostream& os) const override;
    Notification* clone() const override;
};

#endif
