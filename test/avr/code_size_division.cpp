// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// Uses signed and unsigned division and remainder so the avr workflow can link them for an ATmega88PA
// (8 KB of flash), the part named in https://github.com/boostorg/int128/issues/554
// Before BOOST_INT256_OPTIMIZE_FOR_SIZE these needed about 120 KB; if they no longer fit, the link fails.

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

} // namespace

int main()
{
    const uint256 a {input[3], input[2], input[1], input[0]};
    const uint256 b {input[7], input[6], input[5], input[4]};
    const auto sa {static_cast<int256>(a)};
    const auto sb {static_cast<int256>(b)};

    store(a / b);
    store(a % b);
    store(static_cast<uint256>(sa / sb));
    store(static_cast<uint256>(sa % sb));

    return 0;
}
