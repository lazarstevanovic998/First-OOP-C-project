#include "Notification.h"
#include "User.h"

int Notification::nextId = 1; // pozitivan ID

Notification::Notification(const User* u)
    : id(nextId++), createdAt(std::time(nullptr)), isReadFlag(false), author(u) {}

Notification::Notification(const Notification& other)
    : id(nextId++), createdAt(std::time(nullptr)), isReadFlag(other.isReadFlag), author(other.author) {}

Notification& Notification::operator=(const Notification& other) {
    // id ostaje jedinstven za ovaj objekat
    createdAt = std::time(nullptr);
    isReadFlag = other.isReadFlag;
    author = other.author;
    return *this;
}

Notification::~Notification() = default;

int Notification::getId() const { return id; }
const User* Notification::getUser() const { return author; }
bool Notification::isRead() const { return isReadFlag; }

void Notification::markRead() { isReadFlag = true; }

void Notification::write(std::ostream& os) const {
    std::tm tmLocal{};
#ifdef _MSC_VER
    localtime_s(&tmLocal, &createdAt);   // Visual Studio safe
#else
    std::tm* tmp = std::localtime(&createdAt);
    if (tmp) tmLocal = *tmp;
#endif

    os << id << "|" << author->getUsername()
        << "-" << tmLocal.tm_hour << ":" << tmLocal.tm_min << ":" << tmLocal.tm_sec
        << "\n";                 // specifični deo u NOVOM REDU
    writeSpecific(os);
}

std::ostream& operator<<(std::ostream& os, const Notification& n) {
    n.write(os);
    return os;
}

// ---- Post ----
Post::Post(const User* u, const std::string& text)
    : Notification(u), text(text) {}

void Post::writeSpecific(std::ostream& os) const {
    os << text;
}

Notification* Post::clone() const {
    return new Post(*this);
}


User::User(const std::string& username) : username(username) {}

const std::string& User::getUsername() const { return username; }

void User::send(Notification& n, User& to) const {
    to.receive(n);
}

void User::receive(Notification& n) const {
    std::cout << n << "\n\n";
    n.markRead();
}

void User::write(std::ostream& os) const {
    os << username << " ";
    writeSpecific(os);
}

void User::writeSpecific(std::ostream& os) const {
    os << "SPECIFIC";
}

std::ostream& operator<<(std::ostream& os, const User& u) {
    u.write(os);
    return os;
}