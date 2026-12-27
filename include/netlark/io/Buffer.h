#pragma once

#include <netlark/base/Copyable.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <sys/types.h>
#include <vector>

namespace netlark
{

    // A growable byte buffer with separate read and write positions.
    // It is not thread-safe; each connection owns its own buffers.
    class Buffer : public Copyable
    {
    public:
        static constexpr size_t kInitialSize = 1024;

        explicit Buffer(size_t initialSize = kInitialSize);

        void swap(Buffer &other) noexcept;

        size_t readableBytes() const noexcept { return writerIndex_ - readerIndex_; }
        size_t writableBytes() const noexcept { return buffer_.size() - writerIndex_; }
        size_t prependableBytes() const noexcept { return readerIndex_; }

        const char *peek() const noexcept { return buffer_.data() + readerIndex_; }
        const char *beginWrite() const noexcept { return buffer_.data() + writerIndex_; }
        char *beginWrite() noexcept { return buffer_.data() + writerIndex_; }

        void ensureWritableBytes(size_t len);
        void retrieve(size_t len);
        void retrieveAll();
        std::string retrieveAsString(size_t len);
        std::string retrieveAllAsString();

        void append(const char *data, size_t len);
        void append(std::string_view sv);

        // Reads from fd into the buffer, growing it if needed.
        // Returns the number of bytes read, 0 on EOF, or -1 on error (errno is
        // copied to *savedErrno when non-null).
        ssize_t readFd(int fd, int *savedErrno = nullptr);

    private:
        void makeSpace(size_t len);

        std::vector<char> buffer_;
        size_t readerIndex_;
        size_t writerIndex_;
    };

} // namespace netlark
