#include <netlark/io/Buffer.h>

#include <catch2/catch_test_macros.hpp>

#include <cerrno>
#include <string>
#include <system_error>
#include <sys/socket.h>
#include <unistd.h>

namespace {

struct SocketPair {
    int fds[2] = {-1, -1};

    SocketPair() {
        if (::socketpair(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0, fds) != 0) {
            throw std::system_error(errno, std::generic_category(), "socketpair");
        }
    }

    ~SocketPair() {
        if (fds[0] >= 0) {
            ::close(fds[0]);
        }
        if (fds[1] >= 0) {
            ::close(fds[1]);
        }
    }

    SocketPair(const SocketPair&) = delete;
    SocketPair& operator=(const SocketPair&) = delete;
};

}  // namespace

TEST_CASE("Buffer starts empty", "[buffer]") {
    netlark::Buffer buf;
    CHECK(buf.readableBytes() == 0);
    CHECK(buf.writableBytes() >= netlark::Buffer::kInitialSize);
    CHECK(buf.prependableBytes() == 0);
}

TEST_CASE("Buffer appends and retrieves", "[buffer]") {
    netlark::Buffer buf;
    buf.append("hello");
    CHECK(buf.readableBytes() == 5);
    CHECK(std::string(buf.peek(), buf.readableBytes()) == "hello");

    buf.retrieve(2);
    CHECK(buf.readableBytes() == 3);
    CHECK(std::string(buf.peek(), buf.readableBytes()) == "llo");
    CHECK(buf.prependableBytes() == 2);

    buf.append(std::string(" world"));
    CHECK(std::string(buf.peek(), buf.readableBytes()) == "llo world");

    CHECK(buf.retrieveAllAsString() == "llo world");
    CHECK(buf.readableBytes() == 0);
    CHECK(buf.prependableBytes() == 0);
}

TEST_CASE("Buffer retrieve clamps to readable bytes", "[buffer]") {
    netlark::Buffer buf;
    buf.append("abc");
    buf.retrieve(100);
    CHECK(buf.readableBytes() == 0);
    CHECK(buf.retrieveAsString(10).empty());
}

TEST_CASE("Buffer grows and compacts", "[buffer]") {
    netlark::Buffer buf(8);

    const std::string a(2000, 'a');
    buf.append(a);
    buf.retrieve(1500);

    REQUIRE(buf.readableBytes() == 500);
    REQUIRE(buf.prependableBytes() == 1500);
    REQUIRE(buf.writableBytes() == 0);

    const std::string b(1000, 'b');
    buf.append(b);

    CHECK(buf.prependableBytes() == 0);
    CHECK(buf.readableBytes() == 1500);
    CHECK(buf.retrieveAllAsString() == std::string(500, 'a') + b);
}

TEST_CASE("Buffer::readFd reads a partial chunk and an oversized chunk", "[buffer]") {
    SocketPair pair;

    netlark::Buffer buf(8);

    REQUIRE(::send(pair.fds[1], "ab", 2, 0) == 2);
    int savedErrno = 0;
    CHECK(buf.readFd(pair.fds[0], &savedErrno) == 2);
    CHECK(std::string(buf.peek(), buf.readableBytes()) == "ab");

    const std::string payload = "0123456789abcdefghij";
    REQUIRE(::send(pair.fds[1], payload.data(), payload.size(), 0) ==
            static_cast<ssize_t>(payload.size()));

    CHECK(buf.readFd(pair.fds[0], &savedErrno) == static_cast<ssize_t>(payload.size()));
    CHECK(buf.retrieveAllAsString() == "ab" + payload);
}

TEST_CASE("Buffer::readFd reports EAGAIN", "[buffer]") {
    SocketPair pair;
    netlark::Buffer buf;

    int savedErrno = 0;
    const ssize_t n = buf.readFd(pair.fds[0], &savedErrno);
    CHECK(n == -1);
    CHECK(savedErrno == EAGAIN);
    CHECK(buf.readableBytes() == 0);
}
