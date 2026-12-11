// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_COMMON_MUL_HPP
#define BOOST_INT256_DETAIL_COMMON_MUL_HPP

#include <boost/int256/detail/config.hpp>
#include <boost/int256/detail/fwd.hpp>
#include <boost/int256/detail/common_add.hpp>

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>

#endif

namespace boost {
namespace int256 {
namespace detail {

// High 64 bits of the 64x64 -> 128 product, computed with four 32-bit partial products
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t umulh_generic(const std::uint64_t a, const std::uint64_t b) noexcept
{
    const std::uint64_t a_lo {a & UINT32_MAX};
    const std::uint64_t a_hi {a >> 32U};
    const std::uint64_t b_lo {b & UINT32_MAX};
    const std::uint64_t b_hi {b >> 32U};

    const std::uint64_t lo_lo {a_lo * b_lo};
    const std::uint64_t hi_lo {a_hi * b_lo};
    const std::uint64_t lo_hi {a_lo * b_hi};
    const std::uint64_t hi_hi {a_hi * b_hi};

    const std::uint64_t cross {(lo_lo >> 32U) + (hi_lo & UINT32_MAX) + (lo_hi & UINT32_MAX)};

    return hi_hi + (hi_lo >> 32U) + (lo_hi >> 32U) + (cross >> 32U);
}

// Full 64x64 -> 128 product. One instruction on every 64-bit target, including s390x
// where the 64x64 product is a single mlgr
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t umul(const std::uint64_t a, const std::uint64_t b, std::uint64_t& hi) noexcept
{
    #ifndef BOOST_INT256_NO_CONSTEVAL_DETECTION

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(a))
    {
        #if defined(BOOST_INT256_HAS_INT128)

        // The shift takes an exactly typed right operand, as every shift of a builtin 128-bit
        // value in this library does; see the note in uint256_imp.hpp
        const detail::builtin_u128 product {static_cast<detail::builtin_u128>(a) * static_cast<detail::builtin_u128>(b)};
        hi = static_cast<std::uint64_t>(product >> static_cast<detail::builtin_u128>(64));
        return static_cast<std::uint64_t>(product);

        #elif defined(_M_AMD64) && !defined(__GNUC__) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)

        return _umul128(a, b, &hi);

        #elif defined(_M_ARM64) && !defined(__GNUC__) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)

        hi = __umulh(a, b);
        return a * b;

        #endif
    }

    #endif

