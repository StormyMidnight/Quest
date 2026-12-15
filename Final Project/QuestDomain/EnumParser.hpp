#pragma once

#include <string_view>
#include <unordered_map>
#include <optional>

// Enum-specific mapping definitions
template <typename T>
struct EnumTraits;

// Generic enum parser
template <typename T>
class EnumParser
{
public:
    static std::optional<T> parse(std::string_view value)
    {
        const auto& enumMap = EnumTraits<T>::mapping();

        auto it = enumMap.find(value);

        if (it == enumMap.end())
        {
            return std::nullopt;
        }

        return it->second;
    }
};