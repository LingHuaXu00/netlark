#pragma once

#include <netlark/base/Copyable.h>

#include <netinet/in.h>
#include <sys/socket.h>

#include <cstdint>
#include <string>

namespace netlark
{

    // IPv4 socket address. v1.0 supports IPv4 only.
    class InetAddress : public Copyable
    {
    public:
        explicit InetAddress(uint16_t port = 0, bool loopbackOnly = false);
        InetAddress(const std::string &ip, uint16_t port);
        explicit InetAddress(const sockaddr_in &addr) noexcept;

        sa_family_t family() const noexcept { return addr_.sin_family; }
        const sockaddr_in *getSockAddr() const noexcept { return &addr_; }
        sockaddr_in *getSockAddr() noexcept { return &addr_; }
        uint16_t port() const noexcept;
        std::string toIp() const;
        std::string toIpPort() const;

    private:
        sockaddr_in addr_;
    };

} // namespace netlark
