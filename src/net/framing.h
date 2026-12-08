#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace net {

inline constexpr std::uint32_t kMaxFrameSize = 64u * 1024u * 1024u;

// Writes a 4-byte big-endian length prefix followed by payload to fd.
// Throws std::invalid_argument if payload is empty or exceeds kMaxFrameSize.
// Throws std::runtime_error on I/O failure.
void writeFrame(int fd, std::string_view payload);

// Reads a 4-byte big-endian length prefix followed by that many bytes from fd.
// Throws std::runtime_error if length is 0, exceeds kMaxFrameSize, or on EOF / I/O failure.
[[nodiscard]] std::string readFrame(int fd);

}  // namespace net
