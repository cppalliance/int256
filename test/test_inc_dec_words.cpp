// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Checks prefix and postfix ++/-- for uint256 and int256 at the word boundaries
// where the carry or borrow crosses into the next word, and inside loops the
// compiler may vectorize.

#include <boost/int256/int256.hpp>
#include <boost/core/lightweight_test.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

using boost::int256::int256;
using boost::int256::uint256;

namespace {

void check_uint_edges()
{
    uint256 v {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_MAX};
    BOOST_TEST((++v).words[1] == UINT64_C(1));
    BOOST_TEST(v.words[0] == UINT64_C(0));

    BOOST_TEST((--v).words[1] == UINT64_C(0));
    BOOST_TEST(v.words[0] == UINT64_MAX);

    v = uint256{UINT64_C(0), UINT64_C(0), UINT64_MAX, UINT64_MAX};
    ++v;
    BOOST_TEST(v.words[2] == UINT64_C(1));
    BOOST_TEST(v.words[1] == UINT64_C(0));
    BOOST_TEST(v.words[0] == UINT64_C(0));

    v = uint256{UINT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX};
    ++v;
    BOOST_TEST(v.words[3] == UINT64_C(0));
    BOOST_TEST(v.words[2] == UINT64_C(0));
    BOOST_TEST(v.words[1] == UINT64_C(0));
    BOOST_TEST(v.words[0] == UINT64_C(0));

    --v;
    BOOST_TEST(v.words[3] == UINT64_MAX);
    BOOST_TEST(v.words[0] == UINT64_MAX);

    v = uint256{};
    const auto post_inc {v++};
    BOOST_TEST(post_inc.words[0] == UINT64_C(0));
    BOOST_TEST(v.words[0] == UINT64_C(1));

    const auto post_dec {v--};
    BOOST_TEST(post_dec.words[0] == UINT64_C(1));
    BOOST_TEST(v.words[0] == UINT64_C(0));
}

void check_int_edges()
{
    int256 v {INT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_MAX};
    BOOST_TEST((++v).words[1] == UINT64_C(1));
    BOOST_TEST(v.words[0] == UINT64_C(0));

    BOOST_TEST((--v).words[1] == UINT64_C(0));
    BOOST_TEST(v.words[0] == UINT64_MAX);

    v = int256{static_cast<std::int64_t>(~UINT64_C(0)), UINT64_MAX, UINT64_MAX, UINT64_MAX};
    ++v;
    BOOST_TEST(v.words[3] == UINT64_C(0));
    BOOST_TEST(v.words[0] == UINT64_C(0));

    --v;
    BOOST_TEST(v.words[3] == ~UINT64_C(0));
    BOOST_TEST(v.words[0] == UINT64_MAX);
}

void check_loops()
{
    constexpr std::size_t n {1024};
    std::vector<uint256> u(n);
    std::vector<int256> i(n);

    for (std::size_t idx {}; idx < n; ++idx)
    {
        const auto w3 {static_cast<std::uint64_t>(idx * 17U)};
        const auto w0 {idx & 1U ? UINT64_MAX : static_cast<std::uint64_t>(idx)};
        u[idx] = uint256{w3, w3, w0, w0};
        i[idx] = int256{static_cast<std::int64_t>(w3), w3, w0, w0};
    }

    std::vector<uint256> u_inc {u};
    std::vector<uint256> u_dec {u};
    std::vector<int256> i_inc {i};
    std::vector<int256> i_dec {i};

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ++u_inc[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        --u_dec[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        ++i_inc[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        --i_dec[idx];
    }

    for (std::size_t idx {}; idx < n; ++idx)
    {
        BOOST_TEST(u_inc[idx] == u[idx] + 1);
        BOOST_TEST(u_dec[idx] == u[idx] - 1);
        BOOST_TEST(i_inc[idx] == i[idx] + 1);
        BOOST_TEST(i_dec[idx] == i[idx] - 1);
    }
}

} // namespace

int main()
{
    check_uint_edges();
    check_int_edges();
    check_loops();

    return boost::report_errors();
}
