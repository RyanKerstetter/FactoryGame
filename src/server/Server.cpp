#include "ServerWorldManager.h"
#include "utils/JobQueue.h"
#include "utils/Serializer.h"

#include <algorithm>
#include <thread>
#include <vector>
#include <string>
#include <iostream>
#include <atomic>
#include <mutex>
#include <unordered_map>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <cerrno>

// Simple client information stored on the server
struct ClientInfo {
    int id = -1;
    int sockfd = -1;
    sockaddr_in addr{};
    std::string addrStr;
    // Additional per-client state can go here (buffers, lastActiveTime, etc.)
};

// Start a listening socket on the given port. Returns listening fd or -1 on error.
static int StartListening(uint16_t port, int backlog = 8) {
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        std::cerr << "socket() failed: " << strerror(errno) << "\n";
        return -1;
    }

    int opt = 1;
    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        std::cerr << "setsockopt(SO_REUSEADDR) failed: " << strerror(errno) << "\n";
        close(listenfd);
        return -1;
    }

    sockaddr_in srvAddr{};
    srvAddr.sin_family = AF_INET;
    srvAddr.sin_addr.s_addr = INADDR_ANY;
    srvAddr.sin_port = htons(port);

    if (bind(listenfd, reinterpret_cast<sockaddr*>(&srvAddr), sizeof(srvAddr)) < 0) {
        std::cerr << "bind() failed: " << strerror(errno) << "\n";
        close(listenfd);
        return -1;
    }

    if (listen(listenfd, backlog) < 0) {
        std::cerr << "listen() failed: " << strerror(errno) << "\n";
        close(listenfd);
        return -1;
    }

    return listenfd;
}

int main(int argc, char** argv){
    // Default port
    uint16_t port = 4000;

    // Simple command-line parsing: --port <port> or -p <port>
    for (int i = 1; i < argc; ++i) {
        std::string s = argv[i];
        if ((s == "--port" || s == "-p") && i + 1 < argc) {
            int p = atoi(argv[i+1]);
            if (p > 0 && p <= 65535) port = static_cast<uint16_t>(p);
            ++i; // consume value
        } else if ((s.rfind("--port=", 0) == 0)) {
            int p = atoi(s.c_str() + 7);
            if (p > 0 && p <= 65535) port = static_cast<uint16_t>(p);
        }
    }

    std::cout << "Starting server on port " << port << "\n";

    int threads = std::max((int)std::thread::hardware_concurrency() - 2, 1);
    JobQueue jobQueue = JobQueue(static_cast<int>(threads));

    std::vector<char> eventBuffer;
    eventBuffer.resize(8192);

    BufferSerializer eventSerializer = BufferSerializer(eventBuffer);

    int listenfd = StartListening(port);
    if (listenfd < 0) return 1;

    std::atomic<bool> running{true};
    std::mutex clientsMutex;
    std::unordered_map<int, ClientInfo> clients; // keyed by client id
    std::atomic<int> nextClientId{1};

    // Acceptor thread: accepts incoming connections and stores client info.
    std::thread acceptor([&]() {
        while (running) {
            sockaddr_in cliAddr{};
            socklen_t cliLen = sizeof(cliAddr);
            int clientfd = accept(listenfd, reinterpret_cast<sockaddr*>(&cliAddr), &cliLen);
            if (clientfd < 0) {
                if (errno == EINTR) continue;
                std::cerr << "accept() failed: " << strerror(errno) << "\n";
                // small sleep to avoid busy loop on persistent errors
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }

            ClientInfo info;
            info.id = nextClientId.fetch_add(1);
            info.sockfd = clientfd;
            info.addr = cliAddr;
            char ipbuf[INET_ADDRSTRLEN] = {0};
            inet_ntop(AF_INET, &cliAddr.sin_addr, ipbuf, sizeof(ipbuf));
            info.addrStr = std::string(ipbuf) + ":" + std::to_string(ntohs(cliAddr.sin_port));

            {
                std::lock_guard<std::mutex> lk(clientsMutex);
                clients.emplace(info.id, info);
            }

            std::cout << "Client connected: id=" << info.id << " addr=" << info.addrStr << " fd=" << info.sockfd << "\n";
            // In a real server we'd create a per-client read loop or hand the fd to a worker
        }
    });

    // Main server loop (placeholder). In a real server you'd process events,
    // run world ticks, and read from client sockets.
    while (running) {
        // For now, sleep and keep server alive. Provide a clean shutdown on EOF from stdin.
        if (std::cin.good()) {
            // non-blocking check for 'quit' input could be added; here we simply
            // sleep until killed.
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    // Shutdown
    running = false;
    close(listenfd);
    if (acceptor.joinable()) acceptor.join();

    // Close client sockets
    {
        std::lock_guard<std::mutex> lk(clientsMutex);
        for (auto &p : clients) {
            close(p.second.sockfd);
        }
        clients.clear();
    }

    return 0;
}