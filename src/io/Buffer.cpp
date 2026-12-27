#include <netlark/io/Buffer.h>

#include <cerrno>
#include <cstring>
#include <sys/uio.h>
#include <utility>

namespace netlark
{

    Buffer::Buffer(size_t initialSize)
        : buffer_(initialSize > 0 ? initialSize : kInitialSize),
          readerIndex_(0),
          writerIndex_(0) {}

    void Buffer::swap(Buffer &other) noexcept
    {
        buffer_.swap(other.buffer_);
        std::swap(readerIndex_, other.readerIndex_);
        std::swap(writerIndex_, other.writerIndex_);
    }

    void Buffer::ensureWritableBytes(size_t len)
    {
        if (writableBytes() < len)
        {
            makeSpace(len);
        }
    }

    void Buffer::retrieve(size_t len)
    {
        if (len < readableBytes())
        {
            readerIndex_ += len;
        }
        else
        {
            retrieveAll();
        }
    }

    void Buffer::retrieveAll()
    {
        readerIndex_ = 0;
        writerIndex_ = 0;
    }

    std::string Buffer::retrieveAsString(size_t len)
    {
        if (len > readableBytes())
        {
            len = readableBytes();
        }
        std::string result(peek(), len);
        retrieve(len);
        return result;
    }

    std::string Buffer::retrieveAllAsString()
    {
        std::string result(peek(), readableBytes());
        retrieveAll();
        return result;
    }

    void Buffer::append(const char *data, size_t len)
    {
        if (len == 0)
        {
            return;
        }
        ensureWritableBytes(len);
        std::memcpy(beginWrite(), data, len);
        writerIndex_ += len;
    }

    void Buffer::append(std::string_view sv)
    {
        append(sv.data(), sv.size());
    }

    ssize_t Buffer::readFd(int fd, int *savedErrno)
    {
        char extrabuf[65536];
        iovec vec[2];
        const size_t writable = writableBytes();
        vec[0].iov_base = beginWrite();
        vec[0].iov_len = writable;
        vec[1].iov_base = extrabuf;
        vec[1].iov_len = sizeof(extrabuf);
        const int iovcnt = (writable < sizeof(extrabuf)) ? 2 : 1;

        const ssize_t n = ::readv(fd, vec, iovcnt);
        if (n < 0)
        {
            if (savedErrno != nullptr)
            {
                *savedErrno = errno;
            }
        }
        else if (static_cast<size_t>(n) <= writable)
        {
            writerIndex_ += static_cast<size_t>(n);
        }
        else
        {
            writerIndex_ = buffer_.size();
            append(extrabuf, static_cast<size_t>(n) - writable);
        }
        return n;
    }

    void Buffer::makeSpace(size_t len)
    {
        if (writableBytes() + prependableBytes() < len)
        {
            buffer_.resize(writerIndex_ + len);
        }
        else
        {
            const size_t readable = readableBytes();
            std::memmove(buffer_.data(), buffer_.data() + readerIndex_, readable);
            readerIndex_ = 0;
            writerIndex_ = readable;
        }
    }

} // namespace netlark
