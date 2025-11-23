#ifndef UDP_PUB_HPP
#define UDP_PUB_HPP

#include "../pubSubBase.hpp"

class UDPPublisher : public Publisher {
    int sockfd;
    sockaddr_in address{};

   public:
    UDPPublisher(std::string ip, int port) : Publisher(ip, port) {
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) {
            perror("socket");
        }

        address.sin_family = AF_INET;
        address.sin_port = htons(port);
        inet_pton(AF_INET, ip.c_str(), &address.sin_addr);
    };

    void publish(const Msg& msg) override {
        ssize_t sent = sendto(sockfd, msg.msg(), msg.size(), 0,
                              reinterpret_cast<sockaddr*>(&address), sizeof(address));

        if (sent < 0) {
            perror("sendto");
        }
        // else {
        //     std::cout << "Sent " << sent << " bytes\n";
        // }
    }

    ~UDPPublisher() { close(sockfd); }
};

#endif