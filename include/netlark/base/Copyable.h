#pragma once

namespace netlark {

// Tag base class for value types that are meant to be copied.
class Copyable {
protected:
    Copyable() = default;
    ~Copyable() = default;
};

}  // namespace netlark
