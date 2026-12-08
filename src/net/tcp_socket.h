#pragma once

#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>

namespace net {

struct RetryPolicy {
    std::chrono::milliseconds delay = std::chrono::seconds(1);
    unsigned int maxAttempts = 0;  // 0 = retry indefinitely
};

class TcpSocket {
private:
    int fd_ = -1;

public:
    TcpSocket() = default;
    explicit TcpSocket(int fd);
    ~TcpSocket();

    TcpSocket(const TcpSocket&) = delete;
    TcpSocket& operator=(const TcpSocket&) = delete;

    TcpSocket(TcpSocket&& other) noexcept;
    TcpSocket& operator=(TcpSocket&& other) noexcept;

    [[nodiscard]] int fd() const;
    [[nodiscard]] bool isOpen() const;
    void close();

    void setReadTimeout(std::chrono::milliseconds timeout) const;
    void sendFrame(std::string_view payload) const;
    [[nodiscard]] std::string receiveFrame() const;

    [[nodiscard]] static TcpSocket connectTo(const std::string& host, std::uint16_t port);
    [[nodiscard]] static TcpSocket connectWithRetry(
        const std::string& host,
        std::uint16_t port,
        RetryPolicy policy = {}
    );
};

class TcpServer {
private:
    int fd_ = -1;
    std::uint16_t port_ = 0;

    TcpServer(int fd, std::uint16_t port);

public:
    TcpServer() = default;
    ~TcpServer();

    TcpServer(const TcpServer&) = delete;
    TcpServer& operator=(const TcpServer&) = delete;

    TcpServer(TcpServer&& other) noexcept;
    TcpServer& operator=(TcpServer&& other) noexcept;

    [[nodiscard]] std::uint16_t port() const;
    [[nodiscard]] TcpSocket acceptClient() const;
    void close();

    [[nodiscard]] static TcpServer listenOn(std::uint16_t port, int backlog = 16);
};

}  // namespace net
