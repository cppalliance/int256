// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Checks the shift operators of uint256 and int256 against a word level oracle for every
// count in 0..255 on an edge value set and on random values. The operators have a
// vectorizable SHLD/SHRD spelling on x86-64, so each direction is also checked inside
// loops the compiler may vectorize.

#include <boost/int256/int256.hpp>
#include <boost/core/lightweight_test.hpp>

#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

using boost::int256::int256;
using boost::int256::uint256;

namespace {

struct words
{
    std::uint64_t w3;
    std::uint64_t w2;
    std::uint64_t w1;
    std::uint64_t w0;
};

words ref_u256_shl(words v, const unsigned bits)
{
    for (unsigned i {}; i < bits; ++i)
    {
        const auto c0 {v.w0 >> 63};
        const auto c1 {v.w1 >> 63};
        const auto c2 {v.w2 >> 63};
        v.w0 <<= 1;
        v.w1 = (v.w1 << 1) | c0;
        v.w2 = (v.w2 << 1) | c1;
        v.w3 = (v.w3 << 1) | c2;
    }

    return v;
}

words ref_u256_shr(words v, const unsigned bits)
{
    for (unsigned i {}; i < bits; ++i)
    {
        const auto c3 {v.w3 & UINT64_C(1)};
        const auto c2 {v.w2 & UINT64_C(1)};
        const auto c1 {v.w1 & UINT64_C(1)};
        v.w3 >>= 1;
        v.w2 = (v.w2 >> 1) | (c3 << 63);
        v.w1 = (v.w1 >> 1) | (c2 << 63);
        v.w0 = (v.w0 >> 1) | (c1 << 63);
    }

    return v;
}

words ref_i256_shr(words v, const unsigned bits)
{
    for (unsigned i {}; i < bits; ++i)
    {
        const auto old3 {v.w3};
        const auto c3 {v.w3 & UINT64_C(1)};
        const auto c2 {v.w2 & UINT64_C(1)};
        const auto c1 {v.w1 & UINT64_C(1)};
        v.w3 = static_cast<std::uint64_t>(static_cast<std::int64_t>(old3) >> 1);
        v.w2 = (v.w2 >> 1) | (c3 << 63);
        v.w1 = (v.w1 >> 1) | (c2 << 63);
        v.w0 = (v.w0 >> 1) | (c1 << 63);
    }

    return v;
}

void check_shift(const words& value, const unsigned bits)
{
    volatile std::uint64_t v3 {value.w3};
    volatile std::uint64_t v2 {value.w2};
    volatile std::uint64_t v1 {value.w1};
    volatile std::uint64_t v0 {value.w0};
    volatile unsigned v_bits {bits};

    const uint256 u {v3, v2, v1, v0};
    const int256 i {static_cast<std::int64_t>(v3), v2, v1, v0};
    const unsigned shift {v_bits};

    const auto want_shl {ref_u256_shl(value, bits)};
    const auto want_ushr {ref_u256_shr(value, bits)};
    const auto want_ishr {ref_i256_shr(value, bits)};

    const uint256 got_ushl {u << shift};
    const uint256 got_ushr {u >> shift};
    const int256 got_ishl {i << shift};
    const int256 got_ishr {i >> shift};

    BOOST_TEST_EQ(got_ushl.words[3], want_shl.w3);
    BOOST_TEST_EQ(got_ushl.words[2], want_shl.w2);
    BOOST_TEST_EQ(got_ushl.words[1], want_shl.w1);
    BOOST_TEST_EQ(got_ushl.words[0], want_shl.w0);

    BOOST_TEST_EQ(got_ushr.words[3], want_ushr.w3);
    BOOST_TEST_EQ(got_ushr.words[2], want_ushr.w2);
    BOOST_TEST_EQ(got_ushr.words[1], want_ushr.w1);
    BOOST_TEST_EQ(got_ushr.words[0], want_ushr.w0);

    BOOST_TEST_EQ(got_ishl.words[3], want_shl.w3);
    BOOST_TEST_EQ(got_ishl.words[2], want_shl.w2);
    BOOST_TEST_EQ(got_ishl.words[1], want_shl.w1);
    BOOST_TEST_EQ(got_ishl.words[0], want_shl.w0);

    BOOST_TEST_EQ(got_ishr.words[3], want_ishr.w3);
    BOOST_TEST_EQ(got_ishr.words[2], want_ishr.w2);
    BOOST_TEST_EQ(got_ishr.words[1], want_ishr.w1);
    BOOST_TEST_EQ(got_ishr.words[0], want_ishr.w0);
}

void check_value(const words& value)
{
    for (unsigned bits {}; bits < 256U; ++bits)
    {
        check_shift(value, bits);
    }
}

void check_loops(const std::vector<words>& values, const std::vector<unsigned>& bits)
{
    const auto n {values.size()};

    std::vector<uint256> u(n);
    std::vector<int256> i(n);
    std::vector<uint256> ushl(n);
    std::vector<uint256> ushr(n);
    std::vector<int256> ishl(n);
    std::vector<int256> ishr(n);

    for (std::size_t idx {}; idx < n; ++idx)
    {
        u[idx] = uint256{values[idx].w3, values[idx].w2, values[idx].w1, values[idx].w0};
        i[idx] = int256{static_cast<std::int64_t>(values[idx].w3), values[idx].w2,
                        values[idx].w1, values[idx].w0};
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ushl[idx] = u[idx] << bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ushr[idx] = u[idx] >> bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ishl[idx] = i[idx] << bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ishr[idx] = i[idx] >> bits[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        const auto want_shl {ref_u256_shl(values[idx], bits[idx])};
        const auto want_ushr {ref_u256_shr(values[idx], bits[idx])};
        const auto want_ishr {ref_i256_shr(values[idx], bits[idx])};

        BOOST_TEST_EQ(ushl[idx].words[3], want_shl.w3);
        BOOST_TEST_EQ(ushl[idx].words[2], want_shl.w2);
        BOOST_TEST_EQ(ushl[idx].words[1], want_shl.w1);
        BOOST_TEST_EQ(ushl[idx].words[0], want_shl.w0);

        BOOST_TEST_EQ(ushr[idx].words[3], want_ushr.w3);
        BOOST_TEST_EQ(ushr[idx].words[2], want_ushr.w2);
        BOOST_TEST_EQ(ushr[idx].words[1], want_ushr.w1);
        BOOST_TEST_EQ(ushr[idx].words[0], want_ushr.w0);

        BOOST_TEST_EQ(ishl[idx].words[3], want_shl.w3);
        BOOST_TEST_EQ(ishl[idx].words[2], want_shl.w2);
        BOOST_TEST_EQ(ishl[idx].words[1], want_shl.w1);
        BOOST_TEST_EQ(ishl[idx].words[0], want_shl.w0);

        BOOST_TEST_EQ(ishr[idx].words[3], want_ishr.w3);
        BOOST_TEST_EQ(ishr[idx].words[2], want_ishr.w2);
        BOOST_TEST_EQ(ishr[idx].words[1], want_ishr.w1);
        BOOST_TEST_EQ(ishr[idx].words[0], want_ishr.w0);
    }
}

} // namespace

int main()
{
    const std::uint64_t edges[] {UINT64_C(0), UINT64_C(1), UINT64_C(2),
                                 UINT64_C(0x00000000FFFFFFFF), UINT64_C(0x0000000100000000),
                                 UINT64_C(0x7FFFFFFFFFFFFFFF), UINT64_C(0x8000000000000000),
                                 UINT64_C(0x8000000000000001), UINT64_C(0xFFFFFFFFFFFFFFFE),
                                 UINT64_C(0xFFFFFFFFFFFFFFFF)};

    for (const auto w3 : edges)
    {
        for (const auto w0 : edges)
        {
            check_value(words{w3, UINT64_C(0), UINT64_C(0), w0});
            check_value(words{w3, w0, w0, w0});
        }
    }

    std::mt19937_64 gen {42U};
    std::vector<words> values;
    std::vector<unsigned> bits;

    values.reserve(20000U);
    bits.reserve(20000U);

    for (std::size_t i {}; i < 20000U; ++i)
    {
        const words value {gen(), gen(), gen(), gen()};
        const auto shift {static_cast<unsigned>(gen() & 255U)};

        check_shift(value, shift);
        values.push_back(value);
        bits.push_back(shift);
    }

    for (unsigned shift {}; shift < 256U; ++shift)
    {
        for (const auto w3 : edges)
        {
            for (const auto w0 : edges)
            {
                values.push_back(words{w3, UINT64_C(0), UINT64_C(0), w0});
                bits.push_back(shift);
            }
        }
    }

    check_loops(values, bits);

    return boost::report_errors();
}