    hi = umulh_generic(a, b);
    return a * b;
}

#if defined(BOOST_INT256_HAS_X86_64_MUL_ASM) || defined(BOOST_INT256_HAS_MSVC_MUL)

// Intrinsic schoolbook: GNU BMI2 (_mulx_u64), MSVC under /arch:AVX2 (_mulx_u64; BMI2
// comes with AVX2 there), or MSVC baseline (_umul128). Carry uses the platform
// add-with-carry intrinsic. Same ten limb products as the portable path.
#if (defined(BOOST_INT256_HAS_X86_64_MUL_ASM) && defined(__BMI2__)) || defined(BOOST_INT256_HAS_MSVC_MUL)

BOOST_INT256_FORCE_INLINE void mul_words_asm(const std::uint64_t a0, const std::uint64_t a1,
                                             const std::uint64_t a2, const std::uint64_t a3,
                                             const std::uint64_t b0, const std::uint64_t b1,
                                             const std::uint64_t b2, const std::uint64_t b3,
                                             std::uint64_t& r0, std::uint64_t& r1,
                                             std::uint64_t& r2, std::uint64_t& r3) noexcept
{
    #if defined(__BMI2__) || (defined(BOOST_INT256_HAS_MSVC_MUL) && defined(__AVX2__))
    #  define BOOST_INT256_MUL64(a, b, hi) _mulx_u64((a), (b), (hi))
    #else
    #  define BOOST_INT256_MUL64(a, b, hi) _umul128((a), (b), (hi))
    #endif

    #if defined(__ADX__)
    #  define BOOST_INT256_MUL_ADC(cin, a, b, out) _addcarryx_u64((cin), (a), (b), (out))
    #else
    #  define BOOST_INT256_MUL_ADC(cin, a, b, out) _addcarry_u64((cin), (a), (b), (out))
    #endif

    unsigned long long lo {};
    unsigned long long hi {};
    unsigned long long t0 {};
    unsigned long long t1 {};
    unsigned long long t2 {};
    unsigned long long t3 {};
    unsigned char c {};

    t0 = BOOST_INT256_MUL64(a0, b0, &hi);
    t1 = hi;

    lo = BOOST_INT256_MUL64(a1, b0, &hi);
    c = BOOST_INT256_MUL_ADC(0, t1, lo, &t1);
    c = BOOST_INT256_MUL_ADC(c, 0, hi, &t2);

    lo = BOOST_INT256_MUL64(a2, b0, &hi);
    c = BOOST_INT256_MUL_ADC(0, t2, lo, &t2);
    c = BOOST_INT256_MUL_ADC(c, 0, hi, &t3);

    lo = BOOST_INT256_MUL64(a3, b0, &hi);
    (void)BOOST_INT256_MUL_ADC(0, t3, lo, &t3);

    lo = BOOST_INT256_MUL64(a0, b1, &hi);
    c = BOOST_INT256_MUL_ADC(0, t1, lo, &t1);
    c = BOOST_INT256_MUL_ADC(c, t2, hi, &t2);
    (void)BOOST_INT256_MUL_ADC(c, t3, 0, &t3);

    lo = BOOST_INT256_MUL64(a1, b1, &hi);
    c = BOOST_INT256_MUL_ADC(0, t2, lo, &t2);
    (void)BOOST_INT256_MUL_ADC(c, t3, hi, &t3);

    lo = BOOST_INT256_MUL64(a2, b1, &hi);
    (void)BOOST_INT256_MUL_ADC(0, t3, lo, &t3);

    lo = BOOST_INT256_MUL64(a0, b2, &hi);
    c = BOOST_INT256_MUL_ADC(0, t2, lo, &t2);
    (void)BOOST_INT256_MUL_ADC(c, t3, hi, &t3);

    lo = BOOST_INT256_MUL64(a1, b2, &hi);
    (void)BOOST_INT256_MUL_ADC(0, t3, lo, &t3);

    lo = BOOST_INT256_MUL64(a0, b3, &hi);
    (void)BOOST_INT256_MUL_ADC(0, t3, lo, &t3);

    r0 = t0;
    r1 = t1;
    r2 = t2;
    r3 = t3;

    #undef BOOST_INT256_MUL64
    #undef BOOST_INT256_MUL_ADC
}

#elif defined(BOOST_INT256_HAS_X86_64_MUL_ASM)

// Inline asm cannot appear in a constexpr function body before C++20, so the baseline
// x86-64 schoolbook mul is wrapped in a non-constexpr helper. mul/adc keeps carries in
// flags and avoids the stack spills GCC emits from the C++ form.
BOOST_INT256_FORCE_INLINE void mul_words_asm(const std::uint64_t a0, const std::uint64_t a1,
                                             const std::uint64_t a2, const std::uint64_t a3,
                                             const std::uint64_t b0, const std::uint64_t b1,
                                             const std::uint64_t b2, const std::uint64_t b3,
                                             std::uint64_t& r0, std::uint64_t& r1,
                                             std::uint64_t& r2, std::uint64_t& r3) noexcept
{
    __asm__ __volatile__(
        "movq %[a0], %%rax\n\t"
        "mulq %[b0]\n\t"
        "movq %%rax, %[r0]\n\t"
        "movq %%rdx, %[r1]\n\t"

        "movq %[a1], %%rax\n\t"
        "mulq %[b0]\n\t"
        "addq %%rax, %[r1]\n\t"
        "adcq $0, %%rdx\n\t"
        "movq %%rdx, %[r2]\n\t"

        "movq %[a2], %%rax\n\t"
        "mulq %[b0]\n\t"
        "addq %%rax, %[r2]\n\t"
        "adcq $0, %%rdx\n\t"
        "movq %%rdx, %[r3]\n\t"

        "movq %[a3], %%rax\n\t"
        "mulq %[b0]\n\t"
        "addq %%rax, %[r3]\n\t"

        "movq %[a0], %%rax\n\t"
        "mulq %[b1]\n\t"
        "addq %%rax, %[r1]\n\t"
        "adcq %%rdx, %[r2]\n\t"
        "adcq $0, %[r3]\n\t"

        "movq %[a1], %%rax\n\t"
        "mulq %[b1]\n\t"
        "addq %%rax, %[r2]\n\t"
        "adcq %%rdx, %[r3]\n\t"

        "movq %[a2], %%rax\n\t"
        "mulq %[b1]\n\t"
        "addq %%rax, %[r3]\n\t"

        "movq %[a0], %%rax\n\t"
        "mulq %[b2]\n\t"
        "addq %%rax, %[r2]\n\t"
        "adcq %%rdx, %[r3]\n\t"

        "movq %[a1], %%rax\n\t"
        "mulq %[b2]\n\t"
        "addq %%rax, %[r3]\n\t"

        "movq %[a0], %%rax\n\t"
        "mulq %[b3]\n\t"
        "addq %%rax, %[r3]\n\t"

        : [r0] "=&r" (r0), [r1] "=&r" (r1), [r2] "=&r" (r2), [r3] "=&r" (r3)
        : [a0] "r" (a0), [a1] "r" (a1), [a2] "r" (a2), [a3] "r" (a3),
          [b0] "r" (b0), [b1] "r" (b1), [b2] "r" (b2), [b3] "r" (b3)
        : "cc", "rax", "rdx"
    );
}

#endif // intrinsic vs GNU asm

#endif // BOOST_INT256_HAS_X86_64_MUL_ASM || BOOST_INT256_HAS_MSVC_MUL

// The word functions are templates so that this header does not need the complete
// definition of uint256; T is deduced as uint256 at every call site

// Low 256 bits of a 256x256 product. Ten limb products, accumulated row by row so each
// partial product feeds a short add-with-carry chain instead of a wide column sum.
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T mul_words(const T& lhs, const T& rhs) noexcept
{
    const auto a0 {lhs.words[0]};
    const auto a1 {lhs.words[1]};
    const auto a2 {lhs.words[2]};
    const auto a3 {lhs.words[3]};

    const auto b0 {rhs.words[0]};
    const auto b1 {rhs.words[1]};
    const auto b2 {rhs.words[2]};
    const auto b3 {rhs.words[3]};

    #if (defined(BOOST_INT256_HAS_X86_64_MUL_ASM) || defined(BOOST_INT256_HAS_MSVC_MUL)) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(a0))
    {
        std::uint64_t r0 {};
        std::uint64_t r1 {};
        std::uint64_t r2 {};
        std::uint64_t r3 {};
        mul_words_asm(a0, a1, a2, a3, b0, b1, b2, b3, r0, r1, r2, r3);
        return T{r3, r2, r1, r0};
    }

    #endif

    std::uint64_t hi {};
    auto r0 {umul(a0, b0, hi)};
    auto r1 {hi};

    auto lo {umul(a1, b0, hi)};
    auto c {add_carry(r1, lo, UINT64_C(0), r1)};
    auto r2 {hi + c};

    lo = umul(a2, b0, hi);
    c = add_carry(r2, lo, UINT64_C(0), r2);
    auto r3 {hi + c};

    lo = umul(a3, b0, hi);
    add_carry(r3, lo, UINT64_C(0), r3);

    lo = umul(a0, b1, hi);
    c = add_carry(r1, lo, UINT64_C(0), r1);
    c = add_carry(r2, hi, c, r2);
    add_carry(r3, UINT64_C(0), c, r3);

    lo = umul(a1, b1, hi);
    c = add_carry(r2, lo, UINT64_C(0), r2);
    add_carry(r3, hi, c, r3);

    lo = umul(a2, b1, hi);
    add_carry(r3, lo, UINT64_C(0), r3);

    lo = umul(a0, b2, hi);
    c = add_carry(r2, lo, UINT64_C(0), r2);
    add_carry(r3, hi, c, r3);

    lo = umul(a1, b2, hi);
    add_carry(r3, lo, UINT64_C(0), r3);

    lo = umul(a0, b3, hi);
    add_carry(r3, lo, UINT64_C(0), r3);

    return T{r3, r2, r1, r0};
}

// Low 256 bits of a 256x64 product: three full products and one taken modulo 2^64
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T mul_words(const T& lhs, const std::uint64_t rhs) noexcept
{
    std::uint64_t p0_hi {};
    const auto p0_lo {umul(lhs.words[0], rhs, p0_hi)};
    std::uint64_t p1_hi {};
    const auto p1_lo {umul(lhs.words[1], rhs, p1_hi)};
    std::uint64_t p2_hi {};
    const auto p2_lo {umul(lhs.words[2], rhs, p2_hi)};

    std::uint64_t r1 {};
    const auto carry_1 {add_carry(p0_hi, p1_lo, UINT64_C(0), r1)};

    std::uint64_t r2 {};
    auto carry_2 {add_carry(p1_hi, p2_lo, UINT64_C(0), r2)};
    carry_2 += add_carry(r2, carry_1, UINT64_C(0), r2);

    const std::uint64_t r3 {p2_hi + carry_2 + lhs.words[3] * rhs};

    return T{r3, r2, r1, p0_lo};
}

// A half word divisor is the 64-bit case with a narrower operand
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T mul_words(const T& lhs, const std::uint32_t rhs) noexcept
{
    return mul_words(lhs, static_cast<std::uint64_t>(rhs));
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_COMMON_MUL_HPP
