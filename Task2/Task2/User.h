#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

class Notification;

class User {
private:
    std::string username;

    virtual void write(std::ostream& os) const;

public:
    explicit User(const std::string& username);

    User(const User&) = delete;
    User& operator=(const User&) = delete;

    const std::string& getUsername() const;

    void send(Notification& n, User& to) const;
    void receive(Notification& n) const;

    virtual void writeSpecific(std::ostream& os) const;

    friend std::ostream& operator<<(std::ostream& os, const User& u);
};

#endif
