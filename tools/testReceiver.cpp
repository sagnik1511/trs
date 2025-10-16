#include <atomic>
#include <csignal>
#include <iostream>

#include "../msg/msgBase.hpp"
#include "../pubsub/udp/subscriber.hpp"

// Global flag for signal handling
std::atomic<bool> running{true};

// Handle Ctrl+C (SIGINT)
void handleSigint(int) {
    running = false;
    std::cout << "\nStopping subscriber..." << std::endl;
}

int main() {
    std::signal(SIGINT, handleSigint);
    UDPSubscriber sub("127.0.0.1", 9999);

    sub.subscribe(parseMsg);

    std::cout << "Listening on 127.0.0.1:9999 (Press Ctrl+C to exit)\n";

    // Keep running until Ctrl+C is pressed
    while (running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // Gracefully stop
    sub.stop();
}