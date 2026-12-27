#pragma once

#include <netlark/io/InetAddress.h>
#include <netlark/base/Noncopyable.h>

namespace netlark
{

    // RAII wrapper around a socket file descriptor. Non-copyable, movable.
    class Socket : public Noncopyable
    {
    public:
        explicit Socket(int sockfd) noexcept : sockfd_(sockfd) {}
        ~Socket();

        Socket(Socket &&other) noexcept;
        Socket &operator=(Socket &&other) noexcept;

        int fd() const noexcept { return sockfd_; }
        bool valid() const noexcept { return sockfd_ >= 0; }

        void bindAddress(const InetAddress &addr);
        void listen();
        void shutdownWrite();
        void setReuseAddr(bool on);
        void setTcpNoDelay(bool on);

        InetAddress localAddress() const;
        InetAddress peerAddress() const;

    private:
        int sockfd_;
    };

} // namespace netlark
