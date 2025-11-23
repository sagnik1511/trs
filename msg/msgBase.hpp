#ifndef MSG_HPP
#define MSG_HPP

#include <iostream>
#include <string>

class Msg {
    std::string_view rawMsg;

   public:
    Msg(const std::string& msg) : rawMsg(msg) {}
    Msg(std::string&& msg) : rawMsg(std::move(msg)) {}
    Msg(std::string_view msg) : rawMsg(msg.data(), msg.size()) {}
    Msg(const Msg& msg) : rawMsg(msg.rawMsg) {}

    // explicit names: prefer data()/size() for binary buffers
    const char* data() const { return rawMsg.data(); }
    size_t size() const { return rawMsg.size(); }

    // convenience alias for older code:
    const char* msg() const { return data(); }
};

void parseMsg(const Msg& msg) { std::cout << "Message received : " << msg.msg() << "\n"; }

#endif