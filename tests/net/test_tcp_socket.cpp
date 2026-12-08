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
