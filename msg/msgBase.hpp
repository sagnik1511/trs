#ifndef MSG_HPP
#define MSG_HPP

#include <iostream>
#include <string>

class Msg {
    std::string rawMsg;
    size_t len;

   public:
    Msg(std::string msg) : rawMsg(msg), len(msg.size()) {};
    Msg(std::string_view msg) : rawMsg(msg), len(msg.size()) {};
    const char* msg() const { return rawMsg.c_str(); }

    size_t size() const { return len; }
};

void parseMsg(const Msg& msg) { std::cout << "Message received : " << msg.msg() << "\n"; }

#endif