// g++ --std=c++17 tools/itchRawDataRelay.cpp -o itchrawrelay -lz
#include <zlib.h>

#include <map>
#include <string_view>

#include "../msg/itch.hpp"
#include "../pubsub/udp/publisher.hpp"

const u_int BUFF_SIZE = 1024 * 1024;

int main(int argc, char* argv[]) {
    // Args
    // RawFile
    // IP
    // Port
    if (argc < 4) return -1;
    std::string rawFilePath = argv[1];
    std::string ip = argv[2];
    u_int port = std::stoi(argv[3]);

    gzFile file = gzopen(rawFilePath.c_str(), "rb");
    if (!file) {
        std::cerr << "Raw File not found at - " << rawFilePath << '\n';
    } else {
        // Initialize UDP Publisher
        UDPPublisher pub(ip, port);

        char buffer[BUFF_SIZE];
        int residualSz = 0;
        int bytesRead = 0;
        int totalBytesRead = 0;
        int bytesLeft = 0;
        int pos = 0;
        std::map<char, int> msgCount;
        int totalMsgCount = 0;

        while ((bytesRead = gzread(file, buffer + residualSz, BUFF_SIZE - residualSz)) > 0) {
            bytesLeft = bytesRead + residualSz;
            pos = 0;
            residualSz = 0;
            while (pos < bytesLeft) {
                char msgType = buffer[pos];
                int msgLen = itchMsgLen[msgType];
                if (msgLen == 0) {
                    msgLen = 1;
                }
                if ((pos + msgLen) > bytesLeft) break;
                if (msgLen > 1) {
                    std::string_view rawMsg(buffer + pos, msgLen);
                    Msg msg(rawMsg);

                    if (msg.msg()[0] == 'S') {
                        std::cout << "System Message at " << totalMsgCount << "th msg" << "\n";
                        pub.publish(msg);
                    }
                    totalMsgCount++;
                    if (totalMsgCount % 10000000 == 0) {
                        std::cout << "Total Messages Sent: " << totalMsgCount << "\n";
                    }
                    msgCount[msgType]++;
                }

                pos += msgLen;
            }
            residualSz = bytesLeft - pos;
            if (residualSz > 0) std::memmove(buffer, buffer + pos, residualSz);
            totalBytesRead += bytesLeft - residualSz;
        }

        gzclose(file);

        std::cout << "Total Bytes Read: " << totalBytesRead << "\n";
        std::cout << "Total Messages Sent: " << totalMsgCount << "\n";

        for (auto it : msgCount) {
            std::cout << it.first << "  : " << it.second << "\n";
        }

        return 0;
    }
}