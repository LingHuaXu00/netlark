#include <netlark/io/SocketOps.h>

#include <cerrno>
#include <system_error>
#include <unistd.h>

#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>

namespace netlark
{
	namespace sockets
	{

		namespace
		{

			[[noreturn]] void throwSystemError(const char *what)
			{
				throw std::system_error(errno, std::generic_category(), what);
			}

		} // namespace

		int createNonblocking(sa_family_t family)
		{
			// SOCK_NONBLOCK and SOCK_CLOEXEC are set in the socket() call rather than
			// afterwards with fcntl(F_SETFL) / fcntl(F_SETFD). Setting them at creation
			// is atomic, so another thread doing fork()+exec() in between can never
			// inherit a socket that is still blocking or missing FD_CLOEXEC, and it
			// saves the two extra system calls.
			const int sockfd =
				::socket(family, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, IPPROTO_TCP);
			if (sockfd < 0)
			{
				throwSystemError("socket");
			}
			return sockfd;
		}

		void bind(int sockfd, const InetAddress &addr)
		{
			const auto *sa = reinterpret_cast<const sockaddr *>(addr.getSockAddr());
			if (::bind(sockfd, sa, sizeof(sockaddr_in)) < 0)
			{
				throwSystemError("bind");
			}
		}

		void listen(int sockfd)
		{
			if (::listen(sockfd, SOMAXCONN) < 0)
			{
				throwSystemError("listen");
			}
		}

		int accept(int sockfd, InetAddress *peerAddr)
		{
			sockaddr_in addr{};
			socklen_t len = sizeof(addr);
			const int connfd = ::accept4(sockfd, reinterpret_cast<sockaddr *>(&addr), &len,
										 SOCK_NONBLOCK | SOCK_CLOEXEC);
			if (connfd >= 0 && peerAddr != nullptr)
			{
				*peerAddr = InetAddress(addr);
			}
			return connfd;
		}

		void close(int sockfd) noexcept
		{
			if (sockfd >= 0)
			{
				::close(sockfd);
			}
		}

		void shutdownWrite(int sockfd)
		{
			if (::shutdown(sockfd, SHUT_WR) < 0)
			{
				throwSystemError("shutdown");
			}
		}

		void setReuseAddr(int sockfd, bool on)
		{
			const int value = on ? 1 : 0;
			if (::setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &value, sizeof(value)) < 0)
			{
				throwSystemError("setsockopt(SO_REUSEADDR)");
			}
		}

		void setTcpNoDelay(int sockfd, bool on)
		{
			const int value = on ? 1 : 0;
			if (::setsockopt(sockfd, IPPROTO_TCP, TCP_NODELAY, &value, sizeof(value)) < 0)
			{
				throwSystemError("setsockopt(TCP_NODELAY)");
			}
		}

		void setKeepAlive(int sockfd, bool on)
		{
			const int value = on ? 1 : 0;
			if (::setsockopt(sockfd, SOL_SOCKET, SO_KEEPALIVE, &value, sizeof(value)) < 0)
			{
				throwSystemError("setsockopt(SO_KEEPALIVE)");
			}
		}

		InetAddress getLocalAddr(int sockfd)
		{
			sockaddr_in addr{};
			socklen_t len = sizeof(addr);
			if (::getsockname(sockfd, reinterpret_cast<sockaddr *>(&addr), &len) < 0)
			{
				throwSystemError("getsockname");
			}
			return InetAddress(addr);
		}

		InetAddress getPeerAddr(int sockfd)
		{
			sockaddr_in addr{};
			socklen_t len = sizeof(addr);
			if (::getpeername(sockfd, reinterpret_cast<sockaddr *>(&addr), &len) < 0)
			{
				throwSystemError("getpeername");
			}
			return InetAddress(addr);
		}

	} // namespace sockets
} // namespace netlark
