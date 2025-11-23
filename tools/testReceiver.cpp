#include <atomic>
#include <csignal>
#include <iostream>

#include "../msg/itch.hpp"
#include "../pubsub/udp/subscriber.hpp"

// Global flag for signal handling
std::atomic<bool> running{true};

// Handle Ctrl+C (SIGINT)
void handleSigint(int) {
    running = false;
    std::cout << "\nStopping subscriber..." << std::endl;
}

void itch_message_parsing(const Msg& msg) {
    if (msg.msg()[0] == 'S') {
        ItchSystemEventMsg sysmsg(msg);
        sysmsg.load();
        sysmsg.show();
    }
}

int main() {
    std::signal(SIGINT, handleSigint);
    UDPSubscriber sub("127.0.0.1", 9999);

    sub.subscribe(itch_message_parsing);

    std::cout << "Listening on 127.0.0.1:9999 (Press Ctrl+C to exit)\n";

    // Keep running until Ctrl+C is pressed
    while (running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // Gracefully stop
    sub.stop();
}