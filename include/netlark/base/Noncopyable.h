#pragma once

namespace netlark {

// Base class for types that must not be copied or copy-assigned.
// A derived class can still define move operations explicitly.
class Noncopyable {
public:
    Noncopyable(const Noncopyable&) = delete;
    Noncopyable& operator=(const Noncopyable&) = delete;

protected:
    Noncopyable() = default;
    ~Noncopyable() = default;
};

}  // namespace netlark
