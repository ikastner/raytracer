#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <stdexcept>
#include <string>
#include <thread>

#include "net/tcp_socket.h"

TEST_CASE("TcpServer and TcpSocket exchange framed messages over localhost", "[net]") {
    const net::TcpServer server = net::TcpServer::listenOn(0);
    REQUIRE(server.port() > 0);

    std::string serverReceived;
    std::thread serverThread([&]() {
        const net::TcpSocket client = server.acceptClient();
        serverReceived = client.receiveFrame();
        client.sendFrame(R"({"type":"welcome","id":"w-1"})");
    });

    const net::TcpSocket worker = net::TcpSocket::connectTo("127.0.0.1", server.port());
    worker.sendFrame(R"({"type":"hello","version":1,"group":"g1","login":"ikastner"})");
    const std::string reply = worker.receiveFrame();

    serverThread.join();

    REQUIRE(serverReceived == R"({"type":"hello","version":1,"group":"g1","login":"ikastner"})");
    REQUIRE(reply == R"({"type":"welcome","id":"w-1"})");
}

TEST_CASE("TcpSocket::setReadTimeout aborts receiveFrame when peer stays silent", "[net]") {
    const net::TcpServer server = net::TcpServer::listenOn(0);

    net::TcpSocket accepted;
    std::thread serverThread([&]() {
        accepted = server.acceptClient();
    });

    const net::TcpSocket worker = net::TcpSocket::connectTo("127.0.0.1", server.port());
    serverThread.join();

    accepted.setReadTimeout(std::chrono::milliseconds(50));
    REQUIRE_THROWS_AS(accepted.receiveFrame(), std::runtime_error);
}

TEST_CASE("TcpSocket::connectWithRetry connects once server becomes available", "[net]") {
    // Reserve a free port, release it briefly, then start listening after 30 ms.
    std::uint16_t port = 0;
    {
        const net::TcpServer probe = net::TcpServer::listenOn(0);
        port = probe.port();
    }

    std::thread delayedServer([port]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        const net::TcpServer server = net::TcpServer::listenOn(port);
        const net::TcpSocket client = server.acceptClient();
        client.sendFrame("ok");
    });

    const net::RetryPolicy policy{std::chrono::milliseconds(10), 20};
    const net::TcpSocket worker = net::TcpSocket::connectWithRetry("127.0.0.1", port, policy);
    REQUIRE(worker.receiveFrame() == "ok");

    delayedServer.join();
}

TEST_CASE("TcpSocket::connectWithRetry throws after maxAttempts when unreachable", "[net]") {
    std::uint16_t unusedPort = 0;
    {
        const net::TcpServer probe = net::TcpServer::listenOn(0);
        unusedPort = probe.port();
    }

    const net::RetryPolicy policy{std::chrono::milliseconds(5), 3};
    REQUIRE_THROWS_AS(net::TcpSocket::connectWithRetry("127.0.0.1", unusedPort, policy), std::runtime_error);
}
