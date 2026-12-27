#pragma once

#include <netlark/io/InetAddress.h>

namespace netlark
{
    namespace sockets
    {

        // Creates a non-blocking TCP socket with SOCK_CLOEXEC set.
        // Throws std::system_error on failure.
        int createNonblocking(sa_family_t family);

        void bind(int sockfd, const InetAddress &addr);
        void listen(int sockfd);

        // Returns the accepted non-blocking fd, or -1 with errno set on failure
        // (for example EAGAIN or EINTR). On success, *peerAddr is filled when non-null.
        int accept(int sockfd, InetAddress *peerAddr);

        void close(int sockfd) noexcept;
        void shutdownWrite(int sockfd);

        void setReuseAddr(int sockfd, bool on);
        void setTcpNoDelay(int sockfd, bool on);

        InetAddress getLocalAddr(int sockfd);
        InetAddress getPeerAddr(int sockfd);

    } // namespace sockets
} // namespace netlark
