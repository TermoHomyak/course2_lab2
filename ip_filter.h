#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <tuple>
#include <algorithm>
#include <stdexcept>
#include <cstdint>
#include <functional>

using Ip = std::tuple<std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t>;

inline std::vector<std::string> split(const std::string &str, char d)
{
    std::vector<std::string> r;

    std::string::size_type start = 0;
    auto stop = str.find_first_of(d);
    while(stop != std::string::npos)
    {
        r.push_back(str.substr(start, stop - start));

        start = stop + 1;
        stop = str.find_first_of(d, start);
    }

    r.push_back(str.substr(start));

    return r;
}

inline auto parse_ip(const std::string& str) -> Ip{
    auto parts = split(str, '.');

    if (parts.size() != 4){
        throw std::invalid_argument("bad ip: " + str);
    }

    auto to_octet = [&str](const std::string& s) -> std::uint8_t {
        std::size_t pos = 0;
        int value = std::stoi(s, &pos);
        if (pos != s.size() || value < 0 || value > 255)
            throw std::invalid_argument("bad ip: " + str);
        return static_cast<std::uint8_t>(value);
    };

    return { to_octet(parts[0]), to_octet(parts[1]),
            to_octet(parts[2]), to_octet(parts[3]) };

    
}

consteval auto generate_ip(std::uint32_t seed) -> Ip{
    std::uint32_t value = seed;

    for (int i = 0; i < 10000; i++){
        value ^= value << 13;
        value ^= value >> 17;
        value *= 0x45D9F3B;
        value ^= value >> 16;
    }

    return { static_cast<std::uint8_t>((value >> 24) & 255),
             static_cast<std::uint8_t>((value >> 16) & 255),
             static_cast<std::uint8_t>((value >> 8) & 255),
             static_cast<std::uint8_t>(value & 255) };
}

inline void print_ip(const Ip& ip){
    const auto& [n1, n2, n3, n4] = ip;
    std::cout << static_cast<int>(n1) << '.' << static_cast<int>(n2) << '.'
              << static_cast<int>(n3) << '.' << static_cast<int>(n4) << '\n';
}

void print_if(const std::vector<Ip>& pool, auto pred){
    for (int i = 0; i < static_cast<int>(pool.size()); i++){
        Ip ip = pool[i];

        if (pred(ip)){
            print_ip(ip);
        }
    }
}