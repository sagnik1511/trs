#include <iostream>

#include "../msg/msgBase.hpp"
#include "../pubsub/udp/publisher.hpp"

int main() {
    UDPPublisher pub("127.0.0.1", 9999);

    int iter = 2;
    std::string msg;
    while (iter--) {
        std::cout << "Type input msg: ";
        std::cin >> msg;
        Msg m(msg);
        pub.publish(m);
    }

    return 0;
}