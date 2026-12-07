#pragma once

#include <charconv>
#include <cstddef>
#include <string_view>
#include <system_error>

inline bool readSize(std::string_view input, std::size_t& value)
{
    const auto end = input.data() + input.size();
    const auto result = std::from_chars(input.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}
