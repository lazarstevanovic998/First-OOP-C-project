#include <iostream>
#include "User.h"
#include "Notification.h"
#include "NotificationList.h"

int main() {
    User pera("pera");
    Post p(&pera, "some text");

    User mika("mika");
    pera.send(p, mika);

    std::cout << "--\n";

    NotificationList list;
    list += p;

    std::cout << "Unread: " << +list << "\n";
    std::cout << "--\n";

    list();     // print unread
    !list;      // mark all read

    std::cout << list;
    return 0;
}
