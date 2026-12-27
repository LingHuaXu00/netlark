#include <netlark/io/Socket.h>

#include <netlark/io/SocketOps.h>

#include <utility>

namespace netlark
{

    Socket::~Socket()
    {
        sockets::close(sockfd_);
    }

    Socket::Socket(Socket &&other) noexcept : sockfd_(other.sockfd_)
    {
        other.sockfd_ = -1;
    }

    Socket &Socket::operator=(Socket &&other) noexcept
    {
        if (this != &other)
        {
            sockets::close(sockfd_);
            sockfd_ = other.sockfd_;
            other.sockfd_ = -1;
        }
        return *this;
    }

    void Socket::bindAddress(const InetAddress &addr)
    {
        sockets::bind(sockfd_, addr);
    }

    void Socket::listen()
    {
        sockets::listen(sockfd_);
    }

    void Socket::shutdownWrite()
    {
        sockets::shutdownWrite(sockfd_);
    }

    void Socket::setReuseAddr(bool on)
    {
        sockets::setReuseAddr(sockfd_, on);
    }

    void Socket::setTcpNoDelay(bool on)
    {
        sockets::setTcpNoDelay(sockfd_, on);
    }

    InetAddress Socket::localAddress() const
    {
        return sockets::getLocalAddr(sockfd_);
    }

    InetAddress Socket::peerAddress() const
    {
        return sockets::getPeerAddr(sockfd_);
    }

} // namespace netlark
