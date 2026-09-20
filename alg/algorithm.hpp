#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <type_traits>

namespace alg {
    using uint = unsigned int;

    template <uint EXP = 8, class type = uint32_t,
        std::enable_if_t<std::is_unsigned_v<type> && std::is_integral_v<type>, int> = 0
    >
    inline void radix_sort(type* begin, type* end) {
        static_assert(1 <= EXP && EXP <= 16);
        static_assert(EXP <= sizeof(type)*8);

        constexpr uint RADIX = 1U<<EXP;
        if (end-begin <= 1) {return;}
        size_t n = end-begin;
        type* bucket_buffer = new type[n];
        type* src = begin;
        type* dest = bucket_buffer;
        for (uint shift = 0; shift < sizeof(type)*8; shift += EXP) {
            std::array<uint, RADIX> count = {};
            for (type* it = src; it < src+n; it++) {
                uint bucket = (*it>>shift)%RADIX;
                count[bucket]++;
            }
            for (uint r = 1; r < RADIX; r++) {
                count[r] += count[r-1];
            }
            for (type* it = src+n-1; it >= src; it--) {
                uint bucket = (*it>>shift)%RADIX;
                dest[--count[bucket]] = *it;
            }
            std::swap(src, dest);
        }
        if (src != begin) {std::copy(src, src+n, begin);}
        delete[] bucket_buffer;
    }

    template <uint EXP = 8, class type = int32_t,
        std::enable_if_t<std::is_signed_v<type> && std::is_integral_v<type>, int> = 0
    >
    inline void radix_sort(type* begin, type* end) {
        static_assert(1 <= EXP && EXP <= 16);
        static_assert(EXP <= sizeof(type)*8);
        using utype = std::make_unsigned_t<type>;

        constexpr utype SIGN_BIT = utype(1)<<(sizeof(type)*8-1);
        for (type* it = begin; it < end; it++) {
            *it ^= SIGN_BIT;
        }
        radix_sort<EXP>((utype*)(begin), (utype*)(end));
        for (type* it = begin; it < end; it++) {
            *it ^= SIGN_BIT;
        }
    }
}