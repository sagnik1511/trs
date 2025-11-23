#ifndef ITCH_MSG_HPP
#define ITCH_MSG_HPP

#include "msgBase.hpp"
#include "parser.hpp"

inline const std::array<size_t, 256> itchMsgLen = []() {
    std::array<size_t, 256> arr{};  // all zeros
    arr['S'] = 12;                  // System Event Message
    arr['R'] = 39;                  // Stock Directory Message
    arr['H'] = 25;                  // Stock Trading Action
    arr['Y'] = 20;                  // Reg SHO Short Sale Price Test RestrictedIndicator Message
    arr['L'] = 26;                  // Market Participant Position Message
    arr['V'] = 35;                  // MWCB Decline Level Message
    arr['W'] = 12;                  // MWCB Status Message
    arr['K'] = 28;                  // Quoting Period Update
    arr['J'] = 35;                  // Limit Up – Limit Down (LULD) Auction Collar Message
    arr['h'] = 21;                  // Operational Halt Message
    arr['A'] = 36;                  // Order Message (Add)
    arr['F'] = 40;                  // Order Message (Add with mpid)
    arr['E'] = 31;                  // Order Message (Execution)
    arr['C'] = 36;                  // Order Message (Execution with updated price)
    arr['X'] = 23;                  // Order Message (Cancel)
    arr['D'] = 19;                  // Order Message (Delete)
    arr['U'] = 35;                  // Order Message (Replace)
    arr['P'] = 44;                  // Trade Message (Non-Cross)
    arr['Q'] = 40;                  // Trade Message (Cross)
    arr['B'] = 19;                  // Trade Message (Broken)
    arr['I'] = 50;                  // Net Order Imbalance Indicator (NOII) Message
    arr['O'] = 48;                  // Direct Listing with Capital Raise Price Discovery Message
    arr['N'] = 20;                  // Retail Price Improvement Indicator(RPII)
    return arr;
}();

class ItchMsg : public Msg {
    char msgType;

   public:
    ItchMsg(std::string msg) : Msg(msg) { msgType = msg[0]; }
    ItchMsg(std::string_view msg) : Msg(msg) { msgType = msg[0]; }
    ItchMsg(const Msg& msg) : Msg(msg) { msgType = msg.msg()[0]; }

    bool isValid() { return itchMsgLen[msgType] > 0; }

    virtual void load() {};
    virtual void show() {};

    char getMsgType() const { return msgType; }
};

class ItchSystemEventMsg : public ItchMsg {
   public:
    char mType;
    uint16_t locate;
    uint16_t trackingNumber;
    uint64_t ts;
    char eventType;
    using ItchMsg::ItchMsg;
    void load() override {
        const char* data = this->msg();
        trackingNumber = parseBigEndian(data + 3, 2);
        ts = parseBigEndian(data + 5, 6);
        std::memcpy(&eventType, data + 11, 1);
    }

    void show() override {
        std::cout << "[TIMESTAMP=" << ts << "] " << "eventCode=" << eventType << "\n";
    }
};

#endif