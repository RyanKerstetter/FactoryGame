#include "client/ClientWorldManager.h"


#include <iostream>
#include <string>
#include <cstring>
#include <thread>
#include <chrono>

#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <netinet/in.h>

static bool ConnectToServer(const std::string &host, uint16_t port, int &outSockfd) {
	outSockfd = -1;
	addrinfo hints{};
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;

	std::string portStr = std::to_string(port);
	addrinfo *res = nullptr;
	int rc = getaddrinfo(host.c_str(), portStr.c_str(), &hints, &res);
	if (rc != 0) {
		std::cerr << "getaddrinfo(" << host << "," << port << ") failed: " << gai_strerror(rc) << "\n";
		return false;
	}

	for (addrinfo *ai = res; ai != nullptr; ai = ai->ai_next) {
		int fd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
		if (fd < 0) continue;

		if (connect(fd, ai->ai_addr, ai->ai_addrlen) == 0) {
			outSockfd = fd;
			freeaddrinfo(res);
			return true;
		}

		close(fd);
	}

	freeaddrinfo(res);
	return false;
}

// Send a length-prefixed string (uint32_t length, then bytes)
static bool SendStringMessage(int sockfd, const std::string &s) {
	uint32_t len = static_cast<uint32_t>(s.size());
	uint32_t netlen = htonl(len);
	ssize_t w = send(sockfd, &netlen, sizeof(netlen), 0);
	if (w != sizeof(netlen)) return false;
	if (len == 0) return true;
	ssize_t sent = 0;
	const char *ptr = s.data();
	while (sent < static_cast<ssize_t>(len)) {
		ssize_t n = send(sockfd, ptr + sent, static_cast<size_t>(len) - sent, 0);
		if (n <= 0) return false;
		sent += n;
	}
	return true;
}

int main(int argc, char **argv) {
	std::string host = "127.0.0.1";
	uint16_t port = 4000;
	std::string name = "client";

	for (int i = 1; i < argc; ++i) {
		std::string a = argv[i];
		if ((a == "--host" || a == "-h") && i + 1 < argc) { host = argv[++i]; }
		else if ((a == "--port" || a == "-p") && i + 1 < argc) { port = static_cast<uint16_t>(atoi(argv[++i])); }
		else if ((a == "--name" || a == "-n") && i + 1 < argc) { name = argv[++i]; }
		else if (a.rfind("--host=", 0) == 0) host = a.substr(7);
		else if (a.rfind("--port=", 0) == 0) port = static_cast<uint16_t>(atoi(a.c_str() + 7));
		else if (a.rfind("--name=", 0) == 0) name = a.substr(7);
	}

	std::cout << "Connecting to " << host << ":" << port << " as '" << name << "'...\n";

	int sockfd = -1;
	if (!ConnectToServer(host, port, sockfd)) {
		std::cerr << "Failed to connect to server\n";
		return 1;
	}

	std::cout << "Connected (fd=" << sockfd << ")\n";

	// send a simple registration message with the name
	if (!SendStringMessage(sockfd, name)) {
		std::cerr << "Failed to send name to server\n";
		close(sockfd);
		return 1;
	}

	std::cout << "Sent name to server. Press Enter to quit.\n";
	// Keep running until user hits Enter; in a real client you'd run a read loop
	std::string line;
	std::getline(std::cin, line);

	close(sockfd);
	std::cout << "Disconnected\n";
	return 0;
}