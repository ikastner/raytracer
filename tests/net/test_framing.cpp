#include <catch2/catch_test_macros.hpp>

#include <arpa/inet.h>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

#include "net/framing.h"

namespace {

struct SocketPair {
    int fds[2] = {-1, -1};

    SocketPair() {
        REQUIRE(::socketpair(AF_UNIX, SOCK_STREAM, 0, fds) == 0);
    }

    ~SocketPair() {
        if (fds[0] >= 0) {
            ::close(fds[0]);
        }
        if (fds[1] >= 0) {
            ::close(fds[1]);
        }
    }

    void closeWriter() {
        if (fds[0] >= 0) {
            ::close(fds[0]);
            fds[0] = -1;
        }
    }
};

}  // namespace

TEST_CASE("net::writeFrame and net::readFrame round-trip UTF-8 JSON payloads", "[net]") {
    SocketPair sp;
    const std::string msg1 = R"({"type":"hello","version":1,"group":"team","login":"ikastner"})";
    const std::string msg2 = R"({"type":"welcome","id":"conn-42"})";

    net::writeFrame(sp.fds[0], msg1);
    net::writeFrame(sp.fds[0], msg2);

    REQUIRE(net::readFrame(sp.fds[1]) == msg1);
    REQUIRE(net::readFrame(sp.fds[1]) == msg2);
}

TEST_CASE("net::writeFrame rejects empty or oversized payloads", "[net]") {
    SocketPair sp;
    REQUIRE_THROWS_AS(net::writeFrame(sp.fds[0], ""), std::invalid_argument);

    const std::string tooBig(net::kMaxFrameSize + 1, 'a');
    REQUIRE_THROWS_AS(net::writeFrame(sp.fds[0], tooBig), std::invalid_argument);
}

TEST_CASE("net::readFrame rejects zero or oversized frame lengths", "[net]") {
    {
        SocketPair sp;
        const std::uint32_t zeroLen = htonl(0);
        REQUIRE(::write(sp.fds[0], &zeroLen, sizeof(zeroLen)) == static_cast<ssize_t>(sizeof(zeroLen)));
        REQUIRE_THROWS_AS(net::readFrame(sp.fds[1]), std::runtime_error);
    }
    {
        SocketPair sp;
        const std::uint32_t hugeLen = htonl(net::kMaxFrameSize + 1);
        REQUIRE(::write(sp.fds[0], &hugeLen, sizeof(hugeLen)) == static_cast<ssize_t>(sizeof(hugeLen)));
        REQUIRE_THROWS_AS(net::readFrame(sp.fds[1]), std::runtime_error);
    }
}

TEST_CASE("net::readFrame throws on premature EOF", "[net]") {
    SocketPair sp;
    const std::uint32_t len = htonl(10);
    REQUIRE(::write(sp.fds[0], &len, sizeof(len)) == static_cast<ssize_t>(sizeof(len)));
    REQUIRE(::write(sp.fds[0], "abc", 3) == 3);
    sp.closeWriter();

    REQUIRE_THROWS_AS(net::readFrame(sp.fds[1]), std::runtime_error);
}

TEST_CASE("net::writeFrame throws instead of raising SIGPIPE when peer is closed", "[net]") {
    SocketPair sp;
    ::close(sp.fds[1]);
    sp.fds[1] = -1;

    REQUIRE_THROWS_AS(net::writeFrame(sp.fds[0], R"({"type":"hello"})"), std::runtime_error);
}
