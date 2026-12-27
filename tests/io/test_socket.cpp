#include <netlark/io/InetAddress.h>
#include <netlark/io/Socket.h>
#include <netlark/io/SocketOps.h>

#include <catch2/catch_test_macros.hpp>

#include <cerrno>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <string>
#include <sys/socket.h>
#include <utility>
#include <unistd.h>

namespace {

int connectTo(const netlark::InetAddress& addr) {
    const int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        return -1;
    }
    if (::connect(fd, reinterpret_cast<const sockaddr*>(addr.getSockAddr()),
                  sizeof(sockaddr_in)) < 0) {
        ::close(fd);
        return -1;
    }
    return fd;
}

}  // namespace

TEST_CASE("createNonblocking sets O_NONBLOCK and FD_CLOEXEC", "[socket]") {
    netlark::Socket sock(netlark::sockets::createNonblocking(AF_INET));
    REQUIRE(sock.valid());

    const int flags = ::fcntl(sock.fd(), F_GETFL, 0);
    REQUIRE(flags >= 0);
    CHECK((flags & O_NONBLOCK) != 0);

    const int fdFlags = ::fcntl(sock.fd(), F_GETFD, 0);
    REQUIRE(fdFlags >= 0);
    CHECK((fdFlags & FD_CLOEXEC) != 0);
}

TEST_CASE("Socket::setReuseAddr sets SO_REUSEADDR", "[socket]") {
    netlark::Socket sock(netlark::sockets::createNonblocking(AF_INET));
    sock.setReuseAddr(true);

    int value = 0;
    socklen_t len = sizeof(value);
    REQUIRE(::getsockopt(sock.fd(), SOL_SOCKET, SO_REUSEADDR, &value, &len) == 0);
    CHECK(value != 0);
}

TEST_CASE("Socket accepts a non-blocking connection", "[socket]") {
    netlark::Socket listener(netlark::sockets::createNonblocking(AF_INET));
    listener.setReuseAddr(true);
    listener.bindAddress(netlark::InetAddress(0, true));
    listener.listen();

    const netlark::InetAddress bound = listener.localAddress();
    REQUIRE(bound.port() > 0);
    CHECK(bound.toIp() == "127.0.0.1");

    const int client = connectTo(bound);
    REQUIRE(client >= 0);

    pollfd listenPoll{listener.fd(), POLLIN, 0};
    REQUIRE(::poll(&listenPoll, 1, 2000) > 0);

    netlark::InetAddress peer;
    const int connfd = netlark::sockets::accept(listener.fd(), &peer);
    REQUIRE(connfd >= 0);
    netlark::Socket conn(connfd);

    CHECK(peer.toIp() == "127.0.0.1");
    CHECK(peer.port() > 0);

    const int flags = ::fcntl(conn.fd(), F_GETFL, 0);
    REQUIRE(flags >= 0);
    CHECK((flags & O_NONBLOCK) != 0);
    const int fdFlags = ::fcntl(conn.fd(), F_GETFD, 0);
    REQUIRE(fdFlags >= 0);
    CHECK((fdFlags & FD_CLOEXEC) != 0);

    conn.setTcpNoDelay(true);
    int nodelay = 0;
    socklen_t nodelayLen = sizeof(nodelay);
    REQUIRE(::getsockopt(conn.fd(), IPPROTO_TCP, TCP_NODELAY, &nodelay, &nodelayLen) == 0);
    CHECK(nodelay == 1);

    const char message[] = "ping";
    REQUIRE(::send(client, message, 4, 0) == 4);

    pollfd connPoll{conn.fd(), POLLIN, 0};
    REQUIRE(::poll(&connPoll, 1, 2000) > 0);

    char buf[8] = {};
    ssize_t n = 0;
    do {
        n = ::recv(conn.fd(), buf, sizeof(buf), 0);
    } while (n < 0 && errno == EINTR);
    REQUIRE(n == 4);
    CHECK(std::string(buf, 4) == "ping");

    CHECK(conn.peerAddress().toIp() == "127.0.0.1");
    CHECK(conn.localAddress().port() == bound.port());

    conn.shutdownWrite();
    n = ::recv(client, buf, sizeof(buf), 0);
    CHECK(n == 0);

    ::close(client);
}

TEST_CASE("Socket move and close semantics", "[socket]") {
    int fds[2] = {-1, -1};
    REQUIRE(::socketpair(AF_UNIX, SOCK_STREAM, 0, fds) == 0);
    const int first = fds[0];
    const int second = fds[1];

    {
        netlark::Socket a(first);
        CHECK(a.fd() == first);

        netlark::Socket b(std::move(a));
        CHECK(a.fd() == -1);
        CHECK(!a.valid());
        CHECK(b.fd() == first);

        netlark::Socket c(second);
        c = std::move(b);
        CHECK(b.fd() == -1);
        CHECK(c.fd() == first);

        errno = 0;
        CHECK(::fcntl(second, F_GETFD) == -1);
        CHECK(errno == EBADF);
    }

    errno = 0;
    CHECK(::fcntl(first, F_GETFD) == -1);
    CHECK(errno == EBADF);
}
