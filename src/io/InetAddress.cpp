#include <netlark/io/InetAddress.h>

#include <arpa/inet.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <system_error>

namespace netlark
{

    InetAddress::InetAddress(uint16_t port, bool loopbackOnly)
    {
        std::memset(&addr_, 0, sizeof(addr_));
        addr_.sin_family = AF_INET;
        addr_.sin_port = htons(port);
        addr_.sin_addr.s_addr = htonl(loopbackOnly ? INADDR_LOOPBACK : INADDR_ANY);
    }

    InetAddress::InetAddress(const std::string &ip, uint16_t port)
    {
        std::memset(&addr_, 0, sizeof(addr_));
        addr_.sin_family = AF_INET;
        addr_.sin_port = htons(port);
        if (::inet_pton(AF_INET, ip.c_str(), &addr_.sin_addr) != 1)
        {
            throw std::invalid_argument("InetAddress: invalid IPv4 address: " + ip);
        }
    }

    InetAddress::InetAddress(const sockaddr_in &addr) noexcept : addr_(addr) {}

    uint16_t InetAddress::port() const noexcept
    {
        return ntohs(addr_.sin_port);
    }

    std::string InetAddress::toIp() const
    {
        char buf[INET_ADDRSTRLEN];
        if (::inet_ntop(AF_INET, &addr_.sin_addr, buf, sizeof(buf)) == nullptr)
        {
            throw std::system_error(errno, std::generic_category(), "inet_ntop");
        }
        return std::string(buf);
    }

    std::string InetAddress::toIpPort() const
    {
        return toIp() + ":" + std::to_string(port());
    }

} // namespace netlark
