// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_COMMON_SHIFT_HPP
#define BOOST_INT256_DETAIL_COMMON_SHIFT_HPP

#include <boost/int256/detail/config.hpp>

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>

#endif

// The switch-based shifts keep loops over these types scalar on x86-64. Emulating a
// 256-bit SHLD/SHRD with only 0..63 bit counts and branch-free word selects lets the
// compiler vectorize. ARM64 keeps the switch paths: a NEON register holds only one
// 128-bit value, so vectorizing a 256-bit shift across many values is not a win there
#if defined(__x86_64__) && !defined(_WIN32) && (defined(__clang__) || defined(__GNUC__))
#  define BOOST_INT256_HAS_VECTORIZABLE_SHIFT
#endif

namespace boost {
namespace int256 {
namespace detail {

// Four-word result of a 256-bit shift spelled for the vectorizer. w0 is the least
// significant word, matching uint256::words
struct shift256_words
{
    std::uint64_t w0;
    std::uint64_t w1;
    std::uint64_t w2;
    std::uint64_t w3;
};

// All-ones when bit 6 of the count is set, else zero. Selects a one-word move
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t shift_word_mask_64(const std::uint64_t bits) noexcept
{
    return UINT64_C(0) - static_cast<std::uint64_t>((bits & 64U) != 0U);
}

// All-ones when bit 7 of the count is set, else zero. Selects a two-word move
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t shift_word_mask_128(const std::uint64_t bits) noexcept
{
    return UINT64_C(0) - static_cast<std::uint64_t>((bits & 128U) != 0U);
}

// Left shift of four words by bits in 0..255. Counts of 256 or more are undefined
// for the operators, as with the builtins. Emulates SHLD so every shift count stays in 0..63
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr shift256_words u256_shl_words(
    const std::uint64_t w0, const std::uint64_t w1, const std::uint64_t w2, const std::uint64_t w3,
    const std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto s0 {w0 << amount};
    const auto s1 {(w1 << amount) | ((w0 >> 1) >> (63U - amount))};
    const auto s2 {(w2 << amount) | ((w1 >> 1) >> (63U - amount))};
    const auto s3 {(w3 << amount) | ((w2 >> 1) >> (63U - amount))};

    const auto m1 {shift_word_mask_64(bits)};
    const auto t0 {s0 & ~m1};
    const auto t1 {(s1 & ~m1) | (s0 & m1)};
    const auto t2 {(s2 & ~m1) | (s1 & m1)};
    const auto t3 {(s3 & ~m1) | (s2 & m1)};

    const auto m2 {shift_word_mask_128(bits)};
    return shift256_words{t0 & ~m2,
                          t1 & ~m2,
                          (t2 & ~m2) | (t0 & m2),
                          (t3 & ~m2) | (t1 & m2)};
}

// Logical right shift of four words by bits in 0..255. Emulates SHRD
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr shift256_words u256_shr_words(
    const std::uint64_t w0, const std::uint64_t w1, const std::uint64_t w2, const std::uint64_t w3,
    const std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto s3 {w3 >> amount};
    const auto s2 {(w2 >> amount) | ((w3 << 1) << (63U - amount))};
    const auto s1 {(w1 >> amount) | ((w2 << 1) << (63U - amount))};
    const auto s0 {(w0 >> amount) | ((w1 << 1) << (63U - amount))};

    const auto m1 {shift_word_mask_64(bits)};
    const auto t3 {s3 & ~m1};
    const auto t2 {(s2 & ~m1) | (s3 & m1)};
    const auto t1 {(s1 & ~m1) | (s2 & m1)};
    const auto t0 {(s0 & ~m1) | (s1 & m1)};

    const auto m2 {shift_word_mask_128(bits)};
    return shift256_words{(t0 & ~m2) | (t2 & m2),
                          (t1 & ~m2) | (t3 & m2),
                          t2 & ~m2,
                          t3 & ~m2};
}

// Arithmetic right shift of four words by bits in 0..255. Emulates SHRD with sign fill
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr shift256_words i256_shr_words(
    const std::uint64_t w0, const std::uint64_t w1, const std::uint64_t w2, const std::uint64_t w3,
    const std::uint64_t bits) noexcept
{
    const auto amount {bits & 63U};
    const auto signed_high {static_cast<std::int64_t>(w3)};
    const auto fill {static_cast<std::uint64_t>(signed_high >> 63)};
    const auto s3 {static_cast<std::uint64_t>(signed_high >> amount)};
    const auto s2 {(w2 >> amount) | ((w3 << 1) << (63U - amount))};
    const auto s1 {(w1 >> amount) | ((w2 << 1) << (63U - amount))};
    const auto s0 {(w0 >> amount) | ((w1 << 1) << (63U - amount))};

    const auto m1 {shift_word_mask_64(bits)};
    const auto t3 {(s3 & ~m1) | (fill & m1)};
    const auto t2 {(s2 & ~m1) | (s3 & m1)};
    const auto t1 {(s1 & ~m1) | (s2 & m1)};
    const auto t0 {(s0 & ~m1) | (s1 & m1)};

    const auto m2 {shift_word_mask_128(bits)};
    return shift256_words{(t0 & ~m2) | (t2 & m2),
                          (t1 & ~m2) | (t3 & m2),
                          (t2 & ~m2) | (fill & m2),
                          (t3 & ~m2) | (fill & m2)};
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_COMMON_SHIFT_HPP
