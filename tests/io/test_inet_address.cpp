#include <netlark/io/InetAddress.h>

#include <catch2/catch_test_macros.hpp>

#include <arpa/inet.h>
#include <stdexcept>

TEST_CASE("InetAddress from port and loopback flag", "[inet]") {
    netlark::InetAddress any(8080, false);
    CHECK(any.port() == 8080);
    CHECK(any.toIp() == "0.0.0.0");
    CHECK(any.toIpPort() == "0.0.0.0:8080");
    CHECK(any.family() == AF_INET);

    netlark::InetAddress loopback(9000, true);
    CHECK(loopback.port() == 9000);
    CHECK(loopback.toIp() == "127.0.0.1");
    CHECK(loopback.toIpPort() == "127.0.0.1:9000");
}

TEST_CASE("InetAddress from an IPv4 string", "[inet]") {
    netlark::InetAddress addr("192.168.1.10", 12345);
    CHECK(addr.port() == 12345);
    CHECK(addr.toIp() == "192.168.1.10");
    CHECK(addr.toIpPort() == "192.168.1.10:12345");

    CHECK_THROWS_AS(netlark::InetAddress("not-an-ip", 80), std::invalid_argument);
    CHECK_THROWS_AS(netlark::InetAddress("999.1.1.1", 80), std::invalid_argument);
}

TEST_CASE("InetAddress from sockaddr_in", "[inet]") {
    sockaddr_in raw{};
    raw.sin_family = AF_INET;
    raw.sin_port = htons(4242);
    REQUIRE(::inet_pton(AF_INET, "10.0.0.7", &raw.sin_addr) == 1);

    netlark::InetAddress addr(raw);
    CHECK(addr.port() == 4242);
    CHECK(addr.toIp() == "10.0.0.7");
    CHECK(addr.getSockAddr() != nullptr);
}
