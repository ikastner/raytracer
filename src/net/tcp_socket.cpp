#include "net/tcp_socket.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <netdb.h>
#include <netinet/in.h>
#include <stdexcept>
#include <sys/socket.h>
#include <sys/time.h>
#include <thread>
#include <unistd.h>

#include "net/framing.h"

namespace net {

TcpSocket::TcpSocket(int fd) : fd_(fd) {}

TcpSocket::~TcpSocket() {
    close();
}

TcpSocket::TcpSocket(TcpSocket&& other) noexcept : fd_(other.fd_) {
    other.fd_ = -1;
}

TcpSocket& TcpSocket::operator=(TcpSocket&& other) noexcept {
    if (this != &other) {
        close();
        fd_ = other.fd_;
        other.fd_ = -1;
    }
    return *this;
}

int TcpSocket::fd() const {
    return fd_;
}

bool TcpSocket::isOpen() const {
    return fd_ >= 0;
}

void TcpSocket::close() {
    if (fd_ >= 0) {
        ::close(fd_);
        fd_ = -1;
    }
}

void TcpSocket::setReadTimeout(std::chrono::milliseconds timeout) const {
    if (fd_ < 0) {
        throw std::runtime_error("Cannot set read timeout on closed socket");
    }
    const auto secs = timeout.count() / 1000;
    const auto usecs = (timeout.count() % 1000) * 1000;
    timeval tv{};
    tv.tv_sec = static_cast<decltype(tv.tv_sec)>(secs);
    tv.tv_usec = static_cast<decltype(tv.tv_usec)>(usecs);
    if (::setsockopt(fd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) != 0) {
        throw std::runtime_error("Failed to set SO_RCVTIMEO");
    }
}

void TcpSocket::sendFrame(std::string_view payload) const {
    if (fd_ < 0) {
        throw std::runtime_error("Cannot send frame on closed socket");
    }
    writeFrame(fd_, payload);
}

std::string TcpSocket::receiveFrame() const {
    if (fd_ < 0) {
        throw std::runtime_error("Cannot receive frame on closed socket");
    }
    return readFrame(fd_);
}

TcpSocket TcpSocket::connectTo(const std::string& host, std::uint16_t port) {
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    addrinfo* result = nullptr;
    const std::string portStr = std::to_string(port);
    if (::getaddrinfo(host.c_str(), portStr.c_str(), &hints, &result) != 0 || result == nullptr) {
        throw std::runtime_error("Failed to resolve host: " + host);
    }

    int connectedFd = -1;
    for (addrinfo* rp = result; rp != nullptr; rp = rp->ai_next) {
        const int fd = ::socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (fd < 0) {
            continue;
        }
        if (::connect(fd, rp->ai_addr, rp->ai_addrlen) == 0) {
            connectedFd = fd;
            break;
        }
        ::close(fd);
    }
    ::freeaddrinfo(result);

    if (connectedFd < 0) {
        throw std::runtime_error("Failed to connect to " + host + ":" + portStr);
    }
    return TcpSocket(connectedFd);
}

TcpSocket TcpSocket::connectWithRetry(const std::string& host, std::uint16_t port, RetryPolicy policy) {
    unsigned int attempts = 0;
    while (true) {
        try {
            return connectTo(host, port);
        } catch (const std::runtime_error&) {
            ++attempts;
            if (policy.maxAttempts > 0 && attempts >= policy.maxAttempts) {
                throw;
            }
            std::this_thread::sleep_for(policy.delay);
        }
    }
}

TcpServer::TcpServer(int fd, std::uint16_t port) : fd_(fd), port_(port) {}

TcpServer::~TcpServer() {
    close();
}

TcpServer::TcpServer(TcpServer&& other) noexcept : fd_(other.fd_), port_(other.port_) {
    other.fd_ = -1;
    other.port_ = 0;
}

TcpServer& TcpServer::operator=(TcpServer&& other) noexcept {
    if (this != &other) {
        close();
        fd_ = other.fd_;
        port_ = other.port_;
        other.fd_ = -1;
        other.port_ = 0;
    }
    return *this;
}

std::uint16_t TcpServer::port() const {
    return port_;
}

void TcpServer::close() {
    if (fd_ >= 0) {
        ::close(fd_);
        fd_ = -1;
        port_ = 0;
    }
}

TcpSocket TcpServer::acceptClient() const {
    if (fd_ < 0) {
        throw std::runtime_error("Cannot accept on closed server");
    }
    while (true) {
        const int clientFd = ::accept(fd_, nullptr, nullptr);
        if (clientFd >= 0) {
            return TcpSocket(clientFd);
        }
        if (errno == EINTR) {
            continue;
        }
        throw std::runtime_error("Failed to accept client connection");
    }
}

TcpServer TcpServer::listenOn(std::uint16_t port, int backlog) {
    const int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        throw std::runtime_error("Failed to create listening socket");
    }

    const int opt = 1;
    if (::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) != 0) {
        ::close(fd);
        throw std::runtime_error("Failed to set SO_REUSEADDR");
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (::bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0) {
        ::close(fd);
        throw std::runtime_error("Failed to bind TCP server");
    }

    if (::listen(fd, backlog) != 0) {
        ::close(fd);
        throw std::runtime_error("Failed to listen on TCP server");
    }

    sockaddr_in boundAddr{};
    socklen_t boundLen = sizeof(boundAddr);
    if (::getsockname(fd, reinterpret_cast<sockaddr*>(&boundAddr), &boundLen) != 0) {
        ::close(fd);
        throw std::runtime_error("Failed to query bound TCP port");
    }

    return TcpServer(fd, ntohs(boundAddr.sin_port));
}

}  // namespace net
