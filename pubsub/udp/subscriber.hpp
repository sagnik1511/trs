#ifndef UDP_SUB_HPP
#define UDP_SUB_HPP

#include <thread>

#include "../../msg/msgBase.hpp"
#include "../pubSubBase.hpp"

class UDPSubscriber : public Subscriber {
    int sockfd;
    sockaddr_in addr{};
    std::atomic<bool> running{false};
    std::thread recvThread;
    size_t buffSz;

   public:
    UDPSubscriber(std::string ip, int port, size_t buffSize = 2048)
        : Subscriber(ip, port), buffSz(buffSize) {
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd < 0) {
            perror("socket");
            return;
        }

        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);

        if (inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0) {
            perror("inet_pton");
            close(sockfd);
            sockfd = -1;
            return;
        }

        if (bind(sockfd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
            perror("bind");
            close(sockfd);
            sockfd = -1;
        }
    }

    void subscribe(std::function<void(const Msg&)> onMsg) {
        if (sockfd < 0) return;

        running = true;
        recvThread = std::thread([this, onMsg]() {
            std::vector<char> buffer(buffSz);
            sockaddr_in sender{};
            socklen_t senderLen = sizeof(sender);

            while (running) {
                ssize_t bytes = recvfrom(sockfd, buffer.data(), buffer.size(), 0,
                                         reinterpret_cast<sockaddr*>(&sender), &senderLen);
                if (bytes > 0) {
                    std::string strMsg(buffer.data(), bytes);
                    Msg msg(strMsg);
                    onMsg(msg);
                } else if (bytes < 0 && running) {
                    perror("recvfrom");
                }
            }
        });
    }

    void stop() {
        running = false;
        if (sockfd >= 0) {
            shutdown(sockfd, SHUT_RDWR);
            close(sockfd);
        }
        if (recvThread.joinable()) recvThread.join();
    }

    ~UDPSubscriber() { stop(); }
};

#endif