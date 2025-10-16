#ifndef PUBSUBBASE_HPP
#define PUBSUBBASE_HPP

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

#include "../msg/msgBase.hpp"

class Publisher {
    std::string ip;
    int port;

   public:
    Publisher(std::string ip, int port) : ip(ip), port(port) {};

    virtual void publish(const Msg &msg) = 0;
};

class Subscriber {
    std::string ip;
    int port;

   public:
    Subscriber(std::string ip, int port) : ip(ip), port(port) {};
};

#endif