#include "net/framing.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstddef>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

namespace net {

namespace {

void writeAll(int fd, const char* data, std::size_t size) {
#if !defined(MSG_NOSIGNAL) && defined(SO_NOSIGPIPE)
    const int noSigPipe = 1;
    ::setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &noSigPipe, sizeof(noSigPipe));
#endif
    constexpr int sendFlags =
#ifdef MSG_NOSIGNAL
        MSG_NOSIGNAL;
#else
        0;
#endif
    std::size_t written = 0;
    while (written < size) {
        const ssize_t n = ::send(fd, data + written, size - written, sendFlags);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            throw std::runtime_error("Failed to write frame to socket");
        }
        if (n == 0) {
            throw std::runtime_error("Socket closed while writing frame");
        }
        written += static_cast<std::size_t>(n);
    }
}

void readAll(int fd, char* data, std::size_t size) {
    std::size_t total = 0;
    while (total < size) {
        const ssize_t n = ::read(fd, data + total, size - total);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            throw std::runtime_error("Failed to read frame from socket");
        }
        if (n == 0) {
            throw std::runtime_error("Unexpected EOF while reading frame");
        }
        total += static_cast<std::size_t>(n);
    }
}

}  // namespace

void writeFrame(int fd, std::string_view payload) {
    if (payload.empty() || payload.size() > kMaxFrameSize) {
        throw std::invalid_argument("Frame payload size must be in [1, 64 MiB]");
    }
    const std::uint32_t netLen = htonl(static_cast<std::uint32_t>(payload.size()));
    writeAll(fd, reinterpret_cast<const char*>(&netLen), sizeof(netLen));
    writeAll(fd, payload.data(), payload.size());
}

std::string readFrame(int fd) {
    std::uint32_t netLen = 0;
    readAll(fd, reinterpret_cast<char*>(&netLen), sizeof(netLen));
    const std::uint32_t len = ntohl(netLen);
    if (len == 0 || len > kMaxFrameSize) {
        throw std::runtime_error("Invalid frame length");
    }
    std::string payload(len, '\0');
    readAll(fd, payload.data(), len);
    return payload;
}

}  // namespace net
