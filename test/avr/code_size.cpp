// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Uses the common uint256 and int256 operations together so the avr workflow can link them for
// an ATmega168 (16 KB of flash). If a change makes the library no longer fit, the link fails.
// Each family of operations gets its own function, as a real program spreads its uses.
// See https://github.com/boostorg/int128/issues/554

#include <boost/int256/int256.hpp>

#include <cstdint>

using boost::int256::int256;
using boost::int256::uint256;

// volatile keeps the operands unknown and the results observable
volatile std::uint64_t input[8] {UINT64_C(1), UINT64_C(2), UINT64_C(3), UINT64_C(4), UINT64_C(5), UINT64_C(6), UINT64_C(7), UINT64_C(8)};
volatile std::uint64_t output[4] {};

namespace {

void store(const uint256& value)
{
    output[0] = value.words[0];
    output[1] = value.words[1];
    output[2] = value.words[2];
    output[3] = value.words[3];
}

uint256 load_a()
{
    return uint256{input[3], input[2], input[1], input[0]};
}

uint256 load_b()
{
    return uint256{input[7], input[6], input[5], input[4]};
}

__attribute__((noinline)) void arithmetic()
{
    const auto a {load_a()};
    const auto b {load_b()};

    store(a + b);
    store(a - b);
    store(a * b);
    store(a * static_cast<std::uint32_t>(input[1]));
}

__attribute__((noinline)) void division()
{
    const auto a {load_a()};
    const auto b {load_b()};
    const auto sa {static_cast<int256>(a)};
    const auto sb {static_cast<int256>(b)};

    store(a / b);
    store(a % b);
    store(static_cast<uint256>(sa / sb));
    store(static_cast<uint256>(sa % sb));
}

__attribute__((noinline)) void shifts()
{
    const auto a {load_a()};
    const auto amount {static_cast<int>(input[0] % 256U)};

    store(a << amount);
    store(a >> amount);
    store(static_cast<uint256>(static_cast<int256>(a) >> amount));
}

__attribute__((noinline)) void comparisons()
{
    const auto a {load_a()};
    const auto b {load_b()};
    const auto sa {static_cast<int256>(a)};
    const auto sb {static_cast<int256>(b)};

    store(uint256{a < b ? 1U : 0U});
    store(uint256{sa < sb ? 1U : 0U});
    store(uint256{a == b ? 1U : 0U});
    store(uint256{a < static_cast<std::uint32_t>(input[2]) ? 1U : 0U});
    store(uint256{sa < static_cast<std::int32_t>(input[3]) ? 1U : 0U});
    store(uint256{a != 0U ? 1U : 0U});
}

__attribute__((noinline)) void unary()
{
    const auto a {load_a()};
    const auto sa {static_cast<int256>(a)};

    store(static_cast<uint256>(-sa));
    store(static_cast<uint256>(abs(sa)));

    auto counter {a};
    ++counter;
    store(counter);
}

__attribute__((noinline)) void bitwise()
{
    const auto a {load_a()};
    const auto b {load_b()};

    store(a & b);
    store(a | b);
    store(static_cast<uint256>(static_cast<int256>(a) ^ static_cast<int256>(b)));
    store(~a);
}

} // namespace

int main()
{
    arithmetic();
    division();
    shifts();
    comparisons();
    unary();
    bitwise();

    return 0;
}
