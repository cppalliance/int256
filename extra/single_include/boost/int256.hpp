// boost.int256 - amalgamated single-header build.
// Auto-generated: all internal boost/int256 headers inlined into one file
// for use in Compiler Explorer and other single-file environments.
// Do not edit by hand; regenerate with extra/amalgamate.py.
//
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

// ===== BEGIN boost/int256.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_HPP
#define BOOST_INT256_HPP

// ===== BEGIN boost/int256/int256.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_INT256_HPP
#define BOOST_INT256_INT256_HPP

// ===== BEGIN boost/int256/detail/fwd.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_FWD_HPP
#define BOOST_INT256_DETAIL_FWD_HPP

// ===== BEGIN boost/int256/detail/config.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_CONFIG_HPP
#define BOOST_INT256_DETAIL_CONFIG_HPP

// A handful of detail-namespace entities are exercised directly by the module
// test suite. BOOST_INT256_TEST_EXPORT exports them only when the module is built
// for testing (BOOST_INT256_EXPORT_TESTING), so the normal module API stays limited
// to the public interface. It expands to nothing in ordinary (header) builds.
#if defined(BOOST_INT256_BUILD_MODULE) && defined(BOOST_INT256_EXPORT_TESTING)
#  define BOOST_INT256_TEST_EXPORT export
#else
#  define BOOST_INT256_TEST_EXPORT
#endif

#ifdef BOOST_INT256_BUILD_MODULE
#  define BOOST_INT256_INLINE_CONSTEXPR inline constexpr
#  define BOOST_INT256_EXPORT export
#else
#  define BOOST_INT256_INLINE_CONSTEXPR static constexpr
#  define BOOST_INT256_EXPORT
#endif

// <type_traits> has to be visible before __cpp_lib_is_constant_evaluated is tested:
// on libstdc++ the feature test macro is only defined once a library header is seen
#ifndef BOOST_INT256_BUILD_MODULE

#include <type_traits>
#include <cassert>

#endif

// The SYCL device target (spir64) has no native 128-bit integer, so force the portable
// code path on the device pass. This mirrors a user-supplied BOOST_INT256_NO_BUILTIN_INT128
// and keeps host and device selection consistent even though __x86_64__ stays defined on device.
#if defined(__SYCL_DEVICE_ONLY__) && !defined(BOOST_INT256_NO_BUILTIN_INT128)
#  define BOOST_INT256_NO_BUILTIN_INT128
#endif

// Use the builtin 128-bit integer for 64x64 -> 128 intermediates and for API parity
// (constructors, conversion operators and the mixed operator flavors)
#if (defined(BOOST_HAS_INT128) || (defined(__SIZEOF_INT128__) && !defined(_MSC_VER))) && !defined(__SYCL_DEVICE_ONLY__) && !defined(BOOST_INT256_NO_BUILTIN_INT128)

#define BOOST_INT256_HAS_INT128

#define BOOST_INT256_BUILTIN_CONSTEXPR constexpr

namespace boost {
namespace int256 {
namespace detail {

// A module consumer receives these aliases from the import, so only declare them
// in ordinary builds and in the module interface unit itself; declaring them again
// in a consumer would give a second, distinct type and break overload resolution.
#if !defined(BOOST_INT256_BUILD_MODULE) || defined(BOOST_INT256_INTERFACE_UNIT)

// Avoids pedantic warnings
#ifdef __GNUC__

BOOST_INT256_TEST_EXPORT __extension__ using builtin_i128 = __int128;
BOOST_INT256_TEST_EXPORT __extension__ using builtin_u128 = unsigned __int128;

#else

BOOST_INT256_TEST_EXPORT using builtin_i128 = __int128;
BOOST_INT256_TEST_EXPORT using builtin_u128 = unsigned __int128;

#endif

#endif // declare builtin aliases

} // namespace detail
} // namespace int256
} // namespace boost

#elif defined(_MSVC_LANG) && _MSVC_LANG >= 202002L && __has_include(<__msvc_int128.hpp>) && !defined(__SYCL_DEVICE_ONLY__)

#ifndef BOOST_INT256_BUILD_MODULE
#include <__msvc_int128.hpp>
#endif

#define BOOST_INT256_HAS_MSVC_INT128

#if _MSC_VER >= 1945
#define BOOST_INT256_BUILTIN_CONSTEXPR constexpr
#else
#define BOOST_INT256_BUILTIN_CONSTEXPR inline
#endif

namespace boost {
namespace int256 {
namespace detail {

// See the note above: skip the re-declaration in a module consumer.
#if !defined(BOOST_INT256_BUILD_MODULE) || defined(BOOST_INT256_INTERFACE_UNIT)

BOOST_INT256_TEST_EXPORT using builtin_i128 = std::_Signed128;
BOOST_INT256_TEST_EXPORT using builtin_u128 = std::_Unsigned128;

#endif

} // namespace detail
} // namespace int256
} // namespace boost

// Sidesteps an MSVC ambiguity between uint256's operator|/operator<< and
// std::_Unsigned128's hidden friends; must stay a sibling of int256, not top level
#if !defined(BOOST_INT256_BUILD_MODULE) || defined(BOOST_INT256_INTERFACE_UNIT)

namespace boost {
namespace int256_detail {

// Not constexpr before _MSC_VER 1945, hence BOOST_INT256_BUILTIN_CONSTEXPR rather than
// a bare constexpr, matching every other builtin128 touch in this library
BOOST_INT256_BUILTIN_CONSTEXPR std::_Unsigned128 builtin128_from_words(const unsigned long long hi, const unsigned long long lo) noexcept
{
    return (static_cast<std::_Unsigned128>(hi) << 64) | static_cast<std::_Unsigned128>(lo);
}

// Every other spot that shifts two already-builtin128-typed operands (a shift count)
// has the same ambiguity risk once any boost::int256::operator<</operator>> overload
// exists for a (library, builtin128) pair, for the same reason as builtin128_from_words
// above (finding F12). Routing through here, rather than trying to keep the call site's
// own operand types exact enough to dodge it, is the one fix that stays correct
// regardless of what else this library later adds
BOOST_INT256_BUILTIN_CONSTEXPR std::_Unsigned128 builtin128_shr_u(const std::_Unsigned128 v, const unsigned long long amount) noexcept
{
    return v >> amount;
}

BOOST_INT256_BUILTIN_CONSTEXPR std::_Signed128 builtin128_shr_i(const std::_Signed128 v, const unsigned long long amount) noexcept
{
    return v >> amount;
}

BOOST_INT256_BUILTIN_CONSTEXPR std::_Unsigned128 builtin128_shl_u(const std::_Unsigned128 v, const unsigned long long amount) noexcept
{
    return v << amount;
}

} // namespace int256_detail
} // namespace boost

#endif

#endif // builtin 128-bit detection

// Determine endianness. The word order of uint256 is fixed on every platform, so this
// is only consumed by the byte conversion functions
#if defined(_WIN32)

#define BOOST_INT256_ENDIAN_BIG_BYTE 0
#define BOOST_INT256_ENDIAN_LITTLE_BYTE 1

#elif defined(__BYTE_ORDER__)

#define BOOST_INT256_ENDIAN_BIG_BYTE (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define BOOST_INT256_ENDIAN_LITTLE_BYTE (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)

#else

#error Could not determine endian type. Please file an issue at https://github.com/cppalliance/int256 with your architecture

#endif // Determine endianness

// Is constant evaluated detection
#ifdef __cpp_lib_is_constant_evaluated
#  define BOOST_INT256_HAS_IS_CONSTANT_EVALUATED
#endif

#ifdef __has_builtin
#  if __has_builtin(__builtin_is_constant_evaluated)
#    define BOOST_INT256_HAS_BUILTIN_IS_CONSTANT_EVALUATED
#  endif
#endif

//
// MSVC also supports __builtin_is_constant_evaluated if it's recent enough:
//
#if defined(_MSC_FULL_VER) && (_MSC_FULL_VER >= 192528326)
#  define BOOST_INT256_HAS_BUILTIN_IS_CONSTANT_EVALUATED
#endif

//
// As does GCC-9:
//
#if defined(__GNUC__) && (__GNUC__ >= 9) && !defined(BOOST_INT256_HAS_BUILTIN_IS_CONSTANT_EVALUATED)
#  define BOOST_INT256_HAS_BUILTIN_IS_CONSTANT_EVALUATED
#endif

#if defined(BOOST_INT256_HAS_IS_CONSTANT_EVALUATED) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))
#  define BOOST_INT256_IS_CONSTANT_EVALUATED(x) std::is_constant_evaluated()
#elif defined(BOOST_INT256_HAS_BUILTIN_IS_CONSTANT_EVALUATED) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))
#  define BOOST_INT256_IS_CONSTANT_EVALUATED(x) __builtin_is_constant_evaluated()
#else
#  define BOOST_INT256_IS_CONSTANT_EVALUATED(x) false
#  define BOOST_INT256_NO_CONSTEVAL_DETECTION
#endif

// https://github.com/llvm/llvm-project/issues/55638
#if defined(__clang__) && __cplusplus > 202002L && __clang_major__ < 17
#  undef BOOST_INT256_IS_CONSTANT_EVALUATED
#  define BOOST_INT256_IS_CONSTANT_EVALUATED(x) false
#  define BOOST_INT256_NO_CONSTEVAL_DETECTION
#endif

#if defined(_MSC_VER)
#  define BOOST_INT256_FORCE_INLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#  define BOOST_INT256_FORCE_INLINE __attribute__((always_inline)) inline
#else
#  define BOOST_INT256_FORCE_INLINE inline
#endif

// MinGW defines the MSVC platform macros (_M_AMD64, _M_IX86, _M_ARM64) for source
// compatibility, but it provides the GNU intrinsics rather than the MSVC ones. Every
// guard selecting an MSVC-only intrinsic (_umul128, __umulh, _udiv128, _BitScan*,
// __popcnt*, ...) therefore has to exclude GNU-mode compilers with !defined(__GNUC__).
#ifdef __x86_64__

#ifndef BOOST_INT256_BUILD_MODULE
#  include <x86intrin.h>
#  include <emmintrin.h>
#  ifdef __AVX2__
#    include <immintrin.h>
#  endif
#  ifdef __BMI2__
#    include <bmi2intrin.h>
#  endif
#  ifdef __ADX__
#    include <adxintrin.h>
#  endif
#endif

#elif defined(_M_AMD64) && !defined(__GNUC__)

#ifndef BOOST_INT256_BUILD_MODULE
#  include <intrin.h>
#endif

#elif defined(__i386__)

#ifndef BOOST_INT256_BUILD_MODULE
#  ifdef __SSE2__
#    include <emmintrin.h>
#  endif
#endif

#elif defined(_M_IX86) && !defined(__GNUC__)

#ifndef BOOST_INT256_BUILD_MODULE
#  include <intrin.h>
#endif

#endif // Platform macros

// The add-with-carry and subtract-with-borrow intrinsics take an unsigned long long
// out-param, so every caller has to use unsigned long long locals. They do not exist
// on the CUDA or SYCL device targets.
#if (defined(__x86_64__) || (defined(_M_AMD64) && !defined(__GNUC__))) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)

#  ifdef __ADX__
#    define BOOST_INT256_ADD_CARRY _addcarryx_u64
#    define BOOST_INT256_SUB_BORROW _subborrow_u64
#  else
#    define BOOST_INT256_ADD_CARRY _addcarry_u64
#    define BOOST_INT256_SUB_BORROW _subborrow_u64
#  endif

#endif // Carry intrinsics

// Hardware 128-bit by 64-bit unsigned division via the x86-64 DIV instruction.
// Excluded on the CUDA and SYCL device passes (the device target is not x86-64)
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__)) && !defined(_MSC_VER) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)
#  define BOOST_INT256_HAS_X86_64_DIVQ
#  define BOOST_INT256_HAS_X86_64_MUL_ASM
#endif

// MSVC x64 schoolbook mul via _umul128 (or _mulx_u64 under /arch:AVX2) and the
// add-with-carry intrinsic. Same exclusions as the other MSVC-only intrinsics.
#if defined(_M_AMD64) && !defined(__GNUC__) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)
#  define BOOST_INT256_HAS_MSVC_MUL
#endif

// The same operation through the MSVC intrinsic
#if defined(_M_AMD64) && !defined(__GNUC__) && !defined(__clang__) && defined(_MSC_VER) && _MSC_VER >= 1920 && !defined(__CUDA_ARCH__)
#  define BOOST_INT256_HAS_MSVC_UDIV128
#endif

#if defined(BOOST_INT256_HAS_X86_64_DIVQ) || defined(BOOST_INT256_HAS_MSVC_UDIV128)
#  define BOOST_INT256_HAS_FAST_DIV128
#endif

// The builtin is only constexpr from clang-7 or GCC-10. __has_builtin reports these as
// available on the nvcc device pass too, but the underlying implementation is host-only
// there: calling either from a __host__ __device__ function draws nvcc #20011-D, and at
// runtime every device result silently comes back zero. Excluding __CUDA_ARCH__ forces
// the device pass onto the portable add_carry/sub_borrow chain instead (same fix Boost.
// Int128 applies to its own division and carry intrinsics under CUDA). SYCL's DPC++
// front end is clang-based and appears to lower these correctly on device, but every
// other intrinsic guard in this file excludes both device targets together, so this one
// does too rather than relying on that
#if defined(__has_builtin) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)
#  if __has_builtin(__builtin_sub_overflow) && ((defined(__clang__) && __clang_major__ >= 7) || (defined(__GNUC__) && __GNUC__ >= 10))
#    define BOOST_INT256_HAS_BUILTIN_SUB_OVERFLOW
#  endif
#  if __has_builtin(__builtin_add_overflow) && ((defined(__clang__) && __clang_major__ >= 7) || (defined(__GNUC__) && __GNUC__ >= 10))
#    define BOOST_INT256_HAS_BUILTIN_ADD_OVERFLOW
#  endif
// The carry chain builtins are never constexpr, so they are runtime only
#  if __has_builtin(__builtin_addcll) && __has_builtin(__builtin_subcll)
#    define BOOST_INT256_HAS_BUILTIN_ADDCLL
#  endif
#endif

#if defined(__cpp_if_constexpr) && __cpp_if_constexpr >= 201606L
#  define BOOST_INT256_HAS_IF_CONSTEXPR
#endif // if constexpr detection

#define BOOST_INT256_ASSERT(x) assert(x)
#define BOOST_INT256_ASSERT_MSG(expr, msg) assert((expr) && (msg))

#ifdef _MSC_VER
#  define BOOST_INT256_ASSUME(expr) __assume(expr)
#elif defined(__clang__)
#  define BOOST_INT256_ASSUME(expr) __builtin_assume(expr)
#elif defined(__GNUC__)
#  if __GNUC__ >= 5 && __GNUC__ < 13
#    define BOOST_INT256_ASSUME(expr) if (expr) {} else { __builtin_unreachable(); }
#  else
#    define BOOST_INT256_ASSUME(expr) __attribute__((assume(expr)))
#  endif
#elif defined(__has_cpp_attribute)
#  if __has_cpp_attribute(assume)
#    define BOOST_INT256_ASSUME(expr) [[assume(expr)]]
#  else
#    define BOOST_INT256_ASSUME(expr) BOOST_INT256_ASSERT(expr)
#  endif
#else
#  define BOOST_INT256_ASSUME(expr) BOOST_INT256_ASSERT(expr)
#endif

#if defined(__has_builtin)
#define BOOST_INT256_HAS_BUILTIN(x) __has_builtin(x)
#else
#define BOOST_INT256_HAS_BUILTIN(x) false
#endif

#if BOOST_INT256_HAS_BUILTIN(__builtin_expect)
#  define BOOST_INT256_LIKELY(x) __builtin_expect(x, 1)
#  define BOOST_INT256_UNLIKELY(x) __builtin_expect(x, 0)
#else
#  define BOOST_INT256_LIKELY(x) x
#  define BOOST_INT256_UNLIKELY(x) x
#endif

#if !defined(__cpp_if_constexpr) || (__cpp_if_constexpr < 201606L)
#  define BOOST_INT256_NO_CXX17_IF_CONSTEXPR
#endif

#ifndef BOOST_INT256_NO_CXX17_IF_CONSTEXPR
#  define BOOST_INT256_IF_CONSTEXPR if constexpr
#else
#  define BOOST_INT256_IF_CONSTEXPR if
#endif

#if defined(__GNUC__) || defined(__clang__)
#  define BOOST_INT256_UNREACHABLE __builtin_unreachable()
#elif defined(_MSC_VER)
#  define BOOST_INT256_UNREACHABLE __assume(0)
#else
#  define BOOST_INT256_UNREACHABLE std::abort()
#endif

// SIMD paths are only used at runtime, so they need constant evaluation detection to
// gate them, and they do not exist on the GPU device targets
#if !defined(BOOST_INT256_NO_SIMD) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION) && !defined(__CUDA_ARCH__) && !defined(__SYCL_DEVICE_ONLY__)

#  if defined(__AVX2__) && (defined(__x86_64__) || defined(__i386__) || defined(_M_AMD64) || defined(_M_IX86))
#    define BOOST_INT256_HAS_AVX2
#  endif

#  if defined(__SSE2__) || defined(_M_AMD64) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#    define BOOST_INT256_HAS_SSE2
#  endif

#endif // SIMD detection

// Detect if we can throw or not
// First check if the user said no explicitly
// Then check if it's been disabled elsewhere

#ifdef BOOST_INT256_DISABLE_EXCEPTIONS

#  define BOOST_INT256_THROW_EXCEPTION(expr)

#else

#  ifdef _MSC_VER
#    ifdef _CPPUNWIND
#      define BOOST_INT256_THROW_EXCEPTION(expr) throw expr;
#    else
#      define BOOST_INT256_THROW_EXCEPTION(expr)
#      define BOOST_INT256_DISABLE_EXCEPTIONS
#    endif
#  else
#    ifdef __EXCEPTIONS
#      define BOOST_INT256_THROW_EXCEPTION(expr) throw expr;
#    else
#      define BOOST_INT256_THROW_EXCEPTION(expr)
#      define BOOST_INT256_DISABLE_EXCEPTIONS
#    endif
#  endif

#endif // Exceptions

#if defined(__cpp_impl_three_way_comparison) && __cpp_impl_three_way_comparison >= 201907L && __has_include(<compare>)
#  define BOOST_INT256_HAS_SPACESHIP_OPERATOR
#  ifndef BOOST_INT256_BUILD_MODULE
#    include <compare>
#  endif
#endif

// GPU device support. CUDA is auto-detected via __CUDACC__ (opt-in with
// BOOST_INT256_ENABLE_CUDA). SYCL is fully opt-in via BOOST_INT256_ENABLE_SYCL;
// <sycl/sycl.hpp> must be included before <boost/int256.hpp> so SYCL_EXTERNAL exists.
#if defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA)
#  define BOOST_INT256_CUDA_ENABLED __host__ __device__
#  define BOOST_INT256_HAS_GPU_SUPPORT
#elif defined(BOOST_INT256_ENABLE_SYCL)
#  define BOOST_INT256_SYCL_ENABLED SYCL_EXTERNAL
#  define BOOST_INT256_HAS_GPU_SUPPORT
#endif

#ifndef BOOST_INT256_CUDA_ENABLED
#  define BOOST_INT256_CUDA_ENABLED
#endif
#ifndef BOOST_INT256_SYCL_ENABLED
#  define BOOST_INT256_SYCL_ENABLED
#endif

// Exactly one sub-macro is ever non-empty; expands to "__host__ __device__" (CUDA),
// "SYCL_EXTERNAL" (SYCL), or nothing (host).
#define BOOST_INT256_HOST_DEVICE BOOST_INT256_CUDA_ENABLED BOOST_INT256_SYCL_ENABLED

// C++23 <stdfloat> extended floating-point types
#if (__cplusplus > 202002L || (defined(_MSVC_LANG) && _MSVC_LANG > 202002L)) && !defined(BOOST_INT256_HAS_GPU_SUPPORT) && defined(__has_include)
#  if __has_include(<stdfloat>)
#    ifndef BOOST_INT256_BUILD_MODULE
#      include <stdfloat>
#    endif
#    define BOOST_INT256_HAS_STDFLOAT
#  endif
#endif

#endif // BOOST_INT256_DETAIL_CONFIG_HPP
// ===== END boost/int256/detail/config.hpp =====

namespace boost {
namespace int256 {

BOOST_INT256_EXPORT struct uint256;

// The signed type is a later addition; the declaration reserves the name so that the
// traits and the extended headers can be written against both from the start
BOOST_INT256_EXPORT struct int256;

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_FWD_HPP
// ===== END boost/int256/detail/fwd.hpp =====
// ===== BEGIN boost/int256/detail/uint256_imp.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_UINT256_IMP_HPP
#define BOOST_INT256_DETAIL_UINT256_IMP_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/fwd.hpp
// ===== BEGIN boost/int256/detail/traits.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_TRAITS_HPP
#define BOOST_INT256_DETAIL_TRAITS_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <type_traits>
#include <cstdint>

#endif

namespace boost {
namespace int256 {
namespace detail {

template <typename T>
struct signed_integer
{
    static constexpr bool value = (std::is_signed<T>::value && std::is_integral<T>::value)
    #ifdef BOOST_INT256_HAS_INT128
    || std::is_same<T, builtin_i128>::value;
    #else
    ;
    #endif
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_signed_integer_v = signed_integer<T>::value;

template <typename T>
struct unsigned_integer
{
    static constexpr bool value = (std::is_unsigned<T>::value && std::is_integral<T>::value)
    #ifdef BOOST_INT256_HAS_INT128
    || std::is_same<T, builtin_u128>::value;
    #else
    ;
    #endif
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_unsigned_integer_v = unsigned_integer<T>::value;

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_any_integer_v = signed_integer<T>::value || unsigned_integer<T>::value;

template <typename T>
struct floating_point
{
    static constexpr bool value = std::is_same<T, float>::value || std::is_same<T, double>::value
    #ifndef BOOST_INT256_HAS_GPU_SUPPORT
    || std::is_same<T, long double>::value
    #if defined(BOOST_INT256_HAS_STDFLOAT) && defined(__STDCPP_FLOAT16_T__)
    || std::is_same<T, std::float16_t>::value
    #endif
    #if defined(BOOST_INT256_HAS_STDFLOAT) && defined(__STDCPP_FLOAT32_T__)
    || std::is_same<T, std::float32_t>::value
    #endif
    #if defined(BOOST_INT256_HAS_STDFLOAT) && defined(__STDCPP_FLOAT64_T__)
    || std::is_same<T, std::float64_t>::value
    #endif
    #if defined(BOOST_INT256_HAS_STDFLOAT) && defined(__STDCPP_FLOAT128_T__)
    || std::is_same<T, std::float128_t>::value
    #endif
    #if defined(BOOST_INT256_HAS_STDFLOAT) && defined(__STDCPP_BFLOAT16_T__)
    || std::is_same<T, std::bfloat16_t>::value
    #endif
    ;
    #else
    ;
    #endif
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_floating_point_v = floating_point<T>::value;

// True only for a C++23 <stdfloat> types
template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_extended_floating_point_v = floating_point<T>::value
    && !std::is_same<T, float>::value && !std::is_same<T, double>::value && !std::is_same<T, long double>::value;

// The type integral promotion gives an operand of type T, which is the result type of a
// shift with T on the left. The rule depends on the rank of T and not only on its size, so
// long and char32_t differ where both are the width of an int; asking the compiler is exact
template <typename T>
struct promoted
{
    using type = decltype(+T{});
};

// Unary plus on a bool draws a warning from MSVC, and the answer is always int
template <>
struct promoted<bool>
{
    using type = int;
};

template <typename T>
using promoted_t = typename promoted<T>::type;

// Boost.Int128's uint128 and int128. This library never includes <boost/int128.hpp>
// itself: detail/int128_interop.hpp specializes this for both types only when that
// header was included first, so every Int128Type overload in this library stays inert otherwise
template <typename T>
struct int128_interop
{
    static constexpr bool value {false};
    static constexpr bool is_signed {false};
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_int128_interop_v = int128_interop<T>::value;

// The upper words of the 256-bit image of a Boost.Int128 value: all ones for a
// negative int128, and zero otherwise
template <typename Int128Type>
BOOST_INT256_HOST_DEVICE constexpr std::uint64_t int128_interop_fill(const Int128Type v) noexcept
{
    return int128_interop<Int128Type>::is_signed && (v.high >> 63U) != UINT64_C(0) ? UINT64_MAX : UINT64_C(0);
}

// Converts a 256-bit value to T. Under C++14 static_cast to a Boost.Int128 type is
// ambiguous with that type's own builtin 128-bit constructors, so it is built from the
// low words instead
template <typename T, typename Wide, std::enable_if_t<!is_int128_interop_v<T> || std::is_same<T, Wide>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr T convert_to(const Wide& v) noexcept
{
    return static_cast<T>(v);
}

template <typename T, typename Wide, std::enable_if_t<is_int128_interop_v<T> && !std::is_same<T, Wide>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr T convert_to(const Wide& v) noexcept
{
    return int128_interop<T>::from_words(v.words[1], v.words[0]);
}

// Decides if we can use a u32, u64 or builtin 128-bit implementation for some operations

#ifdef BOOST_INT256_HAS_INT128

template <typename T>
using evaluation_type_t = std::conditional_t<sizeof(T) <= sizeof(std::uint32_t), std::uint32_t,
                            std::conditional_t<sizeof(T) <= sizeof(std::uint64_t), std::uint64_t, builtin_u128>>;

#else

template <typename T>
using evaluation_type_t = std::conditional_t<sizeof(T) <= sizeof(std::uint32_t), std::uint32_t, std::uint64_t>;

#endif

} // namespace detail
} // namespace int256
} // namespace boost

#define BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<detail::is_signed_integer_v<SignedInteger>, bool> = true
#define BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<detail::is_unsigned_integer_v<UnsignedInteger>, bool> = true
#define BOOST_INT256_DEFAULTED_INTEGER_CONCEPT typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer>, bool> = true
#define BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT typename Float, std::enable_if_t<detail::is_floating_point_v<Float>, bool> = true

#define BOOST_INT256_SIGNED_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<detail::is_signed_integer_v<SignedInteger>, bool>
#define BOOST_INT256_UNSIGNED_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<detail::is_unsigned_integer_v<UnsignedInteger>, bool>
#define BOOST_INT256_INTEGER_CONCEPT typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer>, bool>
#define BOOST_INT256_FLOATING_POINT_CONCEPT typename Float, std::enable_if_t<detail::is_floating_point_v<Float>, bool>

#define BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT typename Int128Type, std::enable_if_t<detail::is_int128_interop_v<Int128Type>, bool> = true
#define BOOST_INT256_INT128_INTEROP_CONCEPT typename Int128Type, std::enable_if_t<detail::is_int128_interop_v<Int128Type>, bool>

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

#define BOOST_INT256_DEFAULTED_SIGNED_128BIT_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<std::is_same<SignedInteger, detail::builtin_i128>::value, bool> = true
#define BOOST_INT256_DEFAULTED_UNSIGNED_128BIT_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<std::is_same<UnsignedInteger, detail::builtin_u128>::value, bool> = true
#define BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT typename Integer, std::enable_if_t<std::is_same<Integer, detail::builtin_u128>::value || std::is_same<Integer, detail::builtin_i128>::value, bool> = true

#define BOOST_INT256_SIGNED_128BIT_INTEGER_CONCEPT typename SignedInteger, std::enable_if_t<std::is_same<SignedInteger, detail::builtin_i128>::value, bool>
#define BOOST_INT256_UNSIGNED_128BIT_INTEGER_CONCEPT typename UnsignedInteger, std::enable_if_t<std::is_same<UnsignedInteger, detail::builtin_u128>::value, bool>
#define BOOST_INT256_128BIT_INTEGER_CONCEPT typename Integer, std::enable_if_t<std::is_same<Integer, detail::builtin_u128>::value || std::is_same<Integer, detail::builtin_i128>::value, bool>

#endif

#endif // BOOST_INT256_DETAIL_TRAITS_HPP
// ===== END boost/int256/detail/traits.hpp =====
// ===== BEGIN boost/int256/detail/constants.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_CONSTANTS_HPP
#define BOOST_INT256_DETAIL_CONSTANTS_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>
#include <limits>

#endif

namespace boost {
namespace int256 {
namespace detail {

BOOST_INT256_INLINE_CONSTEXPR std::uint64_t low_word_mask {(std::numeric_limits<std::uint64_t>::max)()};

// 2^64 exactly, as a T. Every supported floating point type holds it exactly
template <typename T>
BOOST_INT256_INLINE_CONSTEXPR T offset_value_v = static_cast<T>(18446744073709551616.0); // UINT64_MAX + 1 as a double

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_CONSTANTS_HPP
// ===== END boost/int256/detail/constants.hpp =====
// ===== BEGIN boost/int256/detail/clz.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_CLZ_HPP
#define BOOST_INT256_DETAIL_CLZ_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <limits>
#include <cstdint>

#endif

namespace boost {
namespace int256 {
namespace detail {

// The whole impl namespace is exported when building the module for testing so
// the low-level bit helpers can be exercised directly; it is an ordinary
// namespace in every other build.
BOOST_INT256_TEST_EXPORT namespace impl {

#if !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

// See: http://graphics.stanford.edu/~seander/bithacks.html#IntegerLogDeBruijn
BOOST_INT256_INLINE_CONSTEXPR int index64[64] = {
    0, 47,  1, 56, 48, 27,  2, 60,
    57, 49, 41, 37, 28, 16,  3, 61,
    54, 58, 35, 52, 50, 42, 21, 44,
    38, 32, 29, 23, 17, 11,  4, 62,
    46, 55, 26, 59, 40, 36, 15, 53,
    34, 51, 20, 43, 31, 22, 10, 45,
    25, 39, 14, 33, 19, 30,  9, 24,
    13, 18,  8, 12,  7,  6,  5, 63
};

#endif

BOOST_INT256_HOST_DEVICE constexpr int bit_scan_reverse(std::uint64_t bb) noexcept
{
    #if defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA)

    constexpr int index64[64] = {
        0, 47,  1, 56, 48, 27,  2, 60,
        57, 49, 41, 37, 28, 16,  3, 61,
        54, 58, 35, 52, 50, 42, 21, 44,
        38, 32, 29, 23, 17, 11,  4, 62,
        46, 55, 26, 59, 40, 36, 15, 53,
        34, 51, 20, 43, 31, 22, 10, 45,
        25, 39, 14, 33, 19, 30,  9, 24,
        13, 18,  8, 12,  7,  6,  5, 63
    };

    #endif

    constexpr auto debruijn64 {UINT64_C(0x03f79d71b4cb0a89)};

    BOOST_INT256_ASSUME(bb != 0); // LCOV_EXCL_LINE

    bb |= bb >> 1;
    bb |= bb >> 2;
    bb |= bb >> 4;
    bb |= bb >> 8;
    bb |= bb >> 16;
    bb |= bb >> 32;

    return index64[(bb * debruijn64) >> 58];
}

#if !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

BOOST_INT256_INLINE_CONSTEXPR int countl_mod37[37] = {
    32, 31, 6, 30, 9, 5, 0, 29,
    16, 8, 2, 4, 21, 0, 19, 28,
    25, 15, 0, 7, 10, 1, 17, 3,
    22, 20, 26, 0, 11, 18, 23,
    27, 12, 24, 13, 14, 0
};

#endif

BOOST_INT256_HOST_DEVICE constexpr int backup_countl_impl(std::uint32_t x) noexcept
{
    #if defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA)

    constexpr int countl_mod37[37] = {
        32, 31, 6, 30, 9, 5, 0, 29,
        16, 8, 2, 4, 21, 0, 19, 28,
        25, 15, 0, 7, 10, 1, 17, 3,
        22, 20, 26, 0, 11, 18, 23,
        27, 12, 24, 13, 14, 0
    };

    #endif

    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;

    return countl_mod37[x % 37];
}

#if BOOST_INT256_HAS_BUILTIN(__builtin_clz) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

constexpr int countl_impl(unsigned int x) noexcept
{
    return x ? __builtin_clz(x) : std::numeric_limits<unsigned int>::digits;
}

constexpr int countl_impl(unsigned long x) noexcept
{
    return x ? __builtin_clzl(x) : std::numeric_limits<unsigned long>::digits;
}

constexpr int countl_impl(unsigned long long x) noexcept
{
    return x ? __builtin_clzll(x) : std::numeric_limits<unsigned long long>::digits;
}

#elif (defined(_M_AMD64) || defined(_M_ARM64)) && !defined(__GNUC__) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

constexpr int countl_impl(std::uint32_t x) noexcept
{
    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        return backup_countl_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanReverse(&r, x))
        {
            return 31 - static_cast<int>(r);
        }
        else
        {
            return 32;
        }
    }
}

constexpr int countl_impl(std::uint64_t x) noexcept
{
    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        return x ? bit_scan_reverse(x) ^ 63 : std::numeric_limits<std::uint64_t>::digits; // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanReverse64(&r, x))
        {
            return 63 - static_cast<int>(r);
        }
        else
        {
            return 64;
        }
    }
}

#elif defined(_M_IX86) && !defined(__GNUC__) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

constexpr int countl_impl(std::uint32_t x) noexcept
{
    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        return backup_countl_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanReverse(&r, x))
        {
            return 31 - static_cast<int>(r);
        }
        else
        {
            return 32;
        }
    }
}

BOOST_INT256_HOST_DEVICE constexpr int countl_impl(std::uint64_t x) noexcept
{
    return x ? bit_scan_reverse(x) ^ 63 : std::numeric_limits<std::uint64_t>::digits;
}

#else

template <typename T>
BOOST_INT256_HOST_DEVICE constexpr int countl_impl(T x) noexcept
{
    return x ? bit_scan_reverse(static_cast<std::uint64_t>(x)) ^ 63 : std::numeric_limits<T>::digits;
}

BOOST_INT256_HOST_DEVICE constexpr int countl_impl(std::uint32_t x) noexcept
{
    return backup_countl_impl(x);
}

#endif

} // namespace impl

// Number of leading zero bits of a 32-bit or 64-bit word
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr int countl_zero(T x) noexcept
{
    static_assert(std::numeric_limits<T>::is_integer && !std::numeric_limits<T>::is_signed,
                  "Can only count with unsigned integers");

    return impl::countl_impl(x);
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_CLZ_HPP
// ===== END boost/int256/detail/clz.hpp =====
// ===== BEGIN boost/int256/detail/common_add.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_COMMON_ADD_HPP
#define BOOST_INT256_DETAIL_COMMON_ADD_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/fwd.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>

#endif

// The overflow builtins and the carry-chain builtins keep loops over the four word types
// scalar on x86-64, because GCC and Clang only vectorize a carry that is spelled as a plain
// comparison. GCC before 14 does not turn that comparison back into adc/sbb inside loops, so
// it keeps the old paths. On ARM64 NEON holds only one 128-bit value per register and
// vectorizing a 256-bit add across many values loses to the scalar adc chain
#if defined(__x86_64__) && !defined(_WIN32) && (defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 14))
#  define BOOST_INT256_HAS_VECTORIZABLE_ADD
#endif

namespace boost {
namespace int256 {
namespace detail {

// Carry out of a + b, where sum = a + b. GCC only emits adc for the comparison against the
// sum, while Clang scalarizes that same comparison when it vectorizes with AVX2 but handles
// the comparison of the inputs well
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t
add_carry_word(const std::uint64_t a, const std::uint64_t b, const std::uint64_t sum) noexcept
{
    #ifdef __clang__

    static_cast<void>(sum);
    return static_cast<std::uint64_t>(~a < b);

    #else

    static_cast<void>(b);
    return static_cast<std::uint64_t>(sum < a);

    #endif
}

// Borrow out of a - b, where difference = a - b
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t
sub_borrow_word(const std::uint64_t a, const std::uint64_t b, const std::uint64_t difference) noexcept
{
    static_cast<void>(b);
    return static_cast<std::uint64_t>(difference > a);
}

// One word of an add-with-carry chain. carry_in must be 0 or 1 and the result is 0 or 1,
// so the two partial carries can never both be set. The overflow builtins are constexpr
// from clang 7 and GCC 10, which is what the macro certifies, so this needs no gate
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t
add_carry(const std::uint64_t a, const std::uint64_t b, const std::uint64_t carry_in, std::uint64_t& out) noexcept
{
    #ifdef BOOST_INT256_HAS_BUILTIN_ADD_OVERFLOW

    std::uint64_t sum {};
    const auto first_carry {static_cast<std::uint64_t>(__builtin_add_overflow(a, b, &sum))};
    const auto second_carry {static_cast<std::uint64_t>(__builtin_add_overflow(sum, carry_in, &out))};

    return first_carry + second_carry;

    #else

    const std::uint64_t sum {a + b};
    const std::uint64_t first_carry {static_cast<std::uint64_t>(sum < a)};
    const std::uint64_t total {sum + carry_in};

    out = total;

    return first_carry + static_cast<std::uint64_t>(total < sum);

    #endif
}

// One word of a subtract-with-borrow chain, with the same 0 or 1 contract
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t
sub_borrow(const std::uint64_t a, const std::uint64_t b, const std::uint64_t borrow_in, std::uint64_t& out) noexcept
{
    #ifdef BOOST_INT256_HAS_BUILTIN_SUB_OVERFLOW

    std::uint64_t difference {};
    const auto first_borrow {static_cast<std::uint64_t>(__builtin_sub_overflow(a, b, &difference))};
    const auto second_borrow {static_cast<std::uint64_t>(__builtin_sub_overflow(difference, borrow_in, &out))};

    return first_borrow + second_borrow;

    #else

    const std::uint64_t difference {a - b};
    const std::uint64_t first_borrow {static_cast<std::uint64_t>(a < b)};
    const std::uint64_t total {difference - borrow_in};

    out = total;

    return first_borrow + static_cast<std::uint64_t>(difference < borrow_in);

    #endif
}

// The word functions are templates so that this header does not need the complete
// definition of uint256; T is deduced as uint256 at every call site.
//
// Each has a runtime only fast path.
//
// The x86-64 carry intrinsics (_addcarry_u64 and friends) take a pointer out-parameter of type
// unsigned long long, so the chain has to run through an array of them. On GCC and Clang that
// array is materialized on the stack, which costs more than it saves because the overflow
// builtins already lower the portable chain to one add plus three adc in registers. They are
// therefore only used where the overflow builtins do not exist, which today means MSVC on x64.
//
// The Clang carry builtins are free of that problem and produce the same code as the overflow
// builtins for the addition and a much shorter sbb chain for the subtraction, so they are used
// wherever they exist. Constant evaluation always runs the portable chain

// Full 256-bit addition, modulo 2^256
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr T add_words(const T& lhs, const T& rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    // Comparison carries: intermediate carry can be 0, 1, or 2. The (sum < partial) form
    // still works for a carry-in of 2, and this is the spelling AVX2 loops vectorize
    const auto s0 {lhs.words[0] + rhs.words[0]};
    const auto c0 {add_carry_word(lhs.words[0], rhs.words[0], s0)};

    const auto ab1 {lhs.words[1] + rhs.words[1]};
    const auto s1 {ab1 + c0};
    const auto c1 {add_carry_word(lhs.words[1], rhs.words[1], ab1) + static_cast<std::uint64_t>(s1 < ab1)};

    const auto ab2 {lhs.words[2] + rhs.words[2]};
    const auto s2 {ab2 + c1};
    const auto c2 {add_carry_word(lhs.words[2], rhs.words[2], ab2) + static_cast<std::uint64_t>(s2 < ab2)};

    const auto ab3 {lhs.words[3] + rhs.words[3]};
    const auto s3 {ab3 + c2};

    return T{s3, s2, s1, s0};

    #elif defined(BOOST_INT256_ADD_CARRY) && !defined(BOOST_INT256_HAS_BUILTIN_ADD_OVERFLOW) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long r[4] {};
        unsigned char carry {};

        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[0], rhs.words[0], &r[0]);
        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[1], rhs.words[1], &r[1]);
        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[2], rhs.words[2], &r[2]);
        BOOST_INT256_ADD_CARRY(carry, lhs.words[3], rhs.words[3], &r[3]);

        return T{static_cast<std::uint64_t>(r[3]), static_cast<std::uint64_t>(r[2]),
                 static_cast<std::uint64_t>(r[1]), static_cast<std::uint64_t>(r[0])};
    }

    #elif defined(BOOST_INT256_HAS_BUILTIN_ADDCLL) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long carry {};
        const auto r0 {__builtin_addcll(lhs.words[0], rhs.words[0], carry, &carry)};
        const auto r1 {__builtin_addcll(lhs.words[1], rhs.words[1], carry, &carry)};
        const auto r2 {__builtin_addcll(lhs.words[2], rhs.words[2], carry, &carry)};
        const auto r3 {__builtin_addcll(lhs.words[3], rhs.words[3], carry, &carry)};

        return T{static_cast<std::uint64_t>(r3), static_cast<std::uint64_t>(r2),
                 static_cast<std::uint64_t>(r1), static_cast<std::uint64_t>(r0)};
    }

    #endif

    #if !defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    std::uint64_t r0 {};
    std::uint64_t r1 {};
    std::uint64_t r2 {};
    std::uint64_t r3 {};

    auto carry {add_carry(lhs.words[0], rhs.words[0], UINT64_C(0), r0)};
    carry = add_carry(lhs.words[1], rhs.words[1], carry, r1);
    carry = add_carry(lhs.words[2], rhs.words[2], carry, r2);
    add_carry(lhs.words[3], rhs.words[3], carry, r3);

    return T{r3, r2, r1, r0};

    #endif
}

// 256-bit plus one word
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr T add_words(const T& lhs, const std::uint64_t rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    const auto s0 {lhs.words[0] + rhs};
    const auto c0 {add_carry_word(lhs.words[0], rhs, s0)};
    const auto s1 {lhs.words[1] + c0};
    const auto c1 {static_cast<std::uint64_t>(s1 < c0)};
    const auto s2 {lhs.words[2] + c1};
    const auto c2 {static_cast<std::uint64_t>(s2 < c1)};
    const auto s3 {lhs.words[3] + c2};

    return T{s3, s2, s1, s0};

    #elif defined(BOOST_INT256_ADD_CARRY) && !defined(BOOST_INT256_HAS_BUILTIN_ADD_OVERFLOW) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long r[4] {};
        unsigned char carry {};

        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[0], rhs, &r[0]);
        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[1], 0ULL, &r[1]);
        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[2], 0ULL, &r[2]);
        BOOST_INT256_ADD_CARRY(carry, lhs.words[3], 0ULL, &r[3]);

        return T{static_cast<std::uint64_t>(r[3]), static_cast<std::uint64_t>(r[2]),
                 static_cast<std::uint64_t>(r[1]), static_cast<std::uint64_t>(r[0])};
    }

    #endif

    #if !defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    std::uint64_t r0 {};
    std::uint64_t r1 {};
    std::uint64_t r2 {};
    std::uint64_t r3 {};

    auto carry {add_carry(lhs.words[0], rhs, UINT64_C(0), r0)};
    carry = add_carry(lhs.words[1], UINT64_C(0), carry, r1);
    carry = add_carry(lhs.words[2], UINT64_C(0), carry, r2);
    add_carry(lhs.words[3], UINT64_C(0), carry, r3);

    return T{r3, r2, r1, r0};

    #endif
}

// Full 256-bit subtraction, modulo 2^256
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr T sub_words(const T& lhs, const T& rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    const auto d0 {lhs.words[0] - rhs.words[0]};
    const auto b0 {sub_borrow_word(lhs.words[0], rhs.words[0], d0)};

    const auto ab1 {lhs.words[1] - rhs.words[1]};
    const auto bb1 {sub_borrow_word(lhs.words[1], rhs.words[1], ab1)};
    const auto d1 {ab1 - b0};
    const auto b1 {bb1 + static_cast<std::uint64_t>(d1 > ab1)};

    const auto ab2 {lhs.words[2] - rhs.words[2]};
    const auto bb2 {sub_borrow_word(lhs.words[2], rhs.words[2], ab2)};
    const auto d2 {ab2 - b1};
    const auto b2 {bb2 + static_cast<std::uint64_t>(d2 > ab2)};

    const auto ab3 {lhs.words[3] - rhs.words[3]};
    const auto d3 {ab3 - b2};

    return T{d3, d2, d1, d0};

    #elif defined(BOOST_INT256_SUB_BORROW) && !defined(BOOST_INT256_HAS_BUILTIN_SUB_OVERFLOW) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long r[4] {};
        unsigned char borrow {};

        borrow = BOOST_INT256_SUB_BORROW(borrow, lhs.words[0], rhs.words[0], &r[0]);
        borrow = BOOST_INT256_SUB_BORROW(borrow, lhs.words[1], rhs.words[1], &r[1]);
        borrow = BOOST_INT256_SUB_BORROW(borrow, lhs.words[2], rhs.words[2], &r[2]);
        BOOST_INT256_SUB_BORROW(borrow, lhs.words[3], rhs.words[3], &r[3]);

        return T{static_cast<std::uint64_t>(r[3]), static_cast<std::uint64_t>(r[2]),
                 static_cast<std::uint64_t>(r[1]), static_cast<std::uint64_t>(r[0])};
    }

    #elif defined(BOOST_INT256_HAS_BUILTIN_ADDCLL) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long borrow {};
        const auto r0 {__builtin_subcll(lhs.words[0], rhs.words[0], borrow, &borrow)};
        const auto r1 {__builtin_subcll(lhs.words[1], rhs.words[1], borrow, &borrow)};
        const auto r2 {__builtin_subcll(lhs.words[2], rhs.words[2], borrow, &borrow)};
        const auto r3 {__builtin_subcll(lhs.words[3], rhs.words[3], borrow, &borrow)};

        return T{static_cast<std::uint64_t>(r3), static_cast<std::uint64_t>(r2),
                 static_cast<std::uint64_t>(r1), static_cast<std::uint64_t>(r0)};
    }

    #endif

    #if !defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    std::uint64_t r0 {};
    std::uint64_t r1 {};
    std::uint64_t r2 {};
    std::uint64_t r3 {};

    auto borrow {sub_borrow(lhs.words[0], rhs.words[0], UINT64_C(0), r0)};
    borrow = sub_borrow(lhs.words[1], rhs.words[1], borrow, r1);
    borrow = sub_borrow(lhs.words[2], rhs.words[2], borrow, r2);
    sub_borrow(lhs.words[3], rhs.words[3], borrow, r3);

    return T{r3, r2, r1, r0};

    #endif
}

// 256-bit minus one word
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr T sub_words(const T& lhs, const std::uint64_t rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    const auto d0 {lhs.words[0] - rhs};
    const auto b0 {sub_borrow_word(lhs.words[0], rhs, d0)};
    const auto d1 {lhs.words[1] - b0};
    const auto b1 {static_cast<std::uint64_t>(d1 > lhs.words[1])};
    const auto d2 {lhs.words[2] - b1};
    const auto b2 {static_cast<std::uint64_t>(d2 > lhs.words[2])};
    const auto d3 {lhs.words[3] - b2};

    return T{d3, d2, d1, d0};

    #elif defined(BOOST_INT256_SUB_BORROW) && !defined(BOOST_INT256_HAS_BUILTIN_SUB_OVERFLOW) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long r[4] {};
        unsigned char borrow {};

        borrow = BOOST_INT256_SUB_BORROW(borrow, lhs.words[0], rhs, &r[0]);
        borrow = BOOST_INT256_SUB_BORROW(borrow, lhs.words[1], 0ULL, &r[1]);
        borrow = BOOST_INT256_SUB_BORROW(borrow, lhs.words[2], 0ULL, &r[2]);
        BOOST_INT256_SUB_BORROW(borrow, lhs.words[3], 0ULL, &r[3]);

        return T{static_cast<std::uint64_t>(r[3]), static_cast<std::uint64_t>(r[2]),
                 static_cast<std::uint64_t>(r[1]), static_cast<std::uint64_t>(r[0])};
    }

    #endif

    #if !defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    std::uint64_t r0 {};
    std::uint64_t r1 {};
    std::uint64_t r2 {};
    std::uint64_t r3 {};

    auto borrow {sub_borrow(lhs.words[0], rhs, UINT64_C(0), r0)};
    borrow = sub_borrow(lhs.words[1], UINT64_C(0), borrow, r1);
    borrow = sub_borrow(lhs.words[2], UINT64_C(0), borrow, r2);
    sub_borrow(lhs.words[3], UINT64_C(0), borrow, r3);

    return T{r3, r2, r1, r0};

    #endif
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_COMMON_ADD_HPP
// ===== END boost/int256/detail/common_add.hpp =====
// ===== BEGIN boost/int256/detail/common_shift.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_COMMON_SHIFT_HPP
#define BOOST_INT256_DETAIL_COMMON_SHIFT_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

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
// ===== END boost/int256/detail/common_shift.hpp =====
// ===== BEGIN boost/int256/detail/common_mul.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_COMMON_MUL_HPP
#define BOOST_INT256_DETAIL_COMMON_MUL_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/fwd.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_add.hpp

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
// ===== END boost/int256/detail/common_mul.hpp =====
// ===== BEGIN boost/int256/detail/common_div.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_COMMON_DIV_HPP
#define BOOST_INT256_DETAIL_COMMON_DIV_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/fwd.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/clz.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_add.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_mul.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>
#include <cstddef>

#endif

namespace boost {
namespace int256 {
namespace detail {

#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wassume"
#endif

// Portable 128-bit by 64-bit unsigned division producing a 64-bit quotient and remainder.
// This is the classic Hacker's Delight divlu (two 32-bit digit steps over 64-bit words).
// Precondition: u1 < d so the quotient is guaranteed to fit in 64 bits. It is constexpr-safe
// and serves as the fallback for udiv_2by1 on every target without a hardware 128/64 divide.
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t divlu(std::uint64_t u1, std::uint64_t u0, std::uint64_t d, std::uint64_t& r) noexcept
{
    constexpr std::uint64_t b {UINT64_C(1) << 32U}; // Number base (2^32)

    BOOST_INT256_ASSUME(u1 < d); // LCOV_EXCL_LINE

    // D.1: normalize so that the divisor's most significant bit is set
    const auto s {countl_zero(d)};
    d <<= s;

    const auto vn1 {d >> 32U};
    const auto vn0 {d & UINT32_MAX};

    // Shift the dividend left by s. The (64 - s) shift is undefined when s == 0, so guard it.
    const auto un32 {s == 0 ? u1 : ((u1 << s) | (u0 >> (64 - s)))};
    const auto un10 {u0 << s};

    const auto un1 {un10 >> 32U};
    const auto un0 {un10 & UINT32_MAX};

    // First quotient digit
    auto q1 {un32 / vn1};
    auto rhat {un32 - (q1 * vn1)};

    while (q1 >= b || (q1 * vn0) > ((b * rhat) + un1))
    {
        --q1;
        rhat += vn1;
        if (rhat >= b)
        {
            break;
        }
    }

    const auto un21 {(un32 * b) + un1 - (q1 * d)};

    // Second quotient digit
    auto q0 {un21 / vn1};
    rhat = un21 - (q0 * vn1);

    while (q0 >= b || (q0 * vn0) > ((b * rhat) + un0))
    {
        --q0;
        rhat += vn1;
        if (rhat >= b)
        {
            break;
        }
    }

    // The remainder is shifted back down by the normalization amount
    r = ((un21 * b) + un0 - (q0 * d)) >> s;
    return (q1 * b) + q0;
}

#if defined(BOOST_INT256_HAS_X86_64_DIVQ)

// Inline asm cannot appear in a constexpr function body before C++20, so the x86-64 DIV
// instruction is wrapped in a non-constexpr helper that udiv_2by1 only calls at runtime.
BOOST_INT256_FORCE_INLINE std::uint64_t udiv_2by1_divq(const std::uint64_t u1, const std::uint64_t u0, const std::uint64_t d, std::uint64_t& r) noexcept
{
    std::uint64_t q {};
    __asm__("divq %[d]" : "=a"(q), "=d"(r) : [d] "r"(d), "a"(u0), "d"(u1) : "cc");
    return q;
}

#endif // BOOST_INT256_HAS_X86_64_DIVQ

// Divides the 128-bit value (u1:u0) by d, returning a 64-bit quotient and the true remainder.
// Precondition: u1 < d. Mirrors common_mul.hpp umul: a hardware instruction at runtime where
// one exists, and the portable divlu in constant evaluation and everywhere else.
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t udiv_2by1(const std::uint64_t u1, const std::uint64_t u0, const std::uint64_t d, std::uint64_t& r) noexcept
{
    BOOST_INT256_ASSUME(u1 < d); // LCOV_EXCL_LINE

    #if defined(BOOST_INT256_HAS_FAST_DIV128) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(u1))
    {
        #if defined(BOOST_INT256_HAS_X86_64_DIVQ)

        return udiv_2by1_divq(u1, u0, d, r);

        #else

        return _udiv128(u1, u0, d, &r);

        #endif
    }

    #endif

    return divlu(u1, u0, d, r);
}

#ifndef BOOST_INT256_NO_CONSTEVAL_DETECTION

// Moller and Granlund, "Improved Division by Invariant Integers" (2010), algorithms 2 to 6.
// These replace the per-word hardware division of Algorithm D with multiplications against a
// precomputed reciprocal. They are runtime only, so constant evaluation always runs Algorithm D

// Precomputes the reciprocal v of the normalized one word divisor d, d >= 2^63, such that
// floor((2^128 - 1) / d) = 2^64 + v. Algorithm 2, evaluated with one 128/64 division: the
// dividend's high word ~d is below d because d >= 2^63, which is the udiv_2by1 precondition
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE std::uint64_t mg_reciprocal_2by1(const std::uint64_t d) noexcept
{
    std::uint64_t ignored {};
    return udiv_2by1(~d, UINT64_MAX, d, ignored);
}

// One 2-by-1 word division step: (u1:u0) / d with the precomputed reciprocal v, returning the
// one word quotient and writing the remainder to r. Algorithm 4.
// Preconditions: d >= 2^63 and u1 < d. Every intermediate is modulo 2^64 by design
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE std::uint64_t mg_udiv_2by1(const std::uint64_t u1, const std::uint64_t u0,
                                                                             const std::uint64_t d, const std::uint64_t v,
                                                                             std::uint64_t& r) noexcept
{
    // (q1:q0) = v * u1 + (u1:u0), then one more on the high word
    std::uint64_t q1 {};
    auto q0 {umul(v, u1, q1)};

    const auto carry {add_carry(q0, u0, UINT64_C(0), q0)};
    q1 += u1 + carry + UINT64_C(1);

    auto remainder {u0 - q1 * d};

    // First correction, taken about half the time
    if (remainder > q0)
    {
        --q1;
        remainder += d;
    }

    // Second correction, rare
    if (BOOST_INT256_UNLIKELY(remainder >= d))
    {
        ++q1;                       // LCOV_EXCL_LINE
        remainder -= d;             // LCOV_EXCL_LINE
    }

    r = remainder;

    return q1;
}

// 256/64 division through four chained 2-by-1 steps against a single reciprocal. This replaces
// four software divlu calls with one, plus two multiplications per word, which is the whole
// point of the reciprocal on targets without a hardware 128/64 divide
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE void mg_divide_1word(const T& lhs, const std::uint64_t divisor,
                                                                       T& quotient, std::uint64_t& remainder) noexcept
{
    BOOST_INT256_ASSUME(divisor != 0); // LCOV_EXCL_LINE

    const auto s {static_cast<unsigned>(countl_zero(divisor))};
    const auto complement {64U - s};
    const bool needs_shift {s > 0U};

    const auto d {divisor << s};
    const auto v {mg_reciprocal_2by1(d)};

    // The normalized dividend is one word wider, and that word is below 2^s <= d, which is
    // the precondition of the first step. Normalizing both operands leaves the quotient
    // unchanged and scales the remainder by 2^s
    const auto u0 {needs_shift ? (lhs.words[0] << s) : lhs.words[0]};
    const auto u1 {needs_shift ? ((lhs.words[1] << s) | (lhs.words[0] >> complement)) : lhs.words[1]};
    const auto u2 {needs_shift ? ((lhs.words[2] << s) | (lhs.words[1] >> complement)) : lhs.words[2]};
    const auto u3 {needs_shift ? ((lhs.words[3] << s) | (lhs.words[2] >> complement)) : lhs.words[3]};

    auto r {needs_shift ? (lhs.words[3] >> complement) : UINT64_C(0)};

    std::uint64_t q[4] {};
    q[3] = mg_udiv_2by1(r, u3, d, v, r);
    q[2] = mg_udiv_2by1(r, u2, d, v, r);
    q[1] = mg_udiv_2by1(r, u1, d, v, r);
    q[0] = mg_udiv_2by1(r, u0, d, v, r);

    quotient = T{q[3], q[2], q[1], q[0]};
    remainder = r >> s;
}

// Precomputes the reciprocal v of the normalized two word divisor (d1:d0), d1 >= 2^63, such
// that floor((2^192 - 1) / d) = 2^64 + v
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE std::uint64_t mg_reciprocal_3by2(const std::uint64_t d1, const std::uint64_t d0) noexcept
{
    // ~d1 < d1 because d1 >= 2^63, which is the udiv_2by1 precondition
    std::uint64_t ignored {};
    auto v {udiv_2by1(~d1, UINT64_MAX, d1, ignored)};

    auto p {d1 * v + d0};
    if (p < d0)
    {
        --v;
        if (p >= d1)
        {
            --v;
            p -= d1;
        }
        p -= d1;
    }

    std::uint64_t t_hi {};
    const auto t_lo {umul(v, d0, t_hi)};

    const auto p_sum {p + t_hi};
    if (p_sum < p)
    {
        --v;
        if (p_sum > d1 || (p_sum == d1 && t_lo >= d0))
        {
            --v;
        }
    }

    return v;
}

// One 3-by-2 word division step: (u2:u1:u0) / (d1:d0) with the reciprocal v, returning the
// one word quotient and writing the two word remainder to (r1:r0).
// Preconditions: d1 >= 2^63 and (u2:u1) < (d1:d0)
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE std::uint64_t mg_div_3by2(const std::uint64_t u2, const std::uint64_t u1, const std::uint64_t u0,
                                                                            const std::uint64_t d1, const std::uint64_t d0, const std::uint64_t v,
                                                                            std::uint64_t& r1, std::uint64_t& r0) noexcept
{
    // (q1:q0) = u2 * v + (u2:u1)
    std::uint64_t q1 {};
    auto q0 {umul(u2, v, q1)};

    const auto low_sum {q0 + u1};
    q1 += u2 + static_cast<std::uint64_t>(low_sum < q0);
    q0 = low_sum;

    // (rem1:rem0) = (u1 - q1 * d1 : u0) - q1 * d0 - d
    const auto estimate_hi {u1 - q1 * d1};

    std::uint64_t t_hi {};
    const auto t_lo {umul(q1, d0, t_hi)};

    std::uint64_t rem0 {};
    std::uint64_t rem1 {};
    auto borrow {sub_borrow(u0, t_lo, UINT64_C(0), rem0)};
    borrow = sub_borrow(estimate_hi, t_hi, borrow, rem1);
    borrow = sub_borrow(rem0, d0, UINT64_C(0), rem0);
    sub_borrow(rem1, d1, borrow, rem1);

    auto quotient {q1 + UINT64_C(1)};

    // First correction, taken about half the time
    if (rem1 >= q0)
    {
        --quotient;

        const auto carry {add_carry(rem0, d0, UINT64_C(0), rem0)};
        add_carry(rem1, d1, carry, rem1);
    }

    // Second correction, rare
    if (BOOST_INT256_UNLIKELY(rem1 > d1 || (rem1 == d1 && rem0 >= d0)))
    {
        ++quotient;                                                     // LCOV_EXCL_LINE

        const auto carry {sub_borrow(rem0, d0, UINT64_C(0), rem0)};     // LCOV_EXCL_LINE
        sub_borrow(rem1, d1, carry, rem1);                              // LCOV_EXCL_LINE
    }

    r1 = rem1;
    r0 = rem0;

    return quotient;
}

// 256/128 division through three chained 3-by-2 steps. Normalizing the dividend into five
// words means the top two words are always below the normalized divisor, so no input is
// rejected and the caller never has to fall back
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE void mg_divide_2word(const T& lhs, const std::uint64_t divisor_high, const std::uint64_t divisor_low,
                                                                       T& quotient, T& remainder) noexcept
{
    BOOST_INT256_ASSUME(divisor_high != 0); // LCOV_EXCL_LINE

    const auto s {static_cast<unsigned>(countl_zero(divisor_high))};
    const auto complement {64U - s};
    const bool needs_shift {s > 0U};

    const auto d1 {needs_shift ? ((divisor_high << s) | (divisor_low >> complement)) : divisor_high};
    const auto d0 {needs_shift ? (divisor_low << s) : divisor_low};

    std::uint64_t un[5] {};
    un[0] = needs_shift ? (lhs.words[0] << s) : lhs.words[0];
    un[1] = needs_shift ? ((lhs.words[1] << s) | (lhs.words[0] >> complement)) : lhs.words[1];
    un[2] = needs_shift ? ((lhs.words[2] << s) | (lhs.words[1] >> complement)) : lhs.words[2];
    un[3] = needs_shift ? ((lhs.words[3] << s) | (lhs.words[2] >> complement)) : lhs.words[3];
    un[4] = needs_shift ? (lhs.words[3] >> complement) : UINT64_C(0);

    const auto v {mg_reciprocal_3by2(d1, d0)};

    // The quotient of a 256-bit value by a divisor of at least 2^64 needs at most three words
    const auto q2 {mg_div_3by2(un[4], un[3], un[2], d1, d0, v, un[3], un[2])};
    const auto q1 {mg_div_3by2(un[3], un[2], un[1], d1, d0, v, un[2], un[1])};
    const auto q0 {mg_div_3by2(un[2], un[1], un[0], d1, d0, v, un[1], un[0])};

    quotient = T{UINT64_C(0), q2, q1, q0};

    remainder = needs_shift ? T{UINT64_C(0), UINT64_C(0), un[1] >> s, (un[0] >> s) | (un[1] << complement)}
                            : T{UINT64_C(0), UINT64_C(0), un[1], un[0]};
}

#endif // BOOST_INT256_NO_CONSTEVAL_DETECTION

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4127) // Pre C++17 the need_remainder branch is a constant condition
#endif

// 256/32 -> 256-bit quotient and 64-bit remainder by eight chained 64/32 divides. This is the
// narrow path for targets without a hardware 128/64 divide, where a 64/64 divide of a value
// that fits in 32 bits is the cheapest primitive available
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr void half_word_div(const T& lhs, const std::uint32_t rhs, T& quotient, std::uint64_t& remainder) noexcept
{
    BOOST_INT256_ASSUME(rhs != 0); // LCOV_EXCL_LINE

    const std::uint64_t divisor {rhs};
    std::uint64_t r {};
    std::uint64_t q[4] {};

    for (int i {3}; i >= 0; --i)
    {
        const auto word {lhs.words[i]};

        r = (r << 32U) | (word >> 32U);
        const auto q_hi {r / divisor};
        r %= divisor;

        r = (r << 32U) | (word & UINT32_MAX);
        const auto q_lo {r / divisor};
        r %= divisor;

        q[i] = (q_hi << 32U) | q_lo;
    }

    quotient = T{q[3], q[2], q[1], q[0]};
    remainder = r;
}

// The one word divisor tier. Four chained udiv_2by1 calls, where the running remainder is
// always below the divisor, which is exactly the udiv_2by1 precondition.
//
// The runtime choice is measured per target (1e6 divisions of a four word dividend, -O2):
//
//                            arm64 real   i386 emulated   arm32 emulated
//   four chained udiv_2by1     34.8 ns        336 ns          592 ns
//   reciprocal (2-by-1 MG)     13.7 ns        347 ns          567 ns
//   half_word_div, 32-bit d      6.3 ns        302 ns         1639 ns
//
// So where there is no hardware 128/64 divide the four software divisions dominate and the
// Moller and Granlund reciprocal, which needs only one, replaces them. A divisor that fits in
// 32 bits goes to the eight 64/32 divides of half_word_div instead, but only where a 64-bit
// division is a single instruction: on 32-bit ARM it is a library call, which makes that path
// three times slower than the reciprocal. On the targets with a hardware 128/64 divide
// (x86-64 divq, MSVC _udiv128) the chained form is already four instructions and is left
// alone. Constant evaluation always runs the chained form
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr void one_word_div(const T& lhs, const std::uint64_t rhs, T& quotient) noexcept
{
    BOOST_INT256_ASSUME(rhs != 0); // LCOV_EXCL_LINE

    #if !defined(BOOST_INT256_HAS_FAST_DIV128) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(rhs))
    {
        std::uint64_t ignored {};

        #if !defined(__arm__) && !defined(__thumb__) && !defined(_M_ARM)

        if (rhs <= UINT32_MAX)
        {
            half_word_div(lhs, static_cast<std::uint32_t>(rhs), quotient, ignored);
            return;
        }

        #endif

        mg_divide_1word(lhs, rhs, quotient, ignored);
        return;
    }

    #endif

    std::uint64_t r {};
    std::uint64_t q[4] {};

    q[3] = udiv_2by1(r, lhs.words[3], rhs, r);
    q[2] = udiv_2by1(r, lhs.words[2], rhs, r);
    q[1] = udiv_2by1(r, lhs.words[1], rhs, r);
    q[0] = udiv_2by1(r, lhs.words[0], rhs, r);

    quotient = T{q[3], q[2], q[1], q[0]};
}

// The same division, keeping the 64-bit remainder
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr void one_word_div(const T& lhs, const std::uint64_t rhs, T& quotient, std::uint64_t& remainder) noexcept
{
    BOOST_INT256_ASSUME(rhs != 0); // LCOV_EXCL_LINE

    #if !defined(BOOST_INT256_HAS_FAST_DIV128) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(rhs))
    {
        // See the note on the three way runtime choice above
        #if !defined(__arm__) && !defined(__thumb__) && !defined(_M_ARM)

        if (rhs <= UINT32_MAX)
        {
            half_word_div(lhs, static_cast<std::uint32_t>(rhs), quotient, remainder);
            return;
        }

        #endif

        mg_divide_1word(lhs, rhs, quotient, remainder);
        return;
    }

    #endif

    std::uint64_t r {};
    std::uint64_t q[4] {};

    q[3] = udiv_2by1(r, lhs.words[3], rhs, r);
    q[2] = udiv_2by1(r, lhs.words[2], rhs, r);
    q[1] = udiv_2by1(r, lhs.words[1], rhs, r);
    q[0] = udiv_2by1(r, lhs.words[0], rhs, r);

    quotient = T{q[3], q[2], q[1], q[0]};
    remainder = r;
}

// See: The Art of Computer Programming Volume 2 (Seminumerical algorithms) section 4.3.1
// Algorithm D: Division of non-negative integers, on 64-bit words.
//
// Divides the m word dividend u by the n word divisor v (m >= n >= 2, v[n - 1] != 0) and writes
// the m - n + 1 word quotient to q. With need_remainder the n word remainder is left in u[0..n-1]
// and the words above it are cleared, otherwise u is scratch. u needs one word more than m for
// the normalization, which is why it is five words wide.
// GCC 5 through 7 report a false -Warray-bounds on the normalization loops once this is
// inlined at -O3, even though the loop bounds are capped by the asserted shape
#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ <= 7
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Warray-bounds"
#endif

template <bool need_remainder>
BOOST_INT256_HOST_DEVICE constexpr void knuth_divide(std::uint64_t (&u)[5], const std::size_t m,
                                                     const std::uint64_t (&v)[4], const std::size_t n,
                                                     std::uint64_t (&q)[4]) noexcept
{
    BOOST_INT256_ASSERT_MSG(n >= 2U && m >= n && m <= 4U, "Algorithm D operand shape");

    q[0] = UINT64_C(0);
    q[1] = UINT64_C(0);
    q[2] = UINT64_C(0);
    q[3] = UINT64_C(0);

    // D.1: normalize so the top word of the divisor has its most significant bit set.
    // The complementary shift is only taken when s is non-zero, since a shift by 64 is undefined
    const auto s {static_cast<unsigned>(countl_zero(v[n - 1U]))};
    const auto complement {64U - s};
    const bool needs_shift {s > 0U};

    std::uint64_t un[5] {};
    std::uint64_t vn[4] {};

    for (std::size_t i {n - 1U}; i > 0U; --i)
    {
        vn[i] = needs_shift ? ((v[i] << s) | (v[i - 1U] >> complement)) : v[i];
    }
    vn[0] = needs_shift ? (v[0] << s) : v[0];

    un[m] = needs_shift ? (u[m - 1U] >> complement) : UINT64_C(0);
    for (std::size_t i {m - 1U}; i > 0U; --i)
    {
        un[i] = needs_shift ? ((u[i] << s) | (u[i - 1U] >> complement)) : u[i];
    }
    un[0] = needs_shift ? (u[0] << s) : u[0];

    // D.2: loop over the quotient words, most significant first
    for (std::size_t j {m - n}; j != static_cast<std::size_t>(-1); --j)
    {
        // D.3: estimate one quotient word from the top two words of the running remainder.
        // The normalization guarantees un[j + n] <= vn[n - 1]; when they are equal the true
        // estimate is 2^64 and is clamped, which leaves a remainder that can exceed one word
        std::uint64_t qhat {};
        std::uint64_t rhat {};
        bool rhat_overflow {false};

        if (un[j + n] < vn[n - 1U])
        {
            qhat = udiv_2by1(un[j + n], un[j + n - 1U], vn[n - 1U], rhat);
        }
        else
        {
            qhat = UINT64_MAX;
            rhat = un[j + n - 1U] + vn[n - 1U];
            rhat_overflow = rhat < un[j + n - 1U];
        }

        // Refine the estimate against the second divisor word. Knuth's theorem B bounds the
        // top word estimate by q + 2, and this brings it down to at most one too large, which
        // the add-back below corrects. At most two iterations run
        if (!rhat_overflow)
        {
            std::uint64_t product_hi {};
            auto product_lo {umul(qhat, vn[n - 2U], product_hi)};

            while (product_hi > rhat || (product_hi == rhat && product_lo > un[j + n - 2U]))
            {
                --qhat;
                rhat += vn[n - 1U];

                const bool rhat_carry {rhat < vn[n - 1U]};
                product_lo = umul(qhat, vn[n - 2U], product_hi);

                if (rhat_carry)
                {
                    break;
                }
            }
        }

        // D.4: multiply and subtract qhat * vn from the running remainder
        std::uint64_t borrow {};
        std::uint64_t carry {};

        for (std::size_t i {}; i < n; ++i)
        {
            std::uint64_t product_hi {};
            const auto product_lo {umul(qhat, vn[i], product_hi)};

            std::uint64_t subtrahend {};
            const auto product_carry {add_carry(product_lo, carry, UINT64_C(0), subtrahend)};
            carry = product_hi + product_carry;

            std::uint64_t difference {};
            borrow = sub_borrow(un[j + i], subtrahend, borrow, difference);
            un[j + i] = difference;
        }

        std::uint64_t top {};
        const auto top_borrow {sub_borrow(un[j + n], carry, borrow, top)};
        un[j + n] = top;

        // D.5 and D.6: a borrow out of the top word means qhat was one too large, so the
        // divisor is added back. The probability of this branch is about 2^-64
        if (BOOST_INT256_UNLIKELY(top_borrow != UINT64_C(0)))
        {
            --qhat;                                                     // LCOV_EXCL_LINE

            std::uint64_t add_back_carry {};                            // LCOV_EXCL_LINE
            for (std::size_t i {}; i < n; ++i)                          // LCOV_EXCL_LINE
            {                                                           // LCOV_EXCL_LINE
                std::uint64_t sum {};                                   // LCOV_EXCL_LINE
                add_back_carry = add_carry(un[j + i], vn[i], add_back_carry, sum); // LCOV_EXCL_LINE
                un[j + i] = sum;                                        // LCOV_EXCL_LINE
            }                                                           // LCOV_EXCL_LINE

            // The carry out cancels the borrow taken above
            un[j + n] += add_back_carry;                                // LCOV_EXCL_LINE
        }

        q[j] = qhat;
    }

    // D.8: unnormalize the remainder. Only the modulo case needs it
    BOOST_INT256_IF_CONSTEXPR (need_remainder)
    {
        if (needs_shift)
        {
            for (std::size_t i {}; i + 1U < n; ++i)
            {
                u[i] = (un[i] >> s) | (un[i + 1U] << complement);
            }
            u[n - 1U] = un[n - 1U] >> s;
        }
        else
        {
            for (std::size_t i {}; i < n; ++i)
            {
                u[i] = un[i];
            }
        }

        // Anything above the remainder is zero
        for (std::size_t i {n}; i < m; ++i)
        {
            u[i] = UINT64_C(0);
        }
    }
}

#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ <= 7
#  pragma GCC diagnostic pop
#endif

namespace impl {

// Number of significant 64-bit words of a 256-bit value, 0 only for zero
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::size_t significant_words(const T& x) noexcept
{
    return x.words[3] != UINT64_C(0) ? 4U :
           x.words[2] != UINT64_C(0) ? 3U :
           x.words[1] != UINT64_C(0) ? 2U :
           x.words[0] != UINT64_C(0) ? 1U : 0U;
}

// lhs < rhs on the words alone, so that this header does not depend on the operators
template <typename T>
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr bool less_than_words(const T& lhs, const T& rhs) noexcept
{
    return lhs.words[3] != rhs.words[3] ? lhs.words[3] < rhs.words[3] :
           lhs.words[2] != rhs.words[2] ? lhs.words[2] < rhs.words[2] :
           lhs.words[1] != rhs.words[1] ? lhs.words[1] < rhs.words[1] :
                                          lhs.words[0] < rhs.words[0];
}

// The multi-word tier of the dispatcher: Algorithm D over the words of lhs and rhs
template <bool need_remainder, typename T>
BOOST_INT256_HOST_DEVICE constexpr void knuth_divide_words(const T& lhs, const T& rhs, const std::size_t m, const std::size_t n,
                                                           T& quotient, T& remainder) noexcept
{
    std::uint64_t u[5] {lhs.words[0], lhs.words[1], lhs.words[2], lhs.words[3], UINT64_C(0)};
    const std::uint64_t v[4] {rhs.words[0], rhs.words[1], rhs.words[2], rhs.words[3]};
    std::uint64_t q[4] {};

    knuth_divide<need_remainder>(u, m, v, n, q);

    quotient = T{q[3], q[2], q[1], q[0]};

    BOOST_INT256_IF_CONSTEXPR (need_remainder)
    {
        remainder = T{u[3], u[2], u[1], u[0]};
    }
    else
    {
        static_cast<void>(remainder);
    }
}

} // namespace impl

// The general 256/256 division. The quotient is always written; the remainder only when
// need_remainder is true, since computing it costs cycles that a plain division does not need.
// Three tiers: a one word divisor divides word by word, a two word divisor takes the
// Moller and Granlund reciprocal path at runtime, and everything else runs Algorithm D
template <bool need_remainder, typename T>
BOOST_INT256_HOST_DEVICE constexpr void divide(const T& lhs, const T& rhs, T& quotient, T& remainder) noexcept
{
    BOOST_INT256_ASSERT_MSG(impl::significant_words(rhs) != 0U, "Division by 0");

    if (impl::less_than_words(lhs, rhs))
    {
        quotient = T{};

        BOOST_INT256_IF_CONSTEXPR (need_remainder)
        {
            remainder = lhs;
        }
        else
        {
            static_cast<void>(remainder);
        }

        return;
    }

    const auto n {impl::significant_words(rhs)};

    // n == 0 is division by zero (asserted above). Sending it here too keeps GCC's
    // -Warray-bounds from following a zero word divisor into Algorithm D at -O3
    if (n <= 1U)
    {
        // one_word_div owns the whole one word tier: the hardware 128/64 divide where there is
        // one, and otherwise the reciprocal or the half word chain, whichever the target measures
        // faster. Constant evaluation runs the chained udiv_2by1 there
        std::uint64_t word_remainder {};

        one_word_div(lhs, rhs.words[0], quotient, word_remainder);

        BOOST_INT256_IF_CONSTEXPR (need_remainder)
        {
            remainder = T{UINT64_C(0), UINT64_C(0), UINT64_C(0), word_remainder};
        }
        else
        {
            static_cast<void>(remainder);
        }

        return;
    }

    #ifndef BOOST_INT256_NO_CONSTEVAL_DETECTION

    if (n == 2U && !BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        mg_divide_2word(lhs, rhs.words[1], rhs.words[0], quotient, remainder);
        return;
    }

    #endif

    impl::knuth_divide_words<need_remainder>(lhs, rhs, impl::significant_words(lhs), n, quotient, remainder);
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

#if defined(__clang__)
#  pragma clang diagnostic pop
#endif

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_COMMON_DIV_HPP
// ===== END boost/int256/detail/common_div.hpp =====
// ===== BEGIN boost/int256/detail/float_conversion.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_FLOAT_CONVERSION_HPP
#define BOOST_INT256_DETAIL_FLOAT_CONVERSION_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/constants.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/clz.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>
#include <cstddef>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int256 {
namespace detail {

// 2^exp as a T, exactly, for 0 <= exp <= 255. Splitting at every 2^64 keeps each factor
// inside the range of an exact conversion from a 64-bit integer, so no rounding happens here.
// Only the taken branch is evaluated, so the shift counts are always in range
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T exact_power_of_two(const int exp) noexcept
{
    return exp < 64  ? static_cast<T>(UINT64_C(1) << exp) :
           exp < 128 ? static_cast<T>(UINT64_C(1) << (exp - 64)) * offset_value_v<T> :
           exp < 192 ? static_cast<T>(UINT64_C(1) << (exp - 128)) * offset_value_v<T> * offset_value_v<T>
                     : static_cast<T>(UINT64_C(1) << (exp - 192)) * offset_value_v<T> * offset_value_v<T> * offset_value_v<T>;
}

// A significand of 64 bits or more holds each word exactly, and holds the scaled high word
// exactly as well, so the addition is the only rounding. For the single format widths, x87
// 80-bit (64) and IEEE binary128 (113), that makes the two term form exact. IBM double-double
// (106) also takes this path: correct rounding is not well defined for a format that is a sum
// of two doubles, and the two term form lands closer to the exact value than the compiler's
// own conversion does
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T two_word_to_float_impl(const std::uint64_t high, const std::uint64_t low,
                                                           std::true_type) noexcept
{
    return static_cast<T>(high) * offset_value_v<T> + static_cast<T>(low);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4127) // conditional expression is constant
#endif

// float and double cannot hold the high word or the sum exactly, so high * 2^64 + low rounds
// as many as three times and lands up to one ulp away from the correctly rounded result.
// Round the 128-bit value to exactly digits bits here instead, once, then apply an exact
// power of two. See the note on ties in the body
//
// The two BOOST_INT256_IF_CONSTEXPR blocks below fold away completely for float and
// double: max_exponent is 128 and 1024 for them, well above the 64/128 thresholds, so
// this compiles to exactly the same code it always has for those two types, with the
// narrow, checked path (needed only by a type as narrow as std::float16_t, whose
// largest finite value is 65504) contributing nothing. Every scale factor on that path
// is checked against numeric_limits<T>::max_exponent before it is ever materialized as
// a T, so a value too large for it overflows to +infinity exactly the way a builtin
// conversion does, rather than building an out of range floating-point constant, which
// is undefined behavior and not a constant expression
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T two_word_to_float_impl(const std::uint64_t high, const std::uint64_t low,
                                                           std::false_type) noexcept
{
    constexpr int digits {std::numeric_limits<T>::digits};

    if (high == UINT64_C(0))
    {
        BOOST_INT256_IF_CONSTEXPR (std::numeric_limits<T>::max_exponent < 64)
        {
            if (low == UINT64_C(0))
            {
                return T{0};
            }

            const auto shift_lo {static_cast<unsigned>(countl_zero(low))};
            const auto bit_length_lo {64 - static_cast<int>(shift_lo)};

            if (bit_length_lo > std::numeric_limits<T>::max_exponent)
            {
                return std::numeric_limits<T>::infinity();
            }

            // low fits in digits bits exactly (no bit below the top bit_length_lo bits
            // is ever set), so a single int to float conversion is already correctly
            // rounded and, thanks to the check above, always in range
            if (bit_length_lo <= digits)
            {
                return static_cast<T>(low);
            }

            constexpr int residue_bits_lo {64 - digits};
            const std::uint64_t residue_mask_lo {(UINT64_C(1) << residue_bits_lo) - UINT64_C(1)};
            const std::uint64_t halfway_lo {UINT64_C(1) << (residue_bits_lo - 1)};

            const auto norm {low << shift_lo};
            const auto significand_lo {norm >> residue_bits_lo};
            const auto residue_lo {norm & residue_mask_lo};

            const bool round_up_lo {residue_lo > halfway_lo ||
                                    (residue_lo == halfway_lo && (significand_lo & UINT64_C(1)) != UINT64_C(0))};

            const auto rounded_lo {significand_lo + (round_up_lo ? UINT64_C(1) : UINT64_C(0))};

            // bit_length_lo > digits here, so this exponent is always strictly positive
            return static_cast<T>(rounded_lo) * exact_power_of_two<T>(bit_length_lo - digits);
        }

        // Anything below 2^64 is one conversion the compiler already rounds correctly,
        // and T's range covers it (this branch is unreachable otherwise)
        return static_cast<T>(low);
    }

    // Normalize so bit 127 of the pair is set, which puts the significand at the top of the
    // high word. high is non-zero here, so the distance is always less than 64
    const auto shift {static_cast<unsigned>(countl_zero(high))};

    BOOST_INT256_IF_CONSTEXPR (std::numeric_limits<T>::max_exponent < 128)
    {
        if (128 - static_cast<int>(shift) > std::numeric_limits<T>::max_exponent)
        {
            return std::numeric_limits<T>::infinity();
        }
    }

    constexpr int residue_bits {64 - digits};
    constexpr std::uint64_t residue_mask {(UINT64_C(1) << residue_bits) - UINT64_C(1)};
    constexpr std::uint64_t halfway {UINT64_C(1) << (residue_bits - 1)};

    const auto norm_high {shift == 0U ? high : ((high << shift) | (low >> (64U - shift)))};
    const auto norm_low {shift == 0U ? low : (low << shift)};

    const auto significand {norm_high >> residue_bits};
    const auto residue {norm_high & residue_mask};

    // Round to nearest, ties to even. The discarded part is residue * 2^64 + norm_low, so it
    // is above the halfway point when residue is, and it is exactly the halfway point only
    // when residue equals halfway and every lower bit is clear
    const bool round_up {residue > halfway ||
                         (residue == halfway && (norm_low != UINT64_C(0) || (significand & UINT64_C(1)) != UINT64_C(0)))};

    const auto rounded {significand + (round_up ? UINT64_C(1) : UINT64_C(0))};

    // rounded holds digits bits, or digits + 1 when it carried, in which case it is a power of
    // two. Either way the conversion and the scaling are exact, so the product is the value
    // rounded exactly once. bit_length > digits always here (bit_length >= 65, and digits < 64
    // is this overload's precondition), so the exponent is always strictly positive
    return static_cast<T>(rounded) * exact_power_of_two<T>(static_cast<int>(64U - shift) + residue_bits);
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

// Converts the 128-bit value (high, low) to T, correctly rounded to nearest with ties to even
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T two_word_to_float(const std::uint64_t high, const std::uint64_t low) noexcept
{
    return two_word_to_float_impl<T>(high, low,
                                     std::integral_constant<bool, (std::numeric_limits<T>::digits >= 64)>{});
}

// Values of at least 2^128 whose significand is narrower than one word (float and double).
// The top 64 bits are converted in one correctly rounded step and then scaled by an exact
// power of two. Everything below them only decides ties, so it is folded into the low bit,
// which is discarded by that conversion; the injection turns a tie into a round up and can
// never turn a round down into a tie because the value below a tie is odd
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T wide_to_float_narrow_significand(const std::uint64_t (&words)[4], const std::size_t top) noexcept
{
    static_assert(std::numeric_limits<T>::digits <= 62, "At least two bits have to be discarded");

    const auto shift {static_cast<unsigned>(countl_zero(words[top]))};
    const auto bit_length {static_cast<int>(64U * top) + 64 - static_cast<int>(shift)};

    // Every value this wide is above the largest finite T when T is a float
    if (bit_length > std::numeric_limits<T>::max_exponent)
    {
        return std::numeric_limits<T>::infinity();
    }

    auto significand {shift == 0U ? words[top] : ((words[top] << shift) | (words[top - 1U] >> (64U - shift)))};

    std::uint64_t rest {shift == 0U ? words[top - 1U] : (words[top - 1U] << shift)};
    for (std::size_t i {}; i + 1U < top; ++i)
    {
        rest |= words[i];
    }

    if (rest != UINT64_C(0))
    {
        significand |= UINT64_C(1);
    }

    return static_cast<T>(significand) * exact_power_of_two<T>(bit_length - 64);
}

// Values of at least 2^128 whose significand is at least one word wide (x87 long double,
// IEEE binary128, IBM double-double). The top 128 bits are converted with the exact two term
// form, whose single addition is the only rounding, and the sticky bit is folded in as above
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T wide_to_float_wide_significand(const std::uint64_t (&words)[4], const std::size_t top) noexcept
{
    static_assert(std::numeric_limits<T>::digits >= 64 && std::numeric_limits<T>::digits <= 126,
                  "The significand has to be one to two words wide");

    const auto shift {static_cast<unsigned>(countl_zero(words[top]))};

    const auto significand_high {shift == 0U ? words[top] : ((words[top] << shift) | (words[top - 1U] >> (64U - shift)))};
    auto significand_low {shift == 0U ? words[top - 1U] : ((words[top - 1U] << shift) | (words[top - 2U] >> (64U - shift)))};

    std::uint64_t rest {shift == 0U ? words[top - 2U] : (words[top - 2U] << shift)};
    for (std::size_t i {}; i + 2U < top; ++i)
    {
        rest |= words[i];
    }

    if (rest != UINT64_C(0))
    {
        significand_low |= UINT64_C(1);
    }

    // Weight of bit 0 of the retained 128 bits
    const auto exponent {static_cast<int>(64U * (top - 1U)) - static_cast<int>(shift)};

    return (static_cast<T>(significand_high) * offset_value_v<T> + static_cast<T>(significand_low)) *
           exact_power_of_two<T>(exponent);
}

template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T wide_to_float_impl(const std::uint64_t (&words)[4], const std::size_t top,
                                                        std::true_type) noexcept
{
    return wide_to_float_wide_significand<T>(words, top);
}

template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T wide_to_float_impl(const std::uint64_t (&words)[4], const std::size_t top,
                                                        std::false_type) noexcept
{
    return wide_to_float_narrow_significand<T>(words, top);
}

// Converts a 256-bit value to T, correctly rounded to nearest with ties to even
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T unsigned_words_to_float(const std::uint64_t (&words)[4]) noexcept
{
    if ((words[3] | words[2]) == UINT64_C(0))
    {
        return two_word_to_float<T>(words[1], words[0]);
    }

    return wide_to_float_impl<T>(words, words[3] != UINT64_C(0) ? 3U : 2U,
                                 std::integral_constant<bool, (std::numeric_limits<T>::digits >= 64)>{});
}

// Converts a 256-bit two's complement value to T, correctly rounded to nearest with ties
// to even. The magnitude is negated (NOT then add one, with the carry rippled across all
// four words) rather than composed from the raw words directly, which gives an exact result
// for the minimum value: its magnitude is exactly 2^255, so unsigned_words_to_float never
// has to represent anything a 256-bit unsigned magnitude cannot
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr T signed_words_to_float(const std::uint64_t (&words)[4]) noexcept
{
    if ((words[3] >> 63) == UINT64_C(0))
    {
        return unsigned_words_to_float<T>(words);
    }

    std::uint64_t magnitude[4] {};
    std::uint64_t carry {UINT64_C(1)};

    for (std::size_t i {}; i < 4U; ++i)
    {
        const auto complemented {~words[i]};
        const auto sum {complemented + carry};
        carry = sum < complemented ? UINT64_C(1) : UINT64_C(0);
        magnitude[i] = sum;
    }

    return -unsigned_words_to_float<T>(magnitude);
}

// The other direction: a value in [0, 2^64) truncated toward zero into a 64-bit word.
// A cast straight to an unsigned type takes the compiler's unsigned conversion path, which
// subtracts 2^63 and puts the top bit back afterwards. Clang 7 emits that subtraction inside the
// window where it has already set the x87 control word to single precision, so an 80-bit long
// double loses every significand bit past the 24th. Splitting at 2^63 here keeps both conversions
// inside the signed range, where the conversion is one instruction on every compiler
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr std::uint64_t float_to_uint64(const T value) noexcept
{
    constexpr T two_63 {static_cast<T>(UINT64_C(1) << 63)};

    // value - two_63 is exact: it is a multiple of the ulp of value, and it is below 2^63
    return value < two_63
           ? static_cast<std::uint64_t>(static_cast<std::int64_t>(value))
           : static_cast<std::uint64_t>(static_cast<std::int64_t>(value - two_63)) | (UINT64_C(1) << 63);
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_FLOAT_CONVERSION_HPP
// ===== END boost/int256/detail/float_conversion.hpp =====

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int256 {

// The word order is fixed on every platform: words[0] is the least significant.
// The type is deliberately not over-aligned, so that it stays usable in a std::vector
// under C++14 and does not draw MSVC C4324
BOOST_INT256_EXPORT struct uint256
{
    std::uint64_t words[4] {};

    // Defaulted basic construction. These stay plain constexpr because NVCC rejects
    // an execution space annotation on an implicitly defaulted member (#20012-D)
    constexpr uint256() noexcept = default;
    constexpr uint256(const uint256&) noexcept = default;
    constexpr uint256(uint256&&) noexcept = default;
    constexpr uint256& operator=(const uint256&) noexcept = default;
    constexpr uint256& operator=(uint256&&) noexcept = default;

    // Bit copy, defined in detail/conversions.hpp once both types are complete
    BOOST_INT256_HOST_DEVICE constexpr uint256(const int256& v) noexcept;

    // Most significant word first, matching the (high, low) idiom of Boost.Int128
    BOOST_INT256_HOST_DEVICE constexpr uint256(const std::uint64_t w3, const std::uint64_t w2,
                                               const std::uint64_t w1, const std::uint64_t w0) noexcept :
        words {w0, w1, w2, w3} {}

    template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256(const SignedInteger v) noexcept :
        words {static_cast<std::uint64_t>(v),
               v < 0 ? UINT64_MAX : UINT64_C(0),
               v < 0 ? UINT64_MAX : UINT64_C(0),
               v < 0 ? UINT64_MAX : UINT64_C(0)} {}

    template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256(const UnsignedInteger v) noexcept :
        words {static_cast<std::uint64_t>(v), UINT64_C(0), UINT64_C(0), UINT64_C(0)} {}

    #if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

    // Every shift of a builtin 128-bit value takes an exactly typed right operand. On MSVC
    // builtin_u128 is the class std::_Unsigned128, so with the converting constructor below in
    // scope `builtin_u128 >> int` is ambiguous between std::operator>> and this type's operators.
    // The shift and the v < 0 sign test are both routed through the isolated-namespace helpers
    // (see config.hpp) on MSVC, once uint256 also has an exact match operator<</operator>> for
    // (uint256, builtin128): a plain infix here would then also be ambiguous (finding F12)
    #ifdef BOOST_INT256_HAS_MSVC_INT128

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256(const detail::builtin_i128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(boost::int256_detail::builtin128_shr_u(static_cast<detail::builtin_u128>(v), 64)),
               v < static_cast<detail::builtin_i128>(0) ? UINT64_MAX : UINT64_C(0),
               v < static_cast<detail::builtin_i128>(0) ? UINT64_MAX : UINT64_C(0)} {}

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256(const detail::builtin_u128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(boost::int256_detail::builtin128_shr_u(v, 64)),
               UINT64_C(0),
               UINT64_C(0)} {}

    #else

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256(const detail::builtin_i128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(static_cast<detail::builtin_u128>(v) >> static_cast<detail::builtin_u128>(64)),
               v < 0 ? UINT64_MAX : UINT64_C(0),
               v < 0 ? UINT64_MAX : UINT64_C(0)} {}

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256(const detail::builtin_u128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(v >> static_cast<detail::builtin_u128>(64)),
               UINT64_C(0),
               UINT64_C(0)} {}

    #endif // BOOST_INT256_HAS_MSVC_INT128

    #endif // BOOST_INT256_HAS_INT128

    // Boost.Int128's uint128 and int128, behaving exactly as the builtin 128-bit
    // constructors above. Only viable once <boost/int128.hpp> has been included before
    // this library (see detail/int128_interop.hpp)
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256(const Int128Type v) noexcept :
        words {v.low, v.high, detail::int128_interop_fill(v), detail::int128_interop_fill(v)} {}

    // NaN and negative values give 0, anything at or above 2^256 saturates, and everything
    // else is truncated toward zero
    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256(Float f) noexcept;

    // Integer conversion operators
    BOOST_INT256_HOST_DEVICE explicit constexpr operator bool() const noexcept
    {
        return (words[0] | words[1] | words[2] | words[3]) != UINT64_C(0);
    }

    template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr operator SignedInteger() const noexcept { return static_cast<SignedInteger>(words[0]); }

    #ifdef _MSC_VER
    #  pragma warning(push)
    #  pragma warning(disable:4127)
    #endif

    template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr operator UnsignedInteger() const noexcept
    {
        BOOST_INT256_IF_CONSTEXPR (std::is_same<UnsignedInteger, bool>::value)
        {
            return static_cast<UnsignedInteger>((words[0] | words[1] | words[2] | words[3]) != UINT64_C(0));
        }
        else
        {
            return static_cast<UnsignedInteger>(words[0]);
        }
    }

    #ifdef _MSC_VER
    #  pragma warning(pop)
    #endif

    #if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR operator detail::builtin_i128() const noexcept
    {
        return static_cast<detail::builtin_i128>((static_cast<detail::builtin_u128>(words[1]) << static_cast<detail::builtin_u128>(64)) |
                                                  static_cast<detail::builtin_u128>(words[0]));
    }

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR operator detail::builtin_u128() const noexcept
    {
        return (static_cast<detail::builtin_u128>(words[1]) << static_cast<detail::builtin_u128>(64)) |
                static_cast<detail::builtin_u128>(words[0]);
    }

    #endif // BOOST_INT256_HAS_INT128

    // Keeps the low 128 bits, as the builtin 128-bit conversions above do
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr operator Int128Type() const noexcept
    {
        return detail::int128_interop<Int128Type>::from_words(words[1], words[0]);
    }

    // Conversion to floating point, correctly rounded to nearest with ties to even
    BOOST_INT256_HOST_DEVICE constexpr operator float() const noexcept;
    BOOST_INT256_HOST_DEVICE constexpr operator double() const noexcept;

    // long doubles do not exist on the CUDA or SYCL (spir64) device
    #if !defined(BOOST_INT256_HAS_GPU_SUPPORT)
    constexpr operator long double() const noexcept;
    #endif

    // C++23 <stdfloat> extended types (std::float16_t, float32_t, float64_t, float128_t,
    // bfloat16_t). is_extended_floating_point_v excludes whichever of these turn out to
    // be a plain alias for float/double/long double on the current platform, so this
    // never redeclares one of the three operators above
    #if !defined(BOOST_INT256_HAS_GPU_SUPPORT) && defined(BOOST_INT256_HAS_STDFLOAT)
    template <typename ExtFloat, std::enable_if_t<detail::is_extended_floating_point_v<ExtFloat>, bool> = true>
    BOOST_INT256_HOST_DEVICE constexpr operator ExtFloat() const noexcept
    {
        return detail::unsigned_words_to_float<ExtFloat>(words);
    }
    #endif

    // Compound OR
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator|=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator|=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator|=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound AND
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator&=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator&=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator&=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound XOR
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator^=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator^=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator^=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Left Shift
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator<<=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator<<=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator<<=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Right Shift
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator>>=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator>>=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator>>=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator++() noexcept;
    BOOST_INT256_HOST_DEVICE constexpr uint256 operator++(int) noexcept;
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator--() noexcept;
    BOOST_INT256_HOST_DEVICE constexpr uint256 operator--(int) noexcept;

    // Compound Addition
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator+=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator+=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator+=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Subtraction
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator-=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator-=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator-=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Multiplication
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator*=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator*=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator*=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Division
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator/=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator/=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator/=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Modulo
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator%=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr uint256& operator%=(const uint256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline uint256& operator%=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound assignment with floating point types.
    // Matches the builtin: this value is converted to Float, the operation is applied in
    // floating point, and the result is converted back, truncating toward zero
    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator+=(Float rhs) noexcept;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator-=(Float rhs) noexcept;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator*=(Float rhs) noexcept;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr uint256& operator/=(Float rhs) noexcept;

    // The builtin does not allow a floating point operand for these, so neither do we.
    // Without these the implicit floating point constructor would silently truncate rhs
    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE uint256& operator%=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE uint256& operator&=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE uint256& operator|=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE uint256& operator^=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE uint256& operator<<=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE uint256& operator>>=(Float rhs) = delete;
};

namespace detail {

// Non-zero when any word above the least significant one is set. Every mixed comparison
// against a value that fits in one word starts here
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr std::uint64_t upper_words(const uint256& x) noexcept
{
    return x.words[1] | x.words[2] | x.words[3];
}

// A shift by a negative amount or by an amount of 256 or more is undefined behavior,
// exactly as for the built-in shift operators, so the count arrives here already
// reduced to an unsigned value below 256
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr uint256 shift_left(const uint256& value, const unsigned count) noexcept
{
    BOOST_INT256_ASSERT_MSG(count < 256U, "Shift count is out of range");

    #if defined(BOOST_INT256_HAS_VECTORIZABLE_SHIFT)

    const auto words {u256_shl_words(value.words[0], value.words[1], value.words[2], value.words[3], count)};
    return uint256{words.w3, words.w2, words.w1, words.w0};

    #else

    const auto word_shift {count >> 6U};
    const auto bit_shift {count & 63U};

    // A bit shift of zero would make the complementary shift a shift by 64
    if (bit_shift == 0U)
    {
        switch (word_shift)
        {
            case 0U:
                return value;
            case 1U:
                return uint256{value.words[2], value.words[1], value.words[0], UINT64_C(0)};
            case 2U:
                return uint256{value.words[1], value.words[0], UINT64_C(0), UINT64_C(0)};
            default:
                return uint256{value.words[0], UINT64_C(0), UINT64_C(0), UINT64_C(0)};
        }
    }

    const auto complement {64U - bit_shift};

    switch (word_shift)
    {
        case 0U:
            return uint256{(value.words[3] << bit_shift) | (value.words[2] >> complement),
                           (value.words[2] << bit_shift) | (value.words[1] >> complement),
                           (value.words[1] << bit_shift) | (value.words[0] >> complement),
                            value.words[0] << bit_shift};
        case 1U:
            return uint256{(value.words[2] << bit_shift) | (value.words[1] >> complement),
                           (value.words[1] << bit_shift) | (value.words[0] >> complement),
                            value.words[0] << bit_shift,
                            UINT64_C(0)};
        case 2U:
            return uint256{(value.words[1] << bit_shift) | (value.words[0] >> complement),
                            value.words[0] << bit_shift,
                            UINT64_C(0),
                            UINT64_C(0)};
        default:
            return uint256{value.words[0] << bit_shift, UINT64_C(0), UINT64_C(0), UINT64_C(0)};
    }

    #endif
}

BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr uint256 shift_right(const uint256& value, const unsigned count) noexcept
{
    BOOST_INT256_ASSERT_MSG(count < 256U, "Shift count is out of range");

    #if defined(BOOST_INT256_HAS_VECTORIZABLE_SHIFT)

    const auto words {u256_shr_words(value.words[0], value.words[1], value.words[2], value.words[3], count)};
    return uint256{words.w3, words.w2, words.w1, words.w0};

    #else

    const auto word_shift {count >> 6U};
    const auto bit_shift {count & 63U};

    if (bit_shift == 0U)
    {
        switch (word_shift)
        {
            case 0U:
                return value;
            case 1U:
                return uint256{UINT64_C(0), value.words[3], value.words[2], value.words[1]};
            case 2U:
                return uint256{UINT64_C(0), UINT64_C(0), value.words[3], value.words[2]};
            default:
                return uint256{UINT64_C(0), UINT64_C(0), UINT64_C(0), value.words[3]};
        }
    }

    const auto complement {64U - bit_shift};

    switch (word_shift)
    {
        case 0U:
            return uint256{ value.words[3] >> bit_shift,
                           (value.words[2] >> bit_shift) | (value.words[3] << complement),
                           (value.words[1] >> bit_shift) | (value.words[2] << complement),
                           (value.words[0] >> bit_shift) | (value.words[1] << complement)};
        case 1U:
            return uint256{ UINT64_C(0),
                            value.words[3] >> bit_shift,
                           (value.words[2] >> bit_shift) | (value.words[3] << complement),
                           (value.words[1] >> bit_shift) | (value.words[2] << complement)};
        case 2U:
            return uint256{ UINT64_C(0),
                            UINT64_C(0),
                            value.words[3] >> bit_shift,
                           (value.words[2] >> bit_shift) | (value.words[3] << complement)};
        default:
            return uint256{UINT64_C(0), UINT64_C(0), UINT64_C(0), value.words[3] >> bit_shift};
    }

    #endif
}

} // namespace detail

//=====================================
// Absolute Value function
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 abs(const uint256& value) noexcept
{
    return value;
}

//=====================================
// Float Conversion Operators
//=====================================

BOOST_INT256_HOST_DEVICE constexpr uint256::operator float() const noexcept
{
    return detail::unsigned_words_to_float<float>(words);
}

BOOST_INT256_HOST_DEVICE constexpr uint256::operator double() const noexcept
{
    return detail::unsigned_words_to_float<double>(words);
}

#if !defined(BOOST_INT256_HAS_GPU_SUPPORT)

constexpr uint256::operator long double() const noexcept
{
    return detail::unsigned_words_to_float<long double>(words);
}

#endif // BOOST_INT256_HAS_GPU_SUPPORT

//=====================================
// Float Construction
//=====================================

// The inverse of operator(Float). Scaling down by 2^64 is exact, and the loop only divides
// while the value is at least 2^64, so no intermediate ever underflows and neither 2^128
// nor 2^192 is ever materialized as a Float
#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4127) // Conditional expression is constant pre-C++17
#endif

template <BOOST_INT256_FLOATING_POINT_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256::uint256(Float f) noexcept
{
    // A type this narrow (std::float16_t, max_exponent 16) cannot hold the ladder's
    // 2^32/2^64 scale constants below: converting an out of range value into a
    // floating-point type is undefined behavior and not a constant expression. Every
    // value of such a type is exactly representable in float, so widening first and
    // reusing the float constructor is exact and loses nothing. bfloat16_t shares
    // float's exponent range, so it is not narrow by this test and needs no widening
    BOOST_INT256_IF_CONSTEXPR (std::numeric_limits<Float>::max_exponent < 128)
    {
        *this = uint256(static_cast<float>(f));
        return;
    }

    constexpr Float two_32 {static_cast<Float>(UINT64_C(1) << 32U)};
    constexpr Float two_64 {two_32 * two_32};

    // !(f >= 0) catches both NaN and negative values without using <cmath>
    if (!(f >= Float{0}))
    {
        return;
    }

    int top {};
    Float scaled {f};

    while (scaled >= two_64)
    {
        if (top == 3)
        {
            // The value is at or above 2^256, so it saturates
            words[0] = UINT64_MAX;
            words[1] = UINT64_MAX;
            words[2] = UINT64_MAX;
            words[3] = UINT64_MAX;
            return;
        }

        scaled /= two_64;
        ++top;
    }

    // Every subtraction of the truncated word is exact, so the words are the exact
    // digits of the value in base 2^64
    for (int i {top}; i >= 0; --i)
    {
        const auto word {detail::float_to_uint64(scaled)};
        words[i] = word;
        scaled = (scaled - static_cast<Float>(word)) * two_64;
    }
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

//=====================================
// Unary Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator+(const uint256& value) noexcept
{
    return value;
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator-(const uint256& value) noexcept
{
    return detail::sub_words(uint256{}, value);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator~(const uint256& value) noexcept
{
    return uint256{~value.words[3], ~value.words[2], ~value.words[1], ~value.words[0]};
}

//=====================================
// Builtin 128-bit operand forwarders
//=====================================

// Every mixed operation with a builtin 128-bit operand converts it to a uint256 and
// re-dispatches. For the signed type this is the sign-filled value, which gives the same
// answer modulo 2^256 that the builtin would give
#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

#define BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(op, return_type)                                                                                        \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const uint256& lhs, const detail::builtin_i128 rhs) noexcept \
    {                                                                                                                                                         \
        return lhs op static_cast<uint256>(rhs);                                                                                                              \
    }                                                                                                                                                         \
                                                                                                                                                              \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const detail::builtin_i128 lhs, const uint256& rhs) noexcept \
    {                                                                                                                                                         \
        return static_cast<uint256>(lhs) op rhs;                                                                                                              \
    }                                                                                                                                                         \
                                                                                                                                                              \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const uint256& lhs, const detail::builtin_u128 rhs) noexcept \
    {                                                                                                                                                         \
        return lhs op static_cast<uint256>(rhs);                                                                                                              \
    }                                                                                                                                                         \
                                                                                                                                                              \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const detail::builtin_u128 lhs, const uint256& rhs) noexcept \
    {                                                                                                                                                         \
        return static_cast<uint256>(lhs) op rhs;                                                                                                              \
    }

#endif // BOOST_INT256_HAS_INT128 || BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Equality Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator==(const uint256& lhs, const uint256& rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_AVX2)

    // One 256-bit compare. The loads go through memcpy because uint256 is not over-aligned
    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m256i a {};
        __m256i b {};
        std::memcpy(&a, lhs.words, sizeof(a));
        std::memcpy(&b, rhs.words, sizeof(b));

        return _mm256_movemask_epi8(_mm256_cmpeq_epi64(a, b)) == -1;
    }

    #elif defined(BOOST_INT256_HAS_SSE2)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m128i a_low {};
        __m128i a_high {};
        __m128i b_low {};
        __m128i b_high {};
        std::memcpy(&a_low, lhs.words, sizeof(a_low));
        std::memcpy(&a_high, lhs.words + 2, sizeof(a_high));
        std::memcpy(&b_low, rhs.words, sizeof(b_low));
        std::memcpy(&b_high, rhs.words + 2, sizeof(b_high));

        const auto equal {_mm_and_si128(_mm_cmpeq_epi32(a_low, b_low), _mm_cmpeq_epi32(a_high, b_high))};

        return _mm_movemask_epi8(equal) == 0xFFFF;
    }

    #endif

    return (lhs.words[0] == rhs.words[0]) & (lhs.words[1] == rhs.words[1]) &
           (lhs.words[2] == rhs.words[2]) & (lhs.words[3] == rhs.words[3]);
}

// Explicit bool overloads keep MSVC from warning about an unsafe use of bool (C4804)
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator==(const uint256& lhs, const bool rhs) noexcept
{
    return detail::upper_words(lhs) == UINT64_C(0) && lhs.words[0] == static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator==(const bool lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) == UINT64_C(0) && rhs.words[0] == static_cast<std::uint64_t>(lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return lhs == uint256{rhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return uint256{lhs} == rhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::upper_words(lhs) == UINT64_C(0) && lhs.words[0] == static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) == UINT64_C(0) && rhs.words[0] == static_cast<std::uint64_t>(lhs);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(==, bool)
#endif

//=====================================
// Inequality Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const uint256& lhs, const uint256& rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_AVX2)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m256i a {};
        __m256i b {};
        std::memcpy(&a, lhs.words, sizeof(a));
        std::memcpy(&b, rhs.words, sizeof(b));

        return _mm256_movemask_epi8(_mm256_cmpeq_epi64(a, b)) != -1;
    }

    #elif defined(BOOST_INT256_HAS_SSE2)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m128i a_low {};
        __m128i a_high {};
        __m128i b_low {};
        __m128i b_high {};
        std::memcpy(&a_low, lhs.words, sizeof(a_low));
        std::memcpy(&a_high, lhs.words + 2, sizeof(a_high));
        std::memcpy(&b_low, rhs.words, sizeof(b_low));
        std::memcpy(&b_high, rhs.words + 2, sizeof(b_high));

        const auto equal {_mm_and_si128(_mm_cmpeq_epi32(a_low, b_low), _mm_cmpeq_epi32(a_high, b_high))};

        return _mm_movemask_epi8(equal) != 0xFFFF;
    }

    #endif

    return (lhs.words[0] != rhs.words[0]) | (lhs.words[1] != rhs.words[1]) |
           (lhs.words[2] != rhs.words[2]) | (lhs.words[3] != rhs.words[3]);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const uint256& lhs, const bool rhs) noexcept
{
    return detail::upper_words(lhs) != UINT64_C(0) || lhs.words[0] != static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const bool lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) != UINT64_C(0) || rhs.words[0] != static_cast<std::uint64_t>(lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return lhs != uint256{rhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return uint256{lhs} != rhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::upper_words(lhs) != UINT64_C(0) || lhs.words[0] != static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) != UINT64_C(0) || rhs.words[0] != static_cast<std::uint64_t>(lhs);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(!=, bool)
#endif

//=====================================
// Less than Operators
//=====================================

// The borrow chain is branch free and compiles to a compare followed by three
// subtract with borrow steps
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator<(const uint256& lhs, const uint256& rhs) noexcept
{
    bool borrow {lhs.words[0] < rhs.words[0]};
    borrow = lhs.words[1] < rhs.words[1] || (lhs.words[1] == rhs.words[1] && borrow);
    borrow = lhs.words[2] < rhs.words[2] || (lhs.words[2] == rhs.words[2] && borrow);
    borrow = lhs.words[3] < rhs.words[3] || (lhs.words[3] == rhs.words[3] && borrow);

    return borrow;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return lhs < uint256{rhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return uint256{lhs} < rhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::upper_words(lhs) == UINT64_C(0) && lhs.words[0] < static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) != UINT64_C(0) || static_cast<std::uint64_t>(lhs) < rhs.words[0];
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(<, bool)
#endif

//=====================================
// Less Equal Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const uint256& lhs, const uint256& rhs) noexcept
{
    return !(rhs < lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return !(uint256{rhs} < lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return !(rhs < uint256{lhs});
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::upper_words(lhs) == UINT64_C(0) && lhs.words[0] <= static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) != UINT64_C(0) || static_cast<std::uint64_t>(lhs) <= rhs.words[0];
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(<=, bool)
#endif

//=====================================
// Greater Than Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator>(const uint256& lhs, const uint256& rhs) noexcept
{
    return rhs < lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return uint256{rhs} < lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return rhs < uint256{lhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::upper_words(lhs) != UINT64_C(0) || lhs.words[0] > static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) == UINT64_C(0) && static_cast<std::uint64_t>(lhs) > rhs.words[0];
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(>, bool)
#endif

//=====================================
// Greater Equal Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const uint256& lhs, const uint256& rhs) noexcept
{
    return !(lhs < rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return !(lhs < uint256{rhs});
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return !(uint256{lhs} < rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::upper_words(lhs) != UINT64_C(0) || lhs.words[0] >= static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::upper_words(rhs) == UINT64_C(0) && static_cast<std::uint64_t>(lhs) >= rhs.words[0];
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(>=, bool)
#endif

//=====================================
// Spaceship Operator
//=====================================

#ifdef BOOST_INT256_HAS_SPACESHIP_OPERATOR

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const uint256& lhs, const uint256& rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const uint256& lhs, const SignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const SignedInteger lhs, const uint256& rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(<=>, std::strong_ordering)
#endif

#endif // BOOST_INT256_HAS_SPACESHIP_OPERATOR

//=====================================
// OR Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator|(const uint256& lhs, const uint256& rhs) noexcept
{
    return uint256{lhs.words[3] | rhs.words[3], lhs.words[2] | rhs.words[2],
                   lhs.words[1] | rhs.words[1], lhs.words[0] | rhs.words[0]};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator|(const uint256& lhs, const SignedInteger rhs) noexcept
{
    const auto fill {rhs < 0 ? UINT64_MAX : UINT64_C(0)};
    return uint256{lhs.words[3] | fill, lhs.words[2] | fill, lhs.words[1] | fill,
                   lhs.words[0] | static_cast<std::uint64_t>(rhs)};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator|(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return rhs | lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator|(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return uint256{lhs.words[3], lhs.words[2], lhs.words[1], lhs.words[0] | static_cast<std::uint64_t>(rhs)};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator|(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return uint256{rhs.words[3], rhs.words[2], rhs.words[1], rhs.words[0] | static_cast<std::uint64_t>(lhs)};
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(|, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator|=(const Integer rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator|=(const uint256& rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator|=(const Integer rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// AND Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator&(const uint256& lhs, const uint256& rhs) noexcept
{
    return uint256{lhs.words[3] & rhs.words[3], lhs.words[2] & rhs.words[2],
                   lhs.words[1] & rhs.words[1], lhs.words[0] & rhs.words[0]};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator&(const uint256& lhs, const SignedInteger rhs) noexcept
{
    const auto fill {rhs < 0 ? UINT64_MAX : UINT64_C(0)};
    return uint256{lhs.words[3] & fill, lhs.words[2] & fill, lhs.words[1] & fill,
                   lhs.words[0] & static_cast<std::uint64_t>(rhs)};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator&(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return rhs & lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator&(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return uint256{UINT64_C(0), UINT64_C(0), UINT64_C(0), lhs.words[0] & static_cast<std::uint64_t>(rhs)};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator&(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return uint256{UINT64_C(0), UINT64_C(0), UINT64_C(0), rhs.words[0] & static_cast<std::uint64_t>(lhs)};
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(&, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator&=(const Integer rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator&=(const uint256& rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator&=(const Integer rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// XOR Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator^(const uint256& lhs, const uint256& rhs) noexcept
{
    return uint256{lhs.words[3] ^ rhs.words[3], lhs.words[2] ^ rhs.words[2],
                   lhs.words[1] ^ rhs.words[1], lhs.words[0] ^ rhs.words[0]};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator^(const uint256& lhs, const SignedInteger rhs) noexcept
{
    const auto fill {rhs < 0 ? UINT64_MAX : UINT64_C(0)};
    return uint256{lhs.words[3] ^ fill, lhs.words[2] ^ fill, lhs.words[1] ^ fill,
                   lhs.words[0] ^ static_cast<std::uint64_t>(rhs)};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator^(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return rhs ^ lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator^(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return uint256{lhs.words[3], lhs.words[2], lhs.words[1], lhs.words[0] ^ static_cast<std::uint64_t>(rhs)};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator^(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return uint256{rhs.words[3], rhs.words[2], rhs.words[1], rhs.words[0] ^ static_cast<std::uint64_t>(lhs)};
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(^, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator^=(const Integer rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator^=(const uint256& rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator^=(const Integer rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Left Shift Operator
//=====================================

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator<<(const uint256& lhs, const Integer rhs) noexcept
{
    return detail::shift_left(lhs, static_cast<unsigned>(rhs));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator<<(const uint256& lhs, const uint256& rhs) noexcept
{
    // Out-of-range counts (256 or more, or with any upper word set) are undefined,
    // matching the built-in operators; forward the count to the scalar overload
    return detail::shift_left(lhs, static_cast<unsigned>(rhs.words[0]));
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_u128 operator<<(const detail::builtin_u128 lhs, const uint256& rhs) noexcept
{
    // On MSVC this is routed through the isolated-namespace helper (see config.hpp)
    // rather than a plain infix <<, to avoid an ambiguity with this library's own
    // operator<< (Boost.Int256 finding F12)
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return boost::int256_detail::builtin128_shl_u(lhs, rhs.words[0]);
    #else
    return lhs << static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_i128 operator<<(const detail::builtin_i128 lhs, const uint256& rhs) noexcept
{
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return static_cast<detail::builtin_i128>(boost::int256_detail::builtin128_shl_u(static_cast<detail::builtin_u128>(lhs), rhs.words[0]));
    #else
    return lhs << static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

// The count flavor (library type on the left, MSVC's builtin 128-bit type on the
// right) has no exact match otherwise: std::_Unsigned128/_Signed128's own hidden
// friend operator<< and uint256's operator<<(uint256, uint256) both need one
// user-defined conversion, on different arguments, so MSVC ties them (finding F12).
// is_any_integer_v does not cover MSVC's distinct _Unsigned128/_Signed128 class
// types, unlike native __int128, so the generic template below never applies to them
#ifdef BOOST_INT256_HAS_MSVC_INT128

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256 operator<<(const uint256& lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256 operator<<(const uint256& lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT256_HAS_MSVC_INT128

#endif

// A shift takes its value and its result type from the left operand after integral promotion,
// and only the count from the right, exactly as the builtin does

BOOST_INT256_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT256_HOST_DEVICE constexpr detail::promoted_t<Integer> operator<<(const Integer lhs, const uint256& rhs) noexcept
{
    // Shifted in the unsigned domain: a negative left operand then gets the C++20
    // result in every language mode instead of undefined behavior before C++20
    using promoted = detail::promoted_t<Integer>;
    return static_cast<promoted>(static_cast<std::make_unsigned_t<promoted>>(static_cast<promoted>(lhs)) << rhs.words[0]);
}

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator<<=(const Integer rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator<<=(const uint256& rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator<<=(const Integer rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Right Shift Operator
//=====================================

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator>>(const uint256& lhs, const Integer rhs) noexcept
{
    return detail::shift_right(lhs, static_cast<unsigned>(rhs));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator>>(const uint256& lhs, const uint256& rhs) noexcept
{
    return detail::shift_right(lhs, static_cast<unsigned>(rhs.words[0]));
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_u128 operator>>(const detail::builtin_u128 lhs, const uint256& rhs) noexcept
{
    // On MSVC this is routed through the isolated-namespace helper (see config.hpp)
    // rather than a plain infix >>, to avoid an ambiguity with this library's own
    // operator>> (Boost.Int256 finding F12)
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return boost::int256_detail::builtin128_shr_u(lhs, rhs.words[0]);
    #else
    return lhs >> static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_i128 operator>>(const detail::builtin_i128 lhs, const uint256& rhs) noexcept
{
    // lhs stays signed (an arithmetic shift), only the count is unsigned
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return boost::int256_detail::builtin128_shr_i(lhs, rhs.words[0]);
    #else
    return lhs >> static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

// See the note above the analogous operator<< overloads: MSVC's distinct
// _Unsigned128/_Signed128 need this dedicated exact match too (finding F12)
#ifdef BOOST_INT256_HAS_MSVC_INT128

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256 operator>>(const uint256& lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR uint256 operator>>(const uint256& lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT256_HAS_MSVC_INT128

#endif

BOOST_INT256_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT256_HOST_DEVICE constexpr detail::promoted_t<Integer> operator>>(const Integer lhs, const uint256& rhs) noexcept
{
    return static_cast<detail::promoted_t<Integer>>(lhs) >> rhs.words[0];
}

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator>>=(const Integer rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator>>=(const uint256& rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator>>=(const Integer rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Increment and Decrement Operators
//=====================================

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator++() noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    // Branch-free carry: the nested early-exit form stays scalar in loops, while this
    // spelling vectorizes and still emits add/adc for a single value
    const auto n0 {words[0] + UINT64_C(1)};
    const auto c0 {static_cast<std::uint64_t>(n0 == UINT64_C(0))};
    const auto n1 {words[1] + c0};
    const auto c1 {static_cast<std::uint64_t>(n1 < c0)};
    const auto n2 {words[2] + c1};
    const auto c2 {static_cast<std::uint64_t>(n2 < c1)};
    words[0] = n0;
    words[1] = n1;
    words[2] = n2;
    words[3] += c2;

    #else

    if (++words[0] == UINT64_C(0))
    {
        if (++words[1] == UINT64_C(0))
        {
            if (++words[2] == UINT64_C(0))
            {
                ++words[3];
            }
        }
    }

    #endif

    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256 uint256::operator++(int) noexcept
{
    const auto temp {*this};
    ++(*this);
    return temp;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator--() noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    const auto n0 {words[0] - UINT64_C(1)};
    const auto b0 {static_cast<std::uint64_t>(words[0] == UINT64_C(0))};
    const auto n1 {words[1] - b0};
    const auto b1 {static_cast<std::uint64_t>(n1 > words[1])};
    const auto n2 {words[2] - b1};
    const auto b2 {static_cast<std::uint64_t>(n2 > words[2])};
    words[0] = n0;
    words[1] = n1;
    words[2] = n2;
    words[3] -= b2;

    #else

    if (--words[0] == UINT64_MAX)
    {
        if (--words[1] == UINT64_MAX)
        {
            if (--words[2] == UINT64_MAX)
            {
                --words[3];
            }
        }
    }

    #endif

    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256 uint256::operator--(int) noexcept
{
    const auto temp {*this};
    --(*this);
    return temp;
}

//=====================================
// Addition Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator+(const uint256& lhs, const uint256& rhs) noexcept
{
    return detail::add_words(lhs, rhs);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to an unsigned type, result still unsigned
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator+(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return rhs < 0 ? detail::sub_words(lhs, -static_cast<std::uint64_t>(rhs)) :
                     detail::add_words(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator+(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return lhs < 0 ? detail::sub_words(rhs, -static_cast<std::uint64_t>(lhs)) :
                     detail::add_words(rhs, static_cast<std::uint64_t>(lhs));
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator+(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::add_words(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator+(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::add_words(rhs, static_cast<std::uint64_t>(lhs));
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(+, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator+=(const Integer rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator+=(const uint256& rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator+=(const Integer rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Subtraction Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator-(const uint256& lhs, const uint256& rhs) noexcept
{
    return detail::sub_words(lhs, rhs);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to an unsigned type, result still unsigned
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator-(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return rhs < 0 ? detail::add_words(lhs, -static_cast<std::uint64_t>(rhs)) :
                     detail::sub_words(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator-(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return lhs < 0 ? detail::sub_words(-rhs, -static_cast<std::uint64_t>(lhs)) :
                     detail::add_words(-rhs, static_cast<std::uint64_t>(lhs));
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator-(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::sub_words(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator-(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::add_words(-rhs, static_cast<std::uint64_t>(lhs));
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(-, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator-=(const Integer rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator-=(const uint256& rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator-=(const Integer rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Multiplication Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator*(const uint256& lhs, const uint256& rhs) noexcept
{
    return detail::mul_words(lhs, rhs);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to an unsigned type, result still unsigned
#endif

// The magnitude is multiplied and the result negated, since a one word product of the
// sign-filled value would lose the upper words of the sign extension
BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator*(const uint256& lhs, const SignedInteger rhs) noexcept
{
    const auto abs_rhs {rhs < 0 ? -static_cast<std::uint64_t>(rhs) : static_cast<std::uint64_t>(rhs)};
    const auto result {detail::mul_words(lhs, abs_rhs)};

    return rhs < 0 ? -result : result;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator*(const SignedInteger lhs, const uint256& rhs) noexcept
{
    const auto abs_lhs {lhs < 0 ? -static_cast<std::uint64_t>(lhs) : static_cast<std::uint64_t>(lhs)};
    const auto result {detail::mul_words(rhs, abs_lhs)};

    return lhs < 0 ? -result : result;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator*(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::mul_words(lhs, static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator*(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    return detail::mul_words(rhs, static_cast<std::uint64_t>(lhs));
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(*, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator*=(const Integer rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator*=(const uint256& rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator*=(const Integer rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Division Operator
//=====================================

// The mixed flavors dispatch to each other, so they need forward declarations
BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const uint256& lhs, SignedInteger rhs) noexcept;

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(SignedInteger lhs, const uint256& rhs) noexcept;

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const uint256& lhs, UnsignedInteger rhs) noexcept;

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(UnsignedInteger lhs, const uint256& rhs) noexcept;

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const uint256& lhs, const uint256& rhs) noexcept;

BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const uint256& lhs, const uint256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == UINT64_C(0)))
    {
        // Division by zero is undefined behavior for the builtin integer types (a hardware
        // trap). We match that: marking it unreachable keeps codegen branch free
        BOOST_INT256_UNREACHABLE;
    }

    uint256 quotient {};
    uint256 remainder {};

    detail::divide<false>(lhs, rhs, quotient, remainder);

    return quotient;
}

template <BOOST_INT256_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0U))
    {
        BOOST_INT256_UNREACHABLE;
    }

    uint256 quotient {};

    detail::one_word_div(lhs, static_cast<std::uint64_t>(rhs), quotient);

    return quotient;
}

template <BOOST_INT256_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == UINT64_C(0)))
    {
        BOOST_INT256_UNREACHABLE;
    }

    if (rhs > lhs)
    {
        return uint256{};
    }

    return uint256{static_cast<std::uint64_t>(lhs) / rhs.words[0]};
}

template <BOOST_INT256_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return rhs < 0 ? lhs / uint256{rhs} : lhs / static_cast<std::uint64_t>(rhs);
}

template <BOOST_INT256_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return lhs < 0 ? uint256{lhs} / rhs : static_cast<std::uint64_t>(lhs) / rhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(/, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator/=(const Integer rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator/=(const uint256& rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator/=(const Integer rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Modulo Operator
//=====================================

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const uint256& lhs, SignedInteger rhs) noexcept;

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(SignedInteger lhs, const uint256& rhs) noexcept;

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const uint256& lhs, UnsignedInteger rhs) noexcept;

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(UnsignedInteger lhs, const uint256& rhs) noexcept;

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const uint256& lhs, const uint256& rhs) noexcept;

BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const uint256& lhs, const uint256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == UINT64_C(0)))
    {
        BOOST_INT256_UNREACHABLE;
    }

    uint256 quotient {};
    uint256 remainder {};

    detail::divide<true>(lhs, rhs, quotient, remainder);

    return remainder;
}

template <BOOST_INT256_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const uint256& lhs, const UnsignedInteger rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0U))
    {
        BOOST_INT256_UNREACHABLE;
    }

    uint256 quotient {};
    std::uint64_t remainder {};

    detail::one_word_div(lhs, static_cast<std::uint64_t>(rhs), quotient, remainder);

    return uint256{remainder};
}

template <BOOST_INT256_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const UnsignedInteger lhs, const uint256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == UINT64_C(0)))
    {
        BOOST_INT256_UNREACHABLE;
    }

    if (rhs > lhs)
    {
        return uint256{static_cast<std::uint64_t>(lhs)};
    }

    return uint256{static_cast<std::uint64_t>(lhs) % rhs.words[0]};
}

template <BOOST_INT256_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const uint256& lhs, const SignedInteger rhs) noexcept
{
    return rhs < 0 ? lhs % uint256{rhs} : lhs % static_cast<std::uint64_t>(rhs);
}

template <BOOST_INT256_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const SignedInteger lhs, const uint256& rhs) noexcept
{
    return lhs < 0 ? uint256{lhs} % rhs : static_cast<std::uint64_t>(lhs) % rhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP(%, uint256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator%=(const Integer rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator%=(const uint256& rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline uint256& uint256::operator%=(const Integer rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
#undef BOOST_INT256_DETAIL_U256_BUILTIN128_BINARY_OP
#endif

//=====================================
// Built-in Integer Compound Assignment
//=====================================

// Compound assignment with a built-in integer on the left.
// The builtin applies the operation to the common type of the two operands and converts
// the result back to the type of the left operand, so each of these is the binary operator
// above followed by that conversion, which matches what a builtin integer does.
// detail/traits.hpp defines which types Integer may be

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4804) // Unsafe use of type bool in operation
#endif

#define BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(op, compound_op)                                                  \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>                                              \
    BOOST_INT256_HOST_DEVICE constexpr Integer& operator compound_op(Integer& lhs, const uint256& rhs) noexcept         \
    {                                                                                                                  \
        lhs = static_cast<Integer>(lhs op rhs);                                                                        \
        return lhs;                                                                                                    \
    }

BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(|, |=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(&, &=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(^, ^=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(+, +=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(-, -=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(*, *=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(/, /=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(%, %=)

// The shifts take the value from the left operand alone, so only the count comes from rhs
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(<<, <<=)
BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP(>>, >>=)

#undef BOOST_INT256_DETAIL_U256_INTEGER_COMPOUND_OP

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

//=====================================
// Floating Point Operators
//=====================================

// The usual arithmetic conversions convert the integer operand to the floating point type
// before the operation is applied, so each of these computes exactly what a builtin integer
// computes for the same expression.
// detail/traits.hpp defines which types Float may be

#ifdef __clang__
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wfloat-equal"
#elif defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wfloat-equal"
#endif

#define BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(op, return_type)                                                       \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                        \
    BOOST_INT256_HOST_DEVICE constexpr return_type operator op(const uint256& lhs, const Float rhs) noexcept            \
    {                                                                                                                   \
        return static_cast<Float>(lhs) op rhs;                                                                          \
    }                                                                                                                   \
                                                                                                                        \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                        \
    BOOST_INT256_HOST_DEVICE constexpr return_type operator op(const Float lhs, const uint256& rhs) noexcept            \
    {                                                                                                                   \
        return lhs op static_cast<Float>(rhs);                                                                           \
    }

BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(+, Float)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(-, Float)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(*, Float)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(/, Float)

BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(==, bool)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(!=, bool)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(<, bool)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(<=, bool)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(>, bool)
BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(>=, bool)

// Mixing an integer and a floating point type yields a partial ordering because of NaN
#ifdef BOOST_INT256_HAS_SPACESHIP_OPERATOR

BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP(<=>, std::partial_ordering)

#endif // BOOST_INT256_HAS_SPACESHIP_OPERATOR

#undef BOOST_INT256_DETAIL_U256_FLOAT_BINARY_OP

// Compound assignment converts the result back to uint256, truncating toward zero.
// A result that is NaN or outside the range of the type saturates as the floating point
// constructor does, rather than being undefined as it is for the builtin

#define BOOST_INT256_DETAIL_U256_FLOAT_COMPOUND_OP(op, compound_op)                                                     \
    template <BOOST_INT256_FLOATING_POINT_CONCEPT>                                                                      \
    BOOST_INT256_HOST_DEVICE constexpr uint256& uint256::operator compound_op(const Float rhs) noexcept                 \
    {                                                                                                                   \
        *this = static_cast<uint256>(static_cast<Float>(*this) op rhs);                                                 \
        return *this;                                                                                                   \
    }                                                                                                                   \
                                                                                                                        \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                        \
    BOOST_INT256_HOST_DEVICE constexpr Float& operator compound_op(Float& lhs, const uint256& rhs) noexcept             \
    {                                                                                                                   \
        lhs compound_op static_cast<Float>(rhs);                                                                        \
        return lhs;                                                                                                     \
    }

BOOST_INT256_DETAIL_U256_FLOAT_COMPOUND_OP(+, +=)
BOOST_INT256_DETAIL_U256_FLOAT_COMPOUND_OP(-, -=)
BOOST_INT256_DETAIL_U256_FLOAT_COMPOUND_OP(*, *=)
BOOST_INT256_DETAIL_U256_FLOAT_COMPOUND_OP(/, /=)

#undef BOOST_INT256_DETAIL_U256_FLOAT_COMPOUND_OP

#ifdef __clang__
#  pragma clang diagnostic pop
#elif defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif

// The builtin allows no floating point operand for the modulo, bitwise and shift operators.
// Deleting them keeps that a compile error here, rather than letting the implicit floating
// point constructor silently truncate the operand

#define BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP(op)                                                                   \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                        \
    BOOST_INT256_HOST_DEVICE uint256 operator op(const uint256& lhs, Float rhs) = delete;                               \
                                                                                                                        \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                        \
    BOOST_INT256_HOST_DEVICE uint256 operator op(Float lhs, const uint256& rhs) = delete;

BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP(%)
BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP(&)
BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP(|)
BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP(^)
BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP(<<)
BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP(>>)

#undef BOOST_INT256_DETAIL_U256_FLOAT_DELETED_OP

namespace detail {

template <bool>
class numeric_limits_impl_u256
{
public:

    // Member constants
    static constexpr bool is_specialized = true;
    static constexpr bool is_signed = false;
    static constexpr bool is_integer = true;
    static constexpr bool is_exact = true;
    static constexpr bool has_infinity = false;
    static constexpr bool has_quiet_NaN = false;
    static constexpr bool has_signaling_NaN = false;

    // C++23 deprecated the following two members
    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    #elif defined(_MSC_VER)
    #  pragma warning(push)
    #  pragma warning(disable:4996)
    #endif

    static constexpr std::float_denorm_style has_denorm = std::denorm_absent;
    static constexpr bool has_denorm_loss = false;

    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic pop
    #elif defined(_MSC_VER)
    #  pragma warning(pop)
    #endif

    static constexpr std::float_round_style round_style = std::round_toward_zero;
    static constexpr bool is_iec559 = false;
    static constexpr bool is_bounded = true;
    static constexpr bool is_modulo = true;
    static constexpr int digits = 256;
    static constexpr int digits10 = 77;
    static constexpr int max_digits10 = 0;
    static constexpr int radix = 2;
    static constexpr int min_exponent = 0;
    static constexpr int min_exponent10 = 0;
    static constexpr int max_exponent = 0;
    static constexpr int max_exponent10 = 0;
    static constexpr bool traps = std::numeric_limits<std::uint64_t>::traps;
    static constexpr bool tinyness_before = false;

    // Member functions
    BOOST_INT256_HOST_DEVICE static constexpr auto (min)        () -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto lowest       () -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto (max)        () -> boost::int256::uint256 { return {UINT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto epsilon      () -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto round_error  () -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto infinity     () -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto quiet_NaN    () -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto signaling_NaN() -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto denorm_min   () -> boost::int256::uint256 { return {UINT64_C(0), UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
};

#if !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L

template <bool b> constexpr bool numeric_limits_impl_u256<b>::is_specialized;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::is_signed;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::is_integer;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::is_exact;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::has_infinity;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::has_quiet_NaN;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::has_signaling_NaN;

// These members were deprecated in C++23; suppress the deprecation warning rather
// than dropping the definitions
#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable:4996)
#endif

template <bool b> constexpr std::float_denorm_style numeric_limits_impl_u256<b>::has_denorm;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::has_denorm_loss;

#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#  pragma warning(pop)
#endif

template <bool b> constexpr std::float_round_style numeric_limits_impl_u256<b>::round_style;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::is_iec559;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::is_bounded;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::is_modulo;
template <bool b> constexpr int numeric_limits_impl_u256<b>::digits;
template <bool b> constexpr int numeric_limits_impl_u256<b>::digits10;
template <bool b> constexpr int numeric_limits_impl_u256<b>::max_digits10;
template <bool b> constexpr int numeric_limits_impl_u256<b>::radix;
template <bool b> constexpr int numeric_limits_impl_u256<b>::min_exponent;
template <bool b> constexpr int numeric_limits_impl_u256<b>::min_exponent10;
template <bool b> constexpr int numeric_limits_impl_u256<b>::max_exponent;
template <bool b> constexpr int numeric_limits_impl_u256<b>::max_exponent10;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::traps;
template <bool b> constexpr bool numeric_limits_impl_u256<b>::tinyness_before;

#endif // !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L

} // namespace detail

} // namespace int256
} // namespace boost

namespace std {

#ifdef __clang__
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wmismatched-tags"
#endif

template <>
class numeric_limits<boost::int256::uint256> :
    public boost::int256::detail::numeric_limits_impl_u256<true> {};

#ifdef __clang__
#  pragma clang diagnostic pop
#endif

} // namespace std

#endif // BOOST_INT256_DETAIL_UINT256_IMP_HPP
// ===== END boost/int256/detail/uint256_imp.hpp =====
// ===== BEGIN boost/int256/detail/int256_imp.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_INT256_IMP_HPP
#define BOOST_INT256_DETAIL_INT256_IMP_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/fwd.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/traits.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/constants.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_add.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_mul.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_div.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/float_conversion.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/uint256_imp.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int256 {

// Two's complement over the same four words as uint256: words[0] is least significant on
// every platform, and the sign is bit 63 of words[3]. Every sign-dependent operation goes
// through signed_high() rather than reading words[3] directly
BOOST_INT256_EXPORT struct int256
{
    std::uint64_t words[4] {};

    // Defaulted basic construction. These stay plain constexpr because NVCC rejects
    // an execution space annotation on an implicitly defaulted member (#20012-D)
    constexpr int256() noexcept = default;
    constexpr int256(const int256&) noexcept = default;
    constexpr int256(int256&&) noexcept = default;
    constexpr int256& operator=(const int256&) noexcept = default;
    constexpr int256& operator=(int256&&) noexcept = default;

    // Bit copy, defined in detail/conversions.hpp once both types are complete
    BOOST_INT256_HOST_DEVICE constexpr int256(const uint256& v) noexcept;

    // Most significant word first, matching uint256 and the (high, low) idiom of Boost.Int128.
    // The top word is signed for parity with Boost.Int128's (int64_t hi, uint64_t lo)
    BOOST_INT256_HOST_DEVICE constexpr int256(const std::int64_t w3, const std::uint64_t w2,
                                              const std::uint64_t w1, const std::uint64_t w0) noexcept :
        words {w0, w1, w2, static_cast<std::uint64_t>(w3)} {}

    template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256(const SignedInteger v) noexcept :
        words {static_cast<std::uint64_t>(v),
               v < 0 ? UINT64_MAX : UINT64_C(0),
               v < 0 ? UINT64_MAX : UINT64_C(0),
               v < 0 ? UINT64_MAX : UINT64_C(0)} {}

    template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256(const UnsignedInteger v) noexcept :
        words {static_cast<std::uint64_t>(v), UINT64_C(0), UINT64_C(0), UINT64_C(0)} {}

    #if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

    // The right operand is a builtin_i128 rather than a plain 0 on purpose. Once both
    // uint256 and int256 have an implicit converting constructor from builtin_i128 in
    // scope, `builtin_i128 < 0` is ambiguous on MSVC between std::operator< and this
    // library's own comparison operators (which become viable candidates by converting
    // v to uint256 or int256); matching the literal's type exactly rules those out.
    // The shift is routed through the isolated-namespace helper (see config.hpp) for
    // the same reason, once int256 also has an exact match operator>> for (int256,
    // builtin128): a plain infix here would then also be ambiguous (finding F12)
    #ifdef BOOST_INT256_HAS_MSVC_INT128

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256(const detail::builtin_i128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(boost::int256_detail::builtin128_shr_u(static_cast<detail::builtin_u128>(v), 64)),
               v < static_cast<detail::builtin_i128>(0) ? UINT64_MAX : UINT64_C(0),
               v < static_cast<detail::builtin_i128>(0) ? UINT64_MAX : UINT64_C(0)} {}

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256(const detail::builtin_u128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(boost::int256_detail::builtin128_shr_u(v, 64)),
               UINT64_C(0),
               UINT64_C(0)} {}

    #else

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256(const detail::builtin_i128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(static_cast<detail::builtin_u128>(v) >> static_cast<detail::builtin_u128>(64)),
               v < static_cast<detail::builtin_i128>(0) ? UINT64_MAX : UINT64_C(0),
               v < static_cast<detail::builtin_i128>(0) ? UINT64_MAX : UINT64_C(0)} {}

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256(const detail::builtin_u128 v) noexcept :
        words {static_cast<std::uint64_t>(v),
               static_cast<std::uint64_t>(v >> static_cast<detail::builtin_u128>(64)),
               UINT64_C(0),
               UINT64_C(0)} {}

    #endif // BOOST_INT256_HAS_MSVC_INT128

    #endif // BOOST_INT256_HAS_INT128

    // Boost.Int128's uint128 and int128, behaving exactly as the builtin 128-bit
    // constructors above. Only viable once <boost/int128.hpp> has been included before
    // this library (see detail/int128_interop.hpp)
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256(const Int128Type v) noexcept :
        words {v.low, v.high, detail::int128_interop_fill(v), detail::int128_interop_fill(v)} {}

    // NaN gives 0, >= 2^255 saturates at max, <= -2^255 saturates at min, and everything
    // else truncates toward zero. Defined below, after the uint256 magnitude is available
    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256(Float f) noexcept;

    // The high word read as a signed value. Every sign-dependent operation goes through
    // this rather than reading words[3] directly
    BOOST_INT256_HOST_DEVICE constexpr std::int64_t signed_high() const noexcept
    {
        return static_cast<std::int64_t>(words[3]);
    }

    // Integer conversion operators
    BOOST_INT256_HOST_DEVICE explicit constexpr operator bool() const noexcept
    {
        return (words[0] | words[1] | words[2] | words[3]) != UINT64_C(0);
    }

    template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr operator SignedInteger() const noexcept { return static_cast<SignedInteger>(words[0]); }

    #ifdef _MSC_VER
    #  pragma warning(push)
    #  pragma warning(disable:4127)
    #endif

    template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr operator UnsignedInteger() const noexcept
    {
        BOOST_INT256_IF_CONSTEXPR (std::is_same<UnsignedInteger, bool>::value)
        {
            return static_cast<UnsignedInteger>((words[0] | words[1] | words[2] | words[3]) != UINT64_C(0));
        }
        else
        {
            return static_cast<UnsignedInteger>(words[0]);
        }
    }

    #ifdef _MSC_VER
    #  pragma warning(pop)
    #endif

    #if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

    // boost::int256_detail::builtin128_from_words (declared as a sibling of
    // boost::int256, see config.hpp) is used here instead of the plain infix `<<`/`|`,
    // on the MSVC path only. Unqualified lookup for those operators from inside
    // namespace boost::int256 also finds uint256's own operator<</operator| overloads
    // (declared earlier in the translation unit), and MSVC treats that as ambiguous
    // with std::_Unsigned128's own hidden-friend operators. Not needed outside MSVC,
    // where builtin_u128 is a fundamental type with no user-defined operators to
    // compete with
    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR operator detail::builtin_i128() const noexcept
    {
        #if defined(BOOST_INT256_HAS_MSVC_INT128)
        return static_cast<detail::builtin_i128>(boost::int256_detail::builtin128_from_words(words[1], words[0]));
        #else
        return static_cast<detail::builtin_i128>((static_cast<detail::builtin_u128>(words[1]) << static_cast<detail::builtin_u128>(64)) |
                                                  static_cast<detail::builtin_u128>(words[0]));
        #endif
    }

    BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR operator detail::builtin_u128() const noexcept
    {
        #if defined(BOOST_INT256_HAS_MSVC_INT128)
        return boost::int256_detail::builtin128_from_words(words[1], words[0]);
        #else
        return (static_cast<detail::builtin_u128>(words[1]) << static_cast<detail::builtin_u128>(64)) |
                static_cast<detail::builtin_u128>(words[0]);
        #endif
    }

    #endif // BOOST_INT256_HAS_INT128

    // Keeps the low 128 bits, as the builtin 128-bit conversions above do
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr operator Int128Type() const noexcept
    {
        return detail::int128_interop<Int128Type>::from_words(words[1], words[0]);
    }

    // Conversion to floating point, correctly rounded to nearest with ties to even
    BOOST_INT256_HOST_DEVICE constexpr operator float() const noexcept;
    BOOST_INT256_HOST_DEVICE constexpr operator double() const noexcept;

    #if !defined(BOOST_INT256_HAS_GPU_SUPPORT)
    constexpr operator long double() const noexcept;
    #endif

    // C++23 <stdfloat> extended types (std::float16_t, float32_t, float64_t, float128_t,
    // bfloat16_t). is_extended_floating_point_v excludes whichever of these turn out to
    // be a plain alias for float/double/long double on the current platform, so this
    // never redeclares one of the three operators above
    #if !defined(BOOST_INT256_HAS_GPU_SUPPORT) && defined(BOOST_INT256_HAS_STDFLOAT)
    template <typename ExtFloat, std::enable_if_t<detail::is_extended_floating_point_v<ExtFloat>, bool> = true>
    BOOST_INT256_HOST_DEVICE constexpr operator ExtFloat() const noexcept
    {
        return detail::signed_words_to_float<ExtFloat>(words);
    }
    #endif

    // Compound OR
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator|=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator|=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator|=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound AND
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator&=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator&=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator&=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound XOR
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator^=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator^=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator^=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Left Shift
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator<<=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator<<=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator<<=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Right Shift
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator>>=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator>>=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator>>=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    BOOST_INT256_HOST_DEVICE constexpr int256& operator++() noexcept;
    BOOST_INT256_HOST_DEVICE constexpr int256 operator++(int) noexcept;
    BOOST_INT256_HOST_DEVICE constexpr int256& operator--() noexcept;
    BOOST_INT256_HOST_DEVICE constexpr int256 operator--(int) noexcept;

    // Compound Addition
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator+=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator+=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator+=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Subtraction
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator-=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator-=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator-=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Multiplication
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator*=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator*=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator*=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Division
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator/=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator/=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator/=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound Modulo
    template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator%=(Integer rhs) noexcept;

    BOOST_INT256_HOST_DEVICE constexpr int256& operator%=(const int256& rhs) noexcept;

    #ifdef BOOST_INT256_HAS_MSVC_INT128

    template <BOOST_INT256_DEFAULTED_128BIT_INTEGER_CONCEPT>
    BOOST_INT256_HOST_DEVICE inline int256& operator%=(Integer rhs) noexcept;

    #endif // BOOST_INT256_HAS_MSVC_INT128

    // Compound assignment with floating point types. Matches the builtin: this value is
    // converted to Float, the operation is applied in floating point, and the result is
    // converted back, truncating toward zero
    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator+=(Float rhs) noexcept;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator-=(Float rhs) noexcept;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator*=(Float rhs) noexcept;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE constexpr int256& operator/=(Float rhs) noexcept;

    // The builtin does not allow a floating point operand for these, so neither do we
    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE int256& operator%=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE int256& operator&=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE int256& operator|=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE int256& operator^=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE int256& operator<<=(Float rhs) = delete;

    template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>
    BOOST_INT256_HOST_DEVICE int256& operator>>=(Float rhs) = delete;
};

namespace detail {

// Builds an int256 from raw words with a direct member write, avoiding the narrowing that
// list-initializing the public (int64_t, uint64_t, uint64_t, uint64_t) constructor with a
// plain uint64_t top word would trigger
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr int256 from_words(const std::uint64_t w3, const std::uint64_t w2,
                                                                               const std::uint64_t w1, const std::uint64_t w0) noexcept
{
    int256 result {};
    result.words[0] = w0;
    result.words[1] = w1;
    result.words[2] = w2;
    result.words[3] = w3;
    return result;
}

// Bit copies between the two 256-bit layouts. Every sign-agnostic int256 operator is
// computed by converting to uint256, running the existing uint256 machinery, and
// converting back, so these two are on the hot path of nearly every operator below
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr uint256 to_unsigned_bits(const int256& v) noexcept
{
    return uint256{v.words[3], v.words[2], v.words[1], v.words[0]};
}

BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr int256 to_signed_bits(const uint256& v) noexcept
{
    return from_words(v.words[3], v.words[2], v.words[1], v.words[0]);
}

// Mirrors add_words<uint256> exactly (same carry chain, same builtin fast paths) but
// builds the result through from_words instead of a direct T{r3, r2, r1, r0} list
// initialization, which would narrow the uint64_t carry-out into int256's int64_t top
// word constructor parameter. operator+ calls this directly instead of routing through
// add_words<uint256> plus a to_unsigned_bits/to_signed_bits round trip: the perf-parity
// asm pass measured that round trip costing two extra register moves on gcc
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr int256 add_words_signed(const int256& lhs, const int256& rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    const auto s0 {lhs.words[0] + rhs.words[0]};
    const auto c0 {add_carry_word(lhs.words[0], rhs.words[0], s0)};

    const auto ab1 {lhs.words[1] + rhs.words[1]};
    const auto s1 {ab1 + c0};
    const auto c1 {add_carry_word(lhs.words[1], rhs.words[1], ab1) + static_cast<std::uint64_t>(s1 < ab1)};

    const auto ab2 {lhs.words[2] + rhs.words[2]};
    const auto s2 {ab2 + c1};
    const auto c2 {add_carry_word(lhs.words[2], rhs.words[2], ab2) + static_cast<std::uint64_t>(s2 < ab2)};

    const auto ab3 {lhs.words[3] + rhs.words[3]};
    const auto s3 {ab3 + c2};

    return from_words(s3, s2, s1, s0);

    #elif defined(BOOST_INT256_ADD_CARRY) && !defined(BOOST_INT256_HAS_BUILTIN_ADD_OVERFLOW) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long r[4] {};
        unsigned char carry {};

        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[0], rhs.words[0], &r[0]);
        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[1], rhs.words[1], &r[1]);
        carry = BOOST_INT256_ADD_CARRY(carry, lhs.words[2], rhs.words[2], &r[2]);
        BOOST_INT256_ADD_CARRY(carry, lhs.words[3], rhs.words[3], &r[3]);

        return from_words(static_cast<std::uint64_t>(r[3]), static_cast<std::uint64_t>(r[2]),
                           static_cast<std::uint64_t>(r[1]), static_cast<std::uint64_t>(r[0]));
    }

    #elif defined(BOOST_INT256_HAS_BUILTIN_ADDCLL) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        unsigned long long carry {};
        const auto r0 {__builtin_addcll(lhs.words[0], rhs.words[0], carry, &carry)};
        const auto r1 {__builtin_addcll(lhs.words[1], rhs.words[1], carry, &carry)};
        const auto r2 {__builtin_addcll(lhs.words[2], rhs.words[2], carry, &carry)};
        const auto r3 {__builtin_addcll(lhs.words[3], rhs.words[3], carry, &carry)};

        return from_words(static_cast<std::uint64_t>(r3), static_cast<std::uint64_t>(r2),
                           static_cast<std::uint64_t>(r1), static_cast<std::uint64_t>(r0));
    }

    #endif

    #if !defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    std::uint64_t r0 {};
    std::uint64_t r1 {};
    std::uint64_t r2 {};
    std::uint64_t r3 {};

    auto carry {add_carry(lhs.words[0], rhs.words[0], UINT64_C(0), r0)};
    carry = add_carry(lhs.words[1], rhs.words[1], carry, r1);
    carry = add_carry(lhs.words[2], rhs.words[2], carry, r2);
    add_carry(lhs.words[3], rhs.words[3], carry, r3);

    return from_words(r3, r2, r1, r0);

    #endif
}

// Logical left shift, sign-agnostic like uint256's own shift_left. Built through from_words
// rather than routing through uint256: that round trip measured a full 32-byte stack copy on
// the perf-parity asm pass when the helper was not always inlined
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr int256 shift_left(const int256& value, const unsigned count) noexcept
{
    BOOST_INT256_ASSERT_MSG(count < 256U, "Shift count is out of range");

    #if defined(BOOST_INT256_HAS_VECTORIZABLE_SHIFT)

    const auto words {u256_shl_words(value.words[0], value.words[1], value.words[2], value.words[3], count)};
    return from_words(words.w3, words.w2, words.w1, words.w0);

    #else

    const auto word_shift {count >> 6U};
    const auto bit_shift {count & 63U};

    if (bit_shift == 0U)
    {
        switch (word_shift)
        {
            case 0U:
                return value;
            case 1U:
                return from_words(value.words[2], value.words[1], value.words[0], UINT64_C(0));
            case 2U:
                return from_words(value.words[1], value.words[0], UINT64_C(0), UINT64_C(0));
            default:
                return from_words(value.words[0], UINT64_C(0), UINT64_C(0), UINT64_C(0));
        }
    }

    const auto complement {64U - bit_shift};

    switch (word_shift)
    {
        case 0U:
            return from_words((value.words[3] << bit_shift) | (value.words[2] >> complement),
                              (value.words[2] << bit_shift) | (value.words[1] >> complement),
                              (value.words[1] << bit_shift) | (value.words[0] >> complement),
                               value.words[0] << bit_shift);
        case 1U:
            return from_words((value.words[2] << bit_shift) | (value.words[1] >> complement),
                              (value.words[1] << bit_shift) | (value.words[0] >> complement),
                               value.words[0] << bit_shift,
                               UINT64_C(0));
        case 2U:
            return from_words((value.words[1] << bit_shift) | (value.words[0] >> complement),
                               value.words[0] << bit_shift,
                               UINT64_C(0),
                               UINT64_C(0));
        default:
            return from_words(value.words[0] << bit_shift, UINT64_C(0), UINT64_C(0), UINT64_C(0));
    }

    #endif
}

// Arithmetic right shift: the vacated bits are filled with the sign bit, unlike uint256's
// logical shift_right. count is already reduced to [0, 256) by the caller, exactly as for
// uint256's shift helpers
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr int256 shift_right_signed(const int256& value, const unsigned count) noexcept
{
    BOOST_INT256_ASSERT_MSG(count < 256U, "Shift count is out of range");

    #if defined(BOOST_INT256_HAS_VECTORIZABLE_SHIFT)

    const auto words {i256_shr_words(value.words[0], value.words[1], value.words[2], value.words[3], count)};
    return from_words(words.w3, words.w2, words.w1, words.w0);

    #else

    const auto fill {static_cast<std::uint64_t>(value.signed_high() >> 63)};
    const auto word_shift {count >> 6U};
    const auto bit_shift {count & 63U};

    if (bit_shift == 0U)
    {
        switch (word_shift)
        {
            case 0U:
                return value;
            case 1U:
                return from_words(fill, value.words[3], value.words[2], value.words[1]);
            case 2U:
                return from_words(fill, fill, value.words[3], value.words[2]);
            default:
                return from_words(fill, fill, fill, value.words[3]);
        }
    }

    const auto complement {64U - bit_shift};

    switch (word_shift)
    {
        case 0U:
            return from_words(static_cast<std::uint64_t>(value.signed_high() >> bit_shift),
                              (value.words[2] >> bit_shift) | (value.words[3] << complement),
                              (value.words[1] >> bit_shift) | (value.words[2] << complement),
                              (value.words[0] >> bit_shift) | (value.words[1] << complement));
        case 1U:
            return from_words(fill,
                              static_cast<std::uint64_t>(value.signed_high() >> bit_shift),
                              (value.words[2] >> bit_shift) | (value.words[3] << complement),
                              (value.words[1] >> bit_shift) | (value.words[2] << complement));
        case 2U:
            return from_words(fill, fill,
                              static_cast<std::uint64_t>(value.signed_high() >> bit_shift),
                              (value.words[2] >> bit_shift) | (value.words[3] << complement));
        default:
            return from_words(fill, fill, fill, static_cast<std::uint64_t>(value.signed_high() >> bit_shift));
    }

    #endif
}

} // namespace detail

//=====================================
// Float Conversion Operators
//=====================================

BOOST_INT256_HOST_DEVICE constexpr int256::operator float() const noexcept
{
    return detail::signed_words_to_float<float>(words);
}

BOOST_INT256_HOST_DEVICE constexpr int256::operator double() const noexcept
{
    return detail::signed_words_to_float<double>(words);
}

#if !defined(BOOST_INT256_HAS_GPU_SUPPORT)

constexpr int256::operator long double() const noexcept
{
    return detail::signed_words_to_float<long double>(words);
}

#endif // BOOST_INT256_HAS_GPU_SUPPORT

//=====================================
// Float Construction
//=====================================

// The magnitude is truncated toward zero using uint256's own ladder (which never
// materializes a floating point value at or above 2^256), then the sign is reapplied by
// negating the bit image. The 2^255 boundary is checked with an exact uint256 constant so
// no Float ever has to represent 2^255 itself, which would overflow to infinity for float
template <BOOST_INT256_FLOATING_POINT_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256::int256(Float f) noexcept
{
    // NaN fails both comparisons, and is left as the default-initialized zero
    if (!(f >= Float{0}) && !(f <= Float{0}))
    {
        return;
    }

    const bool negative {f < Float{0}};

    // Clang 5 rejects a const result here: it treats the words written by
    // uint256's constexpr constructor as const and the initialization fails.
    uint256 magnitude {negative ? -f : f};
    constexpr uint256 two_255 {UINT64_C(0x8000000000000000), UINT64_C(0), UINT64_C(0), UINT64_C(0)};

    if (negative)
    {
        *this = magnitude >= two_255 ? detail::from_words(UINT64_C(0x8000000000000000), UINT64_C(0), UINT64_C(0), UINT64_C(0))
                                      : detail::to_signed_bits(-magnitude);
    }
    else
    {
        *this = magnitude >= two_255 ? detail::from_words(UINT64_C(0x7FFFFFFFFFFFFFFF), UINT64_MAX, UINT64_MAX, UINT64_MAX)
                                      : detail::to_signed_bits(magnitude);
    }
}

//=====================================
// Unary Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator+(const int256& value) noexcept
{
    return value;
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator-(const int256& value) noexcept
{
    return detail::to_signed_bits(-detail::to_unsigned_bits(value));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator~(const int256& value) noexcept
{
    return detail::to_signed_bits(~detail::to_unsigned_bits(value));
}

//=====================================
// Builtin 128-bit operand forwarders
//=====================================

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

#define BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(op, return_type)                                                                                     \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const int256& lhs, const detail::builtin_i128 rhs) noexcept \
    {                                                                                                                                                      \
        return lhs op static_cast<int256>(rhs);                                                                                                            \
    }                                                                                                                                                      \
                                                                                                                                                             \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const detail::builtin_i128 lhs, const int256& rhs) noexcept \
    {                                                                                                                                                      \
        return static_cast<int256>(lhs) op rhs;                                                                                                            \
    }                                                                                                                                                      \
                                                                                                                                                             \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const int256& lhs, const detail::builtin_u128 rhs) noexcept \
    {                                                                                                                                                      \
        return lhs op static_cast<int256>(rhs);                                                                                                            \
    }                                                                                                                                                      \
                                                                                                                                                             \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR return_type operator op(const detail::builtin_u128 lhs, const int256& rhs) noexcept \
    {                                                                                                                                                      \
        return static_cast<int256>(lhs) op rhs;                                                                                                            \
    }

#endif // BOOST_INT256_HAS_INT128 || BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Equality Operators
//=====================================

// Bitwise: the two's complement bit pattern determines equality regardless of the
// interpretation. Written directly on the words, mirroring uint256's own operator==
// (including its SIMD fast paths) rather than going through to_unsigned_bits(): the
// perf-parity asm pass measured that indirection reconstructing each operand through
// scalar loads and a shuffle on x86-64 instead of the clean vector load below
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator==(const int256& lhs, const int256& rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_AVX2)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m256i a {};
        __m256i b {};
        std::memcpy(&a, lhs.words, sizeof(a));
        std::memcpy(&b, rhs.words, sizeof(b));

        return _mm256_movemask_epi8(_mm256_cmpeq_epi64(a, b)) == -1;
    }

    #elif defined(BOOST_INT256_HAS_SSE2)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m128i a_low {};
        __m128i a_high {};
        __m128i b_low {};
        __m128i b_high {};
        std::memcpy(&a_low, lhs.words, sizeof(a_low));
        std::memcpy(&a_high, lhs.words + 2, sizeof(a_high));
        std::memcpy(&b_low, rhs.words, sizeof(b_low));
        std::memcpy(&b_high, rhs.words + 2, sizeof(b_high));

        const auto equal {_mm_and_si128(_mm_cmpeq_epi32(a_low, b_low), _mm_cmpeq_epi32(a_high, b_high))};

        return _mm_movemask_epi8(equal) == 0xFFFF;
    }

    #endif

    return (lhs.words[0] == rhs.words[0]) & (lhs.words[1] == rhs.words[1]) &
           (lhs.words[2] == rhs.words[2]) & (lhs.words[3] == rhs.words[3]);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator==(const int256& lhs, const bool rhs) noexcept
{
    return (lhs.words[1] | lhs.words[2] | lhs.words[3]) == UINT64_C(0) && lhs.words[0] == static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator==(const bool lhs, const int256& rhs) noexcept
{
    return (rhs.words[1] | rhs.words[2] | rhs.words[3]) == UINT64_C(0) && rhs.words[0] == static_cast<std::uint64_t>(lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const int256& lhs, const SignedInteger rhs) noexcept
{
    return lhs == int256{rhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const SignedInteger lhs, const int256& rhs) noexcept
{
    return int256{lhs} == rhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return (lhs.words[1] | lhs.words[2] | lhs.words[3]) == UINT64_C(0) && lhs.words[0] == static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return (rhs.words[1] | rhs.words[2] | rhs.words[3]) == UINT64_C(0) && rhs.words[0] == static_cast<std::uint64_t>(lhs);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(==, bool)
#endif

//=====================================
// Inequality Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const int256& lhs, const int256& rhs) noexcept
{
    #if defined(BOOST_INT256_HAS_AVX2)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m256i a {};
        __m256i b {};
        std::memcpy(&a, lhs.words, sizeof(a));
        std::memcpy(&b, rhs.words, sizeof(b));

        return _mm256_movemask_epi8(_mm256_cmpeq_epi64(a, b)) != -1;
    }

    #elif defined(BOOST_INT256_HAS_SSE2)

    if (!BOOST_INT256_IS_CONSTANT_EVALUATED(lhs.words[0]))
    {
        __m128i a_low {};
        __m128i a_high {};
        __m128i b_low {};
        __m128i b_high {};
        std::memcpy(&a_low, lhs.words, sizeof(a_low));
        std::memcpy(&a_high, lhs.words + 2, sizeof(a_high));
        std::memcpy(&b_low, rhs.words, sizeof(b_low));
        std::memcpy(&b_high, rhs.words + 2, sizeof(b_high));

        const auto equal {_mm_and_si128(_mm_cmpeq_epi32(a_low, b_low), _mm_cmpeq_epi32(a_high, b_high))};

        return _mm_movemask_epi8(equal) != 0xFFFF;
    }

    #endif

    return (lhs.words[0] != rhs.words[0]) | (lhs.words[1] != rhs.words[1]) |
           (lhs.words[2] != rhs.words[2]) | (lhs.words[3] != rhs.words[3]);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const int256& lhs, const bool rhs) noexcept
{
    return (lhs.words[1] | lhs.words[2] | lhs.words[3]) != UINT64_C(0) || lhs.words[0] != static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const bool lhs, const int256& rhs) noexcept
{
    return (rhs.words[1] | rhs.words[2] | rhs.words[3]) != UINT64_C(0) || rhs.words[0] != static_cast<std::uint64_t>(lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const int256& lhs, const SignedInteger rhs) noexcept
{
    return lhs != int256{rhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const SignedInteger lhs, const int256& rhs) noexcept
{
    return int256{lhs} != rhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return (lhs.words[1] | lhs.words[2] | lhs.words[3]) != UINT64_C(0) || lhs.words[0] != static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return (rhs.words[1] | rhs.words[2] | rhs.words[3]) != UINT64_C(0) || rhs.words[0] != static_cast<std::uint64_t>(lhs);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(!=, bool)
#endif

//=====================================
// Less than Operators
//=====================================

// Flipping bit 63 of both operands turns a signed comparison into the unsigned borrow
// chain that uint256 already has, so this is the same instruction sequence plus two xors
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator<(const int256& lhs, const int256& rhs) noexcept
{
    constexpr std::uint64_t sign_bit {UINT64_C(0x8000000000000000)};
    const uint256 lu {lhs.words[3] ^ sign_bit, lhs.words[2], lhs.words[1], lhs.words[0]};
    const uint256 ru {rhs.words[3] ^ sign_bit, rhs.words[2], rhs.words[1], rhs.words[0]};

    return lu < ru;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const int256& lhs, const SignedInteger rhs) noexcept
{
    return lhs < int256{rhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const SignedInteger lhs, const int256& rhs) noexcept
{
    return int256{lhs} < rhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return lhs.signed_high() < 0 || ((lhs.words[1] | lhs.words[2] | lhs.words[3]) == UINT64_C(0) && lhs.words[0] < static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    // rhs.signed_high() only reports the sign, not the magnitude: a positive value with
    // words[1] or words[2] set but words[3] == 0 (anything in [2^64, 2^192)) still has
    // signed_high() == 0, so ">= 0" is the sign test and "upper != 0" alone already proves
    // rhs is bigger than any single-word lhs
    return rhs.signed_high() >= 0 && ((rhs.words[1] | rhs.words[2] | rhs.words[3]) != UINT64_C(0) || static_cast<std::uint64_t>(lhs) < rhs.words[0]);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(<, bool)
#endif

//=====================================
// Less Equal Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const int256& lhs, const int256& rhs) noexcept
{
    return !(rhs < lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const int256& lhs, const SignedInteger rhs) noexcept
{
    return !(int256{rhs} < lhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const SignedInteger lhs, const int256& rhs) noexcept
{
    return !(rhs < int256{lhs});
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return lhs.signed_high() < 0 || ((lhs.words[1] | lhs.words[2] | lhs.words[3]) == UINT64_C(0) && lhs.words[0] <= static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    // See the note in operator<(UnsignedInteger, const int256&) above: the sign test is
    // ">= 0", not "> 0", and "upper != 0" alone already proves rhs is the larger value
    return rhs.signed_high() >= 0 && ((rhs.words[1] | rhs.words[2] | rhs.words[3]) != UINT64_C(0) || static_cast<std::uint64_t>(lhs) <= rhs.words[0]);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(<=, bool)
#endif

//=====================================
// Greater Than Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator>(const int256& lhs, const int256& rhs) noexcept
{
    return rhs < lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const int256& lhs, const SignedInteger rhs) noexcept
{
    return int256{rhs} < lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const SignedInteger lhs, const int256& rhs) noexcept
{
    return rhs < int256{lhs};
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    // lhs.signed_high() only reports the sign, not the magnitude: a positive value with
    // words[1] or words[2] set but words[3] == 0 (anything in [2^64, 2^192)) still has
    // signed_high() == 0, so ">= 0" is the sign test and "upper != 0" alone already proves
    // lhs is bigger than any single-word rhs
    return lhs.signed_high() >= 0 && ((lhs.words[1] | lhs.words[2] | lhs.words[3]) != UINT64_C(0) || lhs.words[0] > static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return rhs.signed_high() < 0 || ((rhs.words[1] | rhs.words[2] | rhs.words[3]) == UINT64_C(0) && static_cast<std::uint64_t>(lhs) > rhs.words[0]);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(>, bool)
#endif

//=====================================
// Greater Equal Operators
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const int256& lhs, const int256& rhs) noexcept
{
    return !(lhs < rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const int256& lhs, const SignedInteger rhs) noexcept
{
    return !(lhs < int256{rhs});
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const SignedInteger lhs, const int256& rhs) noexcept
{
    return !(int256{lhs} < rhs);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    // See the note in operator>(const int256&, UnsignedInteger) above: the sign test is
    // ">= 0", not "> 0", and "upper != 0" alone already proves lhs is the larger value
    return lhs.signed_high() >= 0 && ((lhs.words[1] | lhs.words[2] | lhs.words[3]) != UINT64_C(0) || lhs.words[0] >= static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return rhs.signed_high() < 0 || ((rhs.words[1] | rhs.words[2] | rhs.words[3]) == UINT64_C(0) && static_cast<std::uint64_t>(lhs) >= rhs.words[0]);
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(>=, bool)
#endif

//=====================================
// Spaceship Operator
//=====================================

#ifdef BOOST_INT256_HAS_SPACESHIP_OPERATOR

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const int256& lhs, const int256& rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const int256& lhs, const SignedInteger rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const SignedInteger lhs, const int256& rhs) noexcept
{
    if (lhs < rhs)
    {
        return std::strong_ordering::less;
    }
    else if (lhs == rhs)
    {
        return std::strong_ordering::equivalent;
    }
    else
    {
        return std::strong_ordering::greater;
    }
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(<=>, std::strong_ordering)
#endif

#endif // BOOST_INT256_HAS_SPACESHIP_OPERATOR

//=====================================
// OR Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator|(const int256& lhs, const int256& rhs) noexcept
{
    return detail::to_signed_bits(detail::to_unsigned_bits(lhs) | detail::to_unsigned_bits(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator|(const int256& lhs, const SignedInteger rhs) noexcept
{
    const auto fill {rhs < 0 ? UINT64_MAX : UINT64_C(0)};
    return detail::from_words(lhs.words[3] | fill, lhs.words[2] | fill, lhs.words[1] | fill, lhs.words[0] | static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator|(const SignedInteger lhs, const int256& rhs) noexcept
{
    return rhs | lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator|(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::from_words(lhs.words[3], lhs.words[2], lhs.words[1], lhs.words[0] | static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator|(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return rhs | lhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(|, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator|=(const Integer rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator|=(const int256& rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator|=(const Integer rhs) noexcept
{
    *this = *this | rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// AND Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator&(const int256& lhs, const int256& rhs) noexcept
{
    return detail::to_signed_bits(detail::to_unsigned_bits(lhs) & detail::to_unsigned_bits(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator&(const int256& lhs, const SignedInteger rhs) noexcept
{
    const auto fill {rhs < 0 ? UINT64_MAX : UINT64_C(0)};
    return detail::from_words(lhs.words[3] & fill, lhs.words[2] & fill, lhs.words[1] & fill, lhs.words[0] & static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator&(const SignedInteger lhs, const int256& rhs) noexcept
{
    return rhs & lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator&(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::from_words(UINT64_C(0), UINT64_C(0), UINT64_C(0), lhs.words[0] & static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator&(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return rhs & lhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(&, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator&=(const Integer rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator&=(const int256& rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator&=(const Integer rhs) noexcept
{
    *this = *this & rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// XOR Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator^(const int256& lhs, const int256& rhs) noexcept
{
    return detail::to_signed_bits(detail::to_unsigned_bits(lhs) ^ detail::to_unsigned_bits(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator^(const int256& lhs, const SignedInteger rhs) noexcept
{
    const auto fill {rhs < 0 ? UINT64_MAX : UINT64_C(0)};
    return detail::from_words(lhs.words[3] ^ fill, lhs.words[2] ^ fill, lhs.words[1] ^ fill, lhs.words[0] ^ static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator^(const SignedInteger lhs, const int256& rhs) noexcept
{
    return rhs ^ lhs;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator^(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::from_words(lhs.words[3], lhs.words[2], lhs.words[1], lhs.words[0] ^ static_cast<std::uint64_t>(rhs));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator^(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return rhs ^ lhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(^, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator^=(const Integer rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator^=(const int256& rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator^=(const Integer rhs) noexcept
{
    *this = *this ^ rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Left Shift Operator
//=====================================

// Logical, and sign-agnostic like uint256's own shift
BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator<<(const int256& lhs, const Integer rhs) noexcept
{
    return detail::shift_left(lhs, static_cast<unsigned>(rhs));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator<<(const int256& lhs, const int256& rhs) noexcept
{
    return detail::shift_left(lhs, static_cast<unsigned>(rhs.words[0]));
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_u128 operator<<(const detail::builtin_u128 lhs, const int256& rhs) noexcept
{
    // On MSVC this is routed through the isolated-namespace helper (see config.hpp)
    // rather than a plain infix <<, to avoid an ambiguity with this library's own
    // operator<< (finding F12)
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return boost::int256_detail::builtin128_shl_u(lhs, rhs.words[0]);
    #else
    return lhs << static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_i128 operator<<(const detail::builtin_i128 lhs, const int256& rhs) noexcept
{
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return static_cast<detail::builtin_i128>(boost::int256_detail::builtin128_shl_u(static_cast<detail::builtin_u128>(lhs), rhs.words[0]));
    #else
    return lhs << static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

// The count flavor (library type on the left, MSVC's builtin 128-bit type on the
// right) needs the same dedicated exact match as uint256's own operator<< (finding
// F12): std::_Unsigned128/_Signed128's hidden friend and int256's operator<<(int256,
// int256) both need one user-defined conversion, on different arguments, and MSVC
// ties them otherwise
#ifdef BOOST_INT256_HAS_MSVC_INT128

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256 operator<<(const int256& lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256 operator<<(const int256& lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs << static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT256_HAS_MSVC_INT128

#endif

BOOST_INT256_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT256_HOST_DEVICE constexpr detail::promoted_t<Integer> operator<<(const Integer lhs, const int256& rhs) noexcept
{
    // Shifted in the unsigned domain: a negative left operand then gets the C++20
    // result in every language mode instead of undefined behavior before C++20
    using promoted = detail::promoted_t<Integer>;
    return static_cast<promoted>(static_cast<std::make_unsigned_t<promoted>>(static_cast<promoted>(lhs)) << rhs.words[0]);
}

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator<<=(const Integer rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator<<=(const int256& rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator<<=(const Integer rhs) noexcept
{
    *this = *this << rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Right Shift Operator
//=====================================

// Arithmetic: the vacated bits are filled with the sign bit
BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator>>(const int256& lhs, const Integer rhs) noexcept
{
    return detail::shift_right_signed(lhs, static_cast<unsigned>(rhs));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator>>(const int256& lhs, const int256& rhs) noexcept
{
    return detail::shift_right_signed(lhs, static_cast<unsigned>(rhs.words[0]));
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_u128 operator>>(const detail::builtin_u128 lhs, const int256& rhs) noexcept
{
    // On MSVC this is routed through the isolated-namespace helper (see config.hpp)
    // rather than a plain infix >>, to avoid an ambiguity with this library's own
    // operator>> (finding F12)
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return boost::int256_detail::builtin128_shr_u(lhs, rhs.words[0]);
    #else
    return lhs >> static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR detail::builtin_i128 operator>>(const detail::builtin_i128 lhs, const int256& rhs) noexcept
{
    // lhs stays signed (an arithmetic shift), only the count is unsigned
    #ifdef BOOST_INT256_HAS_MSVC_INT128
    return boost::int256_detail::builtin128_shr_i(lhs, rhs.words[0]);
    #else
    return lhs >> static_cast<detail::builtin_u128>(rhs.words[0]);
    #endif
}

// See the note above the analogous operator<< overloads (finding F12)
#ifdef BOOST_INT256_HAS_MSVC_INT128

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256 operator>>(const int256& lhs, const detail::builtin_u128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR int256 operator>>(const int256& lhs, const detail::builtin_i128 rhs) noexcept
{
    return lhs >> static_cast<std::uint64_t>(rhs);
}

#endif // BOOST_INT256_HAS_MSVC_INT128

#endif

BOOST_INT256_EXPORT template <typename Integer, std::enable_if_t<detail::is_any_integer_v<Integer> && (sizeof(Integer) * 8 <= 64), bool> = true>
BOOST_INT256_HOST_DEVICE constexpr detail::promoted_t<Integer> operator>>(const Integer lhs, const int256& rhs) noexcept
{
    return static_cast<detail::promoted_t<Integer>>(lhs) >> rhs.words[0];
}

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator>>=(const Integer rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator>>=(const int256& rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator>>=(const Integer rhs) noexcept
{
    *this = *this >> rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Increment and Decrement Operators
//=====================================

// Direct on this object's own words: going through to_unsigned_bits/uint256's own ++
// measured worse on the perf-parity asm pass. On x86-64 the branch-free form matches
// uint256 so loops can vectorize; elsewhere the early-exit ripple is kept
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator++() noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    const auto n0 {words[0] + UINT64_C(1)};
    const auto c0 {static_cast<std::uint64_t>(n0 == UINT64_C(0))};
    const auto n1 {words[1] + c0};
    const auto c1 {static_cast<std::uint64_t>(n1 < c0)};
    const auto n2 {words[2] + c1};
    const auto c2 {static_cast<std::uint64_t>(n2 < c1)};
    words[0] = n0;
    words[1] = n1;
    words[2] = n2;
    words[3] += c2;

    #else

    if (++words[0] == UINT64_C(0))
    {
        if (++words[1] == UINT64_C(0))
        {
            if (++words[2] == UINT64_C(0))
            {
                ++words[3];
            }
        }
    }

    #endif

    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256 int256::operator++(int) noexcept
{
    const auto temp {*this};
    ++(*this);
    return temp;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator--() noexcept
{
    #if defined(BOOST_INT256_HAS_VECTORIZABLE_ADD)

    const auto n0 {words[0] - UINT64_C(1)};
    const auto b0 {static_cast<std::uint64_t>(words[0] == UINT64_C(0))};
    const auto n1 {words[1] - b0};
    const auto b1 {static_cast<std::uint64_t>(n1 > words[1])};
    const auto n2 {words[2] - b1};
    const auto b2 {static_cast<std::uint64_t>(n2 > words[2])};
    words[0] = n0;
    words[1] = n1;
    words[2] = n2;
    words[3] -= b2;

    #else

    if (--words[0] == UINT64_MAX)
    {
        if (--words[1] == UINT64_MAX)
        {
            if (--words[2] == UINT64_MAX)
            {
                --words[3];
            }
        }
    }

    #endif

    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256 int256::operator--(int) noexcept
{
    const auto temp {*this};
    --(*this);
    return temp;
}

//=====================================
// Addition Operator
//=====================================

// The low 256 bits of a two's complement sum do not depend on sign, so this runs on the
// same carry chain as uint256's own addition (see detail::add_words_signed above)
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator+(const int256& lhs, const int256& rhs) noexcept
{
    return detail::add_words_signed(lhs, rhs);
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to an unsigned type, result still unsigned
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator+(const int256& lhs, const SignedInteger rhs) noexcept
{
    const auto lu {detail::to_unsigned_bits(lhs)};
    return detail::to_signed_bits(rhs < 0 ? detail::sub_words(lu, -static_cast<std::uint64_t>(rhs)) :
                                            detail::add_words(lu, static_cast<std::uint64_t>(rhs)));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator+(const SignedInteger lhs, const int256& rhs) noexcept
{
    return rhs + lhs;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator+(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::to_signed_bits(detail::add_words(detail::to_unsigned_bits(lhs), static_cast<std::uint64_t>(rhs)));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator+(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return rhs + lhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(+, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator+=(const Integer rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator+=(const int256& rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator+=(const Integer rhs) noexcept
{
    *this = *this + rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Subtraction Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator-(const int256& lhs, const int256& rhs) noexcept
{
    return detail::to_signed_bits(detail::sub_words(detail::to_unsigned_bits(lhs), detail::to_unsigned_bits(rhs)));
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to an unsigned type, result still unsigned
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator-(const int256& lhs, const SignedInteger rhs) noexcept
{
    const auto lu {detail::to_unsigned_bits(lhs)};
    return detail::to_signed_bits(rhs < 0 ? detail::add_words(lu, -static_cast<std::uint64_t>(rhs)) :
                                            detail::sub_words(lu, static_cast<std::uint64_t>(rhs)));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator-(const SignedInteger lhs, const int256& rhs) noexcept
{
    return int256{lhs} - rhs;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator-(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::to_signed_bits(detail::sub_words(detail::to_unsigned_bits(lhs), static_cast<std::uint64_t>(rhs)));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator-(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return int256{lhs} - rhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(-, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator-=(const Integer rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator-=(const int256& rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator-=(const Integer rhs) noexcept
{
    *this = *this - rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Absolute Value function
//=====================================

// Branch-free two's complement absolute value: (x ^ mask) - mask, where mask is all ones
// for a negative value and zero otherwise. abs(min()) is min(), matching the builtin
// signed integer types. Defined after operator^ and operator- (not a template, so an
// earlier definition would see only builtin candidates and be ambiguous)
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 abs(const int256& value) noexcept
{
    const auto s {static_cast<std::uint64_t>(value.signed_high() >> 63)};
    const auto mask {detail::from_words(s, s, s, s)};

    return (value ^ mask) - mask;
}

//=====================================
// Multiplication Operator
//=====================================

// The low 256 bits of a two's complement product do not depend on sign either, so the
// full int256 x int256 form runs on the bit image directly
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator*(const int256& lhs, const int256& rhs) noexcept
{
    return detail::to_signed_bits(detail::mul_words(detail::to_unsigned_bits(lhs), detail::to_unsigned_bits(rhs)));
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to unsigned type, result still unsigned
#endif

// A one-word scalar multiply of the sign-filled value would lose the upper words of the
// sign extension, so the magnitude is multiplied instead and the result negated
BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator*(const int256& lhs, const SignedInteger rhs) noexcept
{
    const auto abs_rhs {rhs < 0 ? -static_cast<std::uint64_t>(rhs) : static_cast<std::uint64_t>(rhs)};
    const auto result {detail::mul_words(detail::to_unsigned_bits(lhs), abs_rhs)};

    return rhs < 0 ? detail::to_signed_bits(-result) : detail::to_signed_bits(result);
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator*(const SignedInteger lhs, const int256& rhs) noexcept
{
    return rhs * lhs;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator*(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    return detail::to_signed_bits(detail::mul_words(detail::to_unsigned_bits(lhs), static_cast<std::uint64_t>(rhs)));
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator*(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    return rhs * lhs;
}

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(*, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator*=(const Integer rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator*=(const int256& rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator*=(const Integer rhs) noexcept
{
    *this = *this * rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Division Operator
//=====================================

// Division and modulo are computed entirely through uint256 magnitudes (to_unsigned_bits
// of abs(), never int256's own signed comparisons on an "abs" result), so a divisor of
// min() carries a magnitude of exactly 2^255, which upper_words correctly reports as
// wider than one word. This is the fix for Boost.Int128 defect A, which instead compared
// an abs() result with Boost.Int128's own signed operator> and divided by a bit pattern
// that still looked like a huge negative number

#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wassume"
#endif

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator/(const int256& lhs, const int256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_lhs {detail::to_unsigned_bits(abs(lhs))};
    const auto abs_rhs {detail::to_unsigned_bits(abs(rhs))};
    const auto negative_res {(lhs.signed_high() < 0) != (rhs.signed_high() < 0)};

    if (abs_lhs < abs_rhs)
    {
        return int256{};
    }

    uint256 quotient {};

    if ((abs_rhs.words[1] | abs_rhs.words[2] | abs_rhs.words[3]) == UINT64_C(0))
    {
        detail::one_word_div(abs_lhs, abs_rhs.words[0], quotient);
    }
    else
    {
        uint256 remainder {};
        detail::divide<false>(abs_lhs, abs_rhs, quotient, remainder);
    }

    const auto result {detail::to_signed_bits(quotient)};
    return negative_res ? -result : result;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator/(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0U))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_lhs {detail::to_unsigned_bits(abs(lhs))};
    uint256 quotient {};
    detail::one_word_div(abs_lhs, static_cast<std::uint64_t>(rhs), quotient);

    const auto result {detail::to_signed_bits(quotient)};
    return lhs.signed_high() < 0 ? -result : result;
}

// |rhs| for a min() divisor is exactly 2^255, which needs more than one word, so this
// branch (rather than a division) is what keeps that case from reaching a zero divisor
BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator/(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_rhs {detail::to_unsigned_bits(abs(rhs))};

    if ((abs_rhs.words[1] | abs_rhs.words[2] | abs_rhs.words[3]) != UINT64_C(0))
    {
        return int256{};
    }

    const auto quotient {static_cast<std::uint64_t>(lhs) / abs_rhs.words[0]};
    const auto result {detail::from_words(UINT64_C(0), UINT64_C(0), UINT64_C(0), quotient)};

    return rhs.signed_high() < 0 ? -result : result;
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to unsigned type, result still unsigned
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator/(const int256& lhs, const SignedInteger rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto negative_res {(lhs.signed_high() < 0) != (rhs < 0)};
    const auto abs_rhs {rhs < 0 ? -static_cast<std::uint64_t>(rhs) : static_cast<std::uint64_t>(rhs)};
    const auto abs_lhs {detail::to_unsigned_bits(abs(lhs))};

    uint256 quotient {};
    detail::one_word_div(abs_lhs, abs_rhs, quotient);

    const auto result {detail::to_signed_bits(quotient)};
    return negative_res ? -result : result;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator/(const SignedInteger lhs, const int256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_rhs {detail::to_unsigned_bits(abs(rhs))};

    if ((abs_rhs.words[1] | abs_rhs.words[2] | abs_rhs.words[3]) != UINT64_C(0))
    {
        return int256{};
    }

    const auto negative_res {(lhs < 0) != (rhs.signed_high() < 0)};
    const auto abs_lhs {lhs < 0 ? -static_cast<std::uint64_t>(lhs) : static_cast<std::uint64_t>(lhs)};
    const auto quotient {abs_lhs / abs_rhs.words[0]};
    const auto result {detail::from_words(UINT64_C(0), UINT64_C(0), UINT64_C(0), quotient)};

    return negative_res ? -result : result;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(/, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator/=(const Integer rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator/=(const int256& rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator/=(const Integer rhs) noexcept
{
    *this = *this / rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

//=====================================
// Modulo Operator
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator%(const int256& lhs, const int256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_lhs {detail::to_unsigned_bits(abs(lhs))};
    const auto abs_rhs {detail::to_unsigned_bits(abs(rhs))};
    const auto is_neg {lhs.signed_high() < 0};

    if (abs_lhs < abs_rhs)
    {
        return lhs;
    }

    uint256 remainder {};

    if ((abs_rhs.words[1] | abs_rhs.words[2] | abs_rhs.words[3]) == UINT64_C(0))
    {
        uint256 quotient {};
        std::uint64_t word_remainder {};
        detail::one_word_div(abs_lhs, abs_rhs.words[0], quotient, word_remainder);
        remainder = uint256{UINT64_C(0), UINT64_C(0), UINT64_C(0), word_remainder};
    }
    else
    {
        uint256 quotient {};
        detail::divide<true>(abs_lhs, abs_rhs, quotient, remainder);
    }

    const auto result {detail::to_signed_bits(remainder)};
    return is_neg ? -result : result;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator%(const int256& lhs, const UnsignedInteger rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0U))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_lhs {detail::to_unsigned_bits(abs(lhs))};
    uint256 quotient {};
    std::uint64_t remainder {};
    detail::one_word_div(abs_lhs, static_cast<std::uint64_t>(rhs), quotient, remainder);

    const auto result {detail::from_words(UINT64_C(0), UINT64_C(0), UINT64_C(0), remainder)};
    return lhs.signed_high() < 0 ? -result : result;
}

// |rhs| for a min() divisor is exactly 2^255, which needs more than one word, so this
// branch (rather than a modulo) is what keeps that case from reaching a zero divisor.
// This is the exact shape of Boost.Int128 defect A
BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_UNSIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator%(const UnsignedInteger lhs, const int256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_rhs {detail::to_unsigned_bits(abs(rhs))};

    if ((abs_rhs.words[1] | abs_rhs.words[2] | abs_rhs.words[3]) != UINT64_C(0))
    {
        return int256{lhs};
    }

    const auto remainder {static_cast<std::uint64_t>(lhs) % abs_rhs.words[0]};
    return int256{remainder};
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to unsigned type, result still unsigned
#endif

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator%(const int256& lhs, const SignedInteger rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_rhs {rhs < 0 ? -static_cast<std::uint64_t>(rhs) : static_cast<std::uint64_t>(rhs)};
    const auto abs_lhs {detail::to_unsigned_bits(abs(lhs))};

    uint256 quotient {};
    std::uint64_t remainder {};
    detail::one_word_div(abs_lhs, abs_rhs, quotient, remainder);

    const auto result {detail::from_words(UINT64_C(0), UINT64_C(0), UINT64_C(0), remainder)};
    return lhs.signed_high() < 0 ? -result : result;
}

BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_SIGNED_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256 operator%(const SignedInteger lhs, const int256& rhs) noexcept
{
    if (BOOST_INT256_UNLIKELY(rhs == 0))
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_rhs {detail::to_unsigned_bits(abs(rhs))};

    if ((abs_rhs.words[1] | abs_rhs.words[2] | abs_rhs.words[3]) != UINT64_C(0))
    {
        return int256{lhs};
    }

    const auto abs_lhs {lhs < 0 ? -static_cast<std::uint64_t>(lhs) : static_cast<std::uint64_t>(lhs)};
    const auto remainder {abs_lhs % abs_rhs.words[0]};
    const auto result {detail::from_words(UINT64_C(0), UINT64_C(0), UINT64_C(0), remainder)};

    return lhs < 0 ? -result : result;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP(%, int256)
#endif

template <BOOST_INT256_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator%=(const Integer rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator%=(const int256& rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

#ifdef BOOST_INT256_HAS_MSVC_INT128

template <BOOST_INT256_128BIT_INTEGER_CONCEPT>
BOOST_INT256_HOST_DEVICE inline int256& int256::operator%=(const Integer rhs) noexcept
{
    *this = *this % rhs;
    return *this;
}

#endif // BOOST_INT256_HAS_MSVC_INT128

#if defined(__clang__)
#  pragma clang diagnostic pop
#endif

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
#undef BOOST_INT256_DETAIL_I256_BUILTIN128_BINARY_OP
#endif

//=====================================
// Built-in Integer Compound Assignment
//=====================================

// Compound assignment with a built-in integer on the left. Each of these is the binary
// operator above followed by a conversion back to Integer, matching what the builtin does

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4804) // Unsafe use of type bool in operation
#endif

#define BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(op, compound_op)                                                    \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_INTEGER_CONCEPT>                                                \
    BOOST_INT256_HOST_DEVICE constexpr Integer& operator compound_op(Integer& lhs, const int256& rhs) noexcept          \
    {                                                                                                                    \
        lhs = static_cast<Integer>(lhs op rhs);                                                                          \
        return lhs;                                                                                                      \
    }

BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(|, |=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(&, &=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(^, ^=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(+, +=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(-, -=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(*, *=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(/, /=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(%, %=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(<<, <<=)
BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP(>>, >>=)

#undef BOOST_INT256_DETAIL_I256_INTEGER_COMPOUND_OP

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

//=====================================
// Floating Point Operators
//=====================================

#ifdef __clang__
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wfloat-equal"
#elif defined(__GNUC__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wfloat-equal"
#endif

#define BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(op, return_type)                                                        \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                         \
    BOOST_INT256_HOST_DEVICE constexpr return_type operator op(const int256& lhs, const Float rhs) noexcept             \
    {                                                                                                                    \
        return static_cast<Float>(lhs) op rhs;                                                                           \
    }                                                                                                                    \
                                                                                                                          \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                         \
    BOOST_INT256_HOST_DEVICE constexpr return_type operator op(const Float lhs, const int256& rhs) noexcept             \
    {                                                                                                                    \
        return lhs op static_cast<Float>(rhs);                                                                           \
    }

BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(+, Float)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(-, Float)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(*, Float)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(/, Float)

BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(==, bool)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(!=, bool)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(<, bool)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(<=, bool)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(>, bool)
BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(>=, bool)

#ifdef BOOST_INT256_HAS_SPACESHIP_OPERATOR

BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP(<=>, std::partial_ordering)

#endif // BOOST_INT256_HAS_SPACESHIP_OPERATOR

#undef BOOST_INT256_DETAIL_I256_FLOAT_BINARY_OP

#define BOOST_INT256_DETAIL_I256_FLOAT_COMPOUND_OP(op, compound_op)                                                      \
    template <BOOST_INT256_FLOATING_POINT_CONCEPT>                                                                       \
    BOOST_INT256_HOST_DEVICE constexpr int256& int256::operator compound_op(const Float rhs) noexcept                   \
    {                                                                                                                    \
        *this = static_cast<int256>(static_cast<Float>(*this) op rhs);                                                  \
        return *this;                                                                                                   \
    }                                                                                                                    \
                                                                                                                          \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                         \
    BOOST_INT256_HOST_DEVICE constexpr Float& operator compound_op(Float& lhs, const int256& rhs) noexcept              \
    {                                                                                                                    \
        lhs compound_op static_cast<Float>(rhs);                                                                         \
        return lhs;                                                                                                      \
    }

BOOST_INT256_DETAIL_I256_FLOAT_COMPOUND_OP(+, +=)
BOOST_INT256_DETAIL_I256_FLOAT_COMPOUND_OP(-, -=)
BOOST_INT256_DETAIL_I256_FLOAT_COMPOUND_OP(*, *=)
BOOST_INT256_DETAIL_I256_FLOAT_COMPOUND_OP(/, /=)

#undef BOOST_INT256_DETAIL_I256_FLOAT_COMPOUND_OP

#ifdef __clang__
#  pragma clang diagnostic pop
#elif defined(__GNUC__)
#  pragma GCC diagnostic pop
#endif

#define BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP(op)                                                                    \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                         \
    BOOST_INT256_HOST_DEVICE int256 operator op(const int256& lhs, Float rhs) = delete;                                 \
                                                                                                                          \
    BOOST_INT256_EXPORT template <BOOST_INT256_DEFAULTED_FLOATING_POINT_CONCEPT>                                         \
    BOOST_INT256_HOST_DEVICE int256 operator op(Float lhs, const int256& rhs) = delete;

BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP(%)
BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP(&)
BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP(|)
BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP(^)
BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP(<<)
BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP(>>)

#undef BOOST_INT256_DETAIL_I256_FLOAT_DELETED_OP

namespace detail {

template <bool>
class numeric_limits_impl_i256
{
public:

    // Member constants
    static constexpr bool is_specialized = true;
    static constexpr bool is_signed = true;
    static constexpr bool is_integer = true;
    static constexpr bool is_exact = true;
    static constexpr bool has_infinity = false;
    static constexpr bool has_quiet_NaN = false;
    static constexpr bool has_signaling_NaN = false;

    // C++23 deprecated the following two members
    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    #elif defined(_MSC_VER)
    #  pragma warning(push)
    #  pragma warning(disable:4996)
    #endif

    static constexpr std::float_denorm_style has_denorm = std::denorm_absent;
    static constexpr bool has_denorm_loss = false;

    #if defined(__GNUC__) && __cplusplus > 202002L
    #  pragma GCC diagnostic pop
    #elif defined(_MSC_VER)
    #  pragma warning(pop)
    #endif

    static constexpr std::float_round_style round_style = std::round_toward_zero;
    static constexpr bool is_iec559 = false;
    static constexpr bool is_bounded = true;
    static constexpr bool is_modulo = true;
    static constexpr int digits = 255;
    static constexpr int digits10 = 76;
    static constexpr int max_digits10 = 0;
    static constexpr int radix = 2;
    static constexpr int min_exponent = 0;
    static constexpr int min_exponent10 = 0;
    static constexpr int max_exponent = 0;
    static constexpr int max_exponent10 = 0;
    static constexpr bool traps = std::numeric_limits<std::uint64_t>::traps;
    static constexpr bool tinyness_before = false;

    // Member functions
    BOOST_INT256_HOST_DEVICE static constexpr auto (min)        () -> boost::int256::int256 { return {INT64_MIN, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto lowest       () -> boost::int256::int256 { return {INT64_MIN, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto (max)        () -> boost::int256::int256 { return {INT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto epsilon      () -> boost::int256::int256 { return {0, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto round_error  () -> boost::int256::int256 { return {0, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto infinity     () -> boost::int256::int256 { return {0, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto quiet_NaN    () -> boost::int256::int256 { return {0, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto signaling_NaN() -> boost::int256::int256 { return {0, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
    BOOST_INT256_HOST_DEVICE static constexpr auto denorm_min   () -> boost::int256::int256 { return {0, UINT64_C(0), UINT64_C(0), UINT64_C(0)}; }
};

#if !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L

template <bool b> constexpr bool numeric_limits_impl_i256<b>::is_specialized;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::is_signed;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::is_integer;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::is_exact;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::has_infinity;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::has_quiet_NaN;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::has_signaling_NaN;

#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable:4996)
#endif

template <bool b> constexpr std::float_denorm_style numeric_limits_impl_i256<b>::has_denorm;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::has_denorm_loss;

#if defined(__GNUC__) && __cplusplus > 202002L
#  pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#  pragma warning(pop)
#endif

template <bool b> constexpr std::float_round_style numeric_limits_impl_i256<b>::round_style;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::is_iec559;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::is_bounded;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::is_modulo;
template <bool b> constexpr int numeric_limits_impl_i256<b>::digits;
template <bool b> constexpr int numeric_limits_impl_i256<b>::digits10;
template <bool b> constexpr int numeric_limits_impl_i256<b>::max_digits10;
template <bool b> constexpr int numeric_limits_impl_i256<b>::radix;
template <bool b> constexpr int numeric_limits_impl_i256<b>::min_exponent;
template <bool b> constexpr int numeric_limits_impl_i256<b>::min_exponent10;
template <bool b> constexpr int numeric_limits_impl_i256<b>::max_exponent;
template <bool b> constexpr int numeric_limits_impl_i256<b>::max_exponent10;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::traps;
template <bool b> constexpr bool numeric_limits_impl_i256<b>::tinyness_before;

#endif // !defined(__cpp_inline_variables) || __cpp_inline_variables < 201606L

} // namespace detail

} // namespace int256
} // namespace boost

namespace std {

#ifdef __clang__
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wmismatched-tags"
#endif

template <>
class numeric_limits<boost::int256::int256> :
    public boost::int256::detail::numeric_limits_impl_i256<true> {};

#ifdef __clang__
#  pragma clang diagnostic pop
#endif

} // namespace std

#endif // BOOST_INT256_DETAIL_INT256_IMP_HPP
// ===== END boost/int256/detail/int256_imp.hpp =====
// ===== BEGIN boost/int256/detail/conversions.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_CONVERSIONS_HPP
#define BOOST_INT256_DETAIL_CONVERSIONS_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/uint256_imp.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/int256_imp.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <type_traits>

#endif

namespace boost {
namespace int256 {

namespace detail {

// The single definition shared by every header that needs to accept both 256-bit types
// (byte_conversions.hpp used to keep its own uint256-only copy of this)
template <typename T>
struct valid_overload
{
    static constexpr bool value = std::is_same<T, uint256>::value || std::is_same<T, int256>::value;
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_valid_overload_v = valid_overload<T>::value;

} // namespace detail

// Bit copies both ways
BOOST_INT256_HOST_DEVICE constexpr int256::int256(const uint256& v) noexcept :
    words {v.words[0], v.words[1], v.words[2], v.words[3]} {}

BOOST_INT256_HOST_DEVICE constexpr uint256::uint256(const int256& v) noexcept :
    words {v.words[0], v.words[1], v.words[2], v.words[3]} {}

//=====================================
// Comparison Operators
//
// The usual arithmetic conversions: both operands become uint256, so int256{-1} < uint256{1}
// is false, exactly as long long{-1} < (unsigned long long){1} is false
//=====================================

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4127)
#endif

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) == static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) != static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool operator<(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) < static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool operator<=(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) <= static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool operator>(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) > static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool operator>=(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) >= static_cast<uint256>(rhs);
}

#ifdef BOOST_INT256_HAS_SPACESHIP_OPERATOR

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) <=> static_cast<uint256>(rhs);
}

#endif

//=====================================
// Arithmetic and Bitwise Operators
//
// The usual arithmetic conversions again: both operands become uint256 and the result is
// uint256
//=====================================

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator+(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) + static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator-(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) - static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator*(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) * static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator/(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) / static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator%(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) % static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator|(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) | static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator&(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) & static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::is_valid_overload_v<T> && detail::is_valid_overload_v<U> && !std::is_same<T, U>::value, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr uint256 operator^(const T& lhs, const U& rhs) noexcept
{
    return static_cast<uint256>(lhs) ^ static_cast<uint256>(rhs);
}

//=====================================
// Cross-type Shift Operators
//
// A shift takes its value and its result type from the left operand, and only the count
// from the right, exactly as for every other mixed shift in this library. int256's own
// operator>> is arithmetic, so routing through it (rather than through the uint256
// domain) is what keeps a negative int256 shifted by a uint256 count arithmetic too
//=====================================

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator<<(const int256& lhs, const uint256& rhs) noexcept
{
    return lhs << static_cast<int256>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator<<(const uint256& lhs, const int256& rhs) noexcept
{
    return lhs << static_cast<uint256>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator>>(const int256& lhs, const uint256& rhs) noexcept
{
    return lhs >> static_cast<int256>(rhs);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator>>(const uint256& lhs, const int256& rhs) noexcept
{
    return lhs >> static_cast<uint256>(rhs);
}

//=====================================
// Cross-type Compound Assignment
//=====================================

#define BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(op, compound_op)                                          \
    BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256& operator compound_op(int256& lhs, const uint256& rhs) noexcept \
    {                                                                                                       \
        lhs = static_cast<int256>(static_cast<uint256>(lhs) op rhs);                                        \
        return lhs;                                                                                         \
    }

BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(|, |=)
BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(&, &=)
BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(^, ^=)
BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(+, +=)
BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(-, -=)
BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(*, *=)
BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(/, /=)
BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP(%, %=)

#undef BOOST_INT256_DETAIL_I256_U256_COMPOUND_OP

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256& operator<<=(int256& lhs, const uint256& rhs) noexcept
{
    lhs = lhs << rhs;
    return lhs;
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256& operator>>=(int256& lhs, const uint256& rhs) noexcept
{
    lhs = lhs >> rhs;
    return lhs;
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_CONVERSIONS_HPP
// ===== END boost/int256/detail/conversions.hpp =====
// ===== BEGIN boost/int256/detail/int128_interop.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_INT128_INTEROP_HPP
#define BOOST_INT256_DETAIL_INT128_INTEROP_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/traits.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/uint256_imp.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/int256_imp.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/conversions.hpp

// Interoperability with Boost.Int128's uint128 and int128. This header never includes
// <boost/int128.hpp>: everything below exists only when the user already included it
// before this library, so neither library drags the other in. A module build cannot
// see the other library's macros, so it is skipped there
#if defined(BOOST_INT128_INT128_HPP) && !defined(BOOST_INT256_BUILD_MODULE)

namespace boost {
namespace int256 {
namespace detail {

template <>
struct int128_interop<boost::int128::uint128>
{
    static constexpr bool value {true};
    static constexpr bool is_signed {false};

    static BOOST_INT256_HOST_DEVICE constexpr boost::int128::uint128 from_words(const std::uint64_t hi, const std::uint64_t lo) noexcept
    {
        return boost::int128::uint128{hi, lo};
    }
};

template <>
struct int128_interop<boost::int128::int128>
{
    static constexpr bool value {true};
    static constexpr bool is_signed {true};

    static BOOST_INT256_HOST_DEVICE constexpr boost::int128::int128 from_words(const std::uint64_t hi, const std::uint64_t lo) noexcept
    {
        return boost::int128::int128{static_cast<std::int64_t>(hi), lo};
    }
};

} // namespace detail

//=====================================
// Binary Operators
//=====================================

// Each of these converts the Boost.Int128 operand to the 256-bit type and re-dispatches,
// which is the usual arithmetic conversion a builtin 128-bit operand gets as well: the
// signed int128 sign fills, and the result has the type of the 256-bit operand
#define BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(op, wide_type, return_type)                                               \
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>                                                                   \
    BOOST_INT256_HOST_DEVICE constexpr return_type operator op(const wide_type& lhs, const Int128Type rhs) noexcept            \
    {                                                                                                                          \
        return lhs op wide_type{rhs};                                                                                          \
    }                                                                                                                          \
                                                                                                                               \
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>                                                                   \
    BOOST_INT256_HOST_DEVICE constexpr return_type operator op(const Int128Type lhs, const wide_type& rhs) noexcept            \
    {                                                                                                                          \
        return wide_type{lhs} op rhs;                                                                                          \
    }

#define BOOST_INT256_DETAIL_INT128_INTEROP_ALL_BINARY_OPS(wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(==, wide_type, bool)                                                          \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(!=, wide_type, bool)                                                          \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(<, wide_type, bool)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(<=, wide_type, bool)                                                          \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(>, wide_type, bool)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(>=, wide_type, bool)                                                          \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(|, wide_type, wide_type)                                                      \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(&, wide_type, wide_type)                                                      \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(^, wide_type, wide_type)                                                      \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(+, wide_type, wide_type)                                                      \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(-, wide_type, wide_type)                                                      \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(*, wide_type, wide_type)                                                      \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(/, wide_type, wide_type)                                                      \
    BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(%, wide_type, wide_type)

BOOST_INT256_DETAIL_INT128_INTEROP_ALL_BINARY_OPS(uint256)
BOOST_INT256_DETAIL_INT128_INTEROP_ALL_BINARY_OPS(int256)

#ifdef BOOST_INT256_HAS_SPACESHIP_OPERATOR

BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(<=>, uint256, std::strong_ordering)
BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP(<=>, int256, std::strong_ordering)

#endif // BOOST_INT256_HAS_SPACESHIP_OPERATOR

#undef BOOST_INT256_DETAIL_INT128_INTEROP_ALL_BINARY_OPS
#undef BOOST_INT256_DETAIL_INT128_INTEROP_BINARY_OP

//=====================================
// Shift Operators
//=====================================

// As for the builtins, a shift takes its value and its result type from the left operand
// alone, and only the count from the right. A count of 2^64 or more is undefined anyway,
// so only the low word of it is used
#define BOOST_INT256_DETAIL_INT128_INTEROP_SHIFT_OP(op, wide_type)                                                             \
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>                                                                   \
    BOOST_INT256_HOST_DEVICE constexpr wide_type operator op(const wide_type& lhs, const Int128Type rhs) noexcept              \
    {                                                                                                                          \
        return lhs op rhs.low;                                                                                                 \
    }                                                                                                                          \
                                                                                                                               \
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>                                                                   \
    BOOST_INT256_HOST_DEVICE constexpr Int128Type operator op(const Int128Type lhs, const wide_type& rhs) noexcept             \
    {                                                                                                                          \
        return lhs op rhs.words[0];                                                                                            \
    }

BOOST_INT256_DETAIL_INT128_INTEROP_SHIFT_OP(<<, uint256)
BOOST_INT256_DETAIL_INT128_INTEROP_SHIFT_OP(>>, uint256)
BOOST_INT256_DETAIL_INT128_INTEROP_SHIFT_OP(<<, int256)
BOOST_INT256_DETAIL_INT128_INTEROP_SHIFT_OP(>>, int256)

#undef BOOST_INT256_DETAIL_INT128_INTEROP_SHIFT_OP

//=====================================
// Compound Assignment
//=====================================

// Both operand orders, each applying the binary operator above. With the Boost.Int128 type
// on the left, the result keeps its low 128 bits as the builtin compound operators do. With
// uint256 or int256 on the left an exact match is needed: int256 op= uint128 would otherwise
// tie int256's own member against the mixed operator taking a uint256
#define BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(op, compound_op, wide_type)                                             \
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>                                                                   \
    BOOST_INT256_HOST_DEVICE constexpr wide_type& operator compound_op(wide_type& lhs, const Int128Type rhs) noexcept          \
    {                                                                                                                          \
        lhs = lhs op rhs;                                                                                                      \
        return lhs;                                                                                                            \
    }                                                                                                                          \
                                                                                                                               \
    template <BOOST_INT256_DEFAULTED_INT128_INTEROP_CONCEPT>                                                                   \
    BOOST_INT256_HOST_DEVICE constexpr Int128Type& operator compound_op(Int128Type& lhs, const wide_type& rhs) noexcept        \
    {                                                                                                                          \
        lhs = detail::convert_to<Int128Type>(lhs op rhs);                                                                      \
        return lhs;                                                                                                            \
    }

#define BOOST_INT256_DETAIL_INT128_INTEROP_ALL_COMPOUND_OPS(wide_type)                                                         \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(|, |=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(&, &=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(^, ^=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(+, +=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(-, -=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(*, *=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(/, /=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(%, %=, wide_type)                                                           \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(<<, <<=, wide_type)                                                         \
    BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP(>>, >>=, wide_type)

BOOST_INT256_DETAIL_INT128_INTEROP_ALL_COMPOUND_OPS(uint256)
BOOST_INT256_DETAIL_INT128_INTEROP_ALL_COMPOUND_OPS(int256)

#undef BOOST_INT256_DETAIL_INT128_INTEROP_ALL_COMPOUND_OPS
#undef BOOST_INT256_DETAIL_INT128_INTEROP_COMPOUND_OP

} // namespace int256
} // namespace boost

#endif // BOOST_INT128_INT128_HPP && !BOOST_INT256_BUILD_MODULE

#endif // BOOST_INT256_DETAIL_INT128_INTEROP_HPP
// ===== END boost/int256/detail/int128_interop.hpp =====

#endif // BOOST_INT256_INT256_HPP
// ===== END boost/int256/int256.hpp =====
// ===== BEGIN boost/int256/bit.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_BIT_HPP
#define BOOST_INT256_BIT_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/clz.hpp
// ===== BEGIN boost/int256/detail/ctz.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_CTZ_HPP
#define BOOST_INT256_DETAIL_CTZ_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <limits>
#include <cstdint>

#endif

namespace boost {
namespace int256 {
namespace detail {

BOOST_INT256_TEST_EXPORT namespace impl {

#if BOOST_INT256_HAS_BUILTIN(__builtin_ctz) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

constexpr int countr_impl(unsigned int x) noexcept
{
    return x ? __builtin_ctz(x) : std::numeric_limits<unsigned int>::digits;
}

constexpr int countr_impl(unsigned long x) noexcept
{
    return x ? __builtin_ctzl(x) : std::numeric_limits<unsigned long>::digits;
}

constexpr int countr_impl(unsigned long long x) noexcept
{
    return x ? __builtin_ctzll(x) : std::numeric_limits<unsigned long long>::digits;
}

#endif

#if !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

BOOST_INT256_INLINE_CONSTEXPR int countr_mod37[37] = {
    32, 0, 1, 26, 2, 23, 27, 0,
    3, 16, 24, 30, 28, 11, 0, 13,
    4, 7, 17, 0, 25, 22, 31, 15,
    29, 10, 12, 6, 0, 21, 14, 9,
    5, 20, 8, 19, 18
};

#endif

#if defined(_MSC_VER) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION) && !BOOST_INT256_HAS_BUILTIN(__builtin_ctz)

#pragma warning(push)
#pragma warning(disable : 4146) // unary minus operator applied to unsigned type, result still unsigned

constexpr int countr_impl(std::uint32_t x) noexcept
{
    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        return countr_mod37[(-x & x) % 37]; // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanForward(&r, x))
        {
            return static_cast<int>(r);
        }
        else
        {
            return 32;
        }
    }
}

#pragma warning(pop)

#elif !BOOST_INT256_HAS_BUILTIN(__builtin_ctz) || (defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4146) // unary minus operator applied to unsigned type, result still unsigned
#endif

BOOST_INT256_HOST_DEVICE constexpr int countr_impl(std::uint32_t x) noexcept
{
    #if defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA)

    constexpr int countr_mod37[37] = {
        32, 0, 1, 26, 2, 23, 27, 0,
        3, 16, 24, 30, 28, 11, 0, 13,
        4, 7, 17, 0, 25, 22, 31, 15,
        29, 10, 12, 6, 0, 21, 14, 9,
        5, 20, 8, 19, 18
    };

    #endif

    return countr_mod37[(-x & x) % 37];
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif

#endif

#if (defined(_M_AMD64) || defined(_M_ARM64)) && !defined(__GNUC__) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION) && !BOOST_INT256_HAS_BUILTIN(__builtin_ctz) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

constexpr int countr_impl(std::uint64_t x) noexcept
{
    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        return static_cast<std::uint32_t>(x) != 0 ? countr_impl(static_cast<std::uint32_t>(x)) : countr_impl(static_cast<std::uint32_t>(x >> 32)) + 32; // LCOV_EXCL_LINE
    }
    else
    {
        unsigned long r {};

        if (_BitScanForward64(&r, x))
        {
            return static_cast<int>(r);
        }
        else
        {
            return 64;
        }
    }
}

#elif !BOOST_INT256_HAS_BUILTIN(__builtin_ctz) || (defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

BOOST_INT256_HOST_DEVICE constexpr int countr_impl(std::uint64_t x) noexcept
{
    return static_cast<std::uint32_t>(x) != 0 ? countr_impl(static_cast<std::uint32_t>(x)) :
                                                countr_impl(static_cast<std::uint32_t>(x >> 32)) + 32;
}

#endif

} // namespace impl

// Number of trailing zero bits of a 32-bit or 64-bit word
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr int countr_zero(T x) noexcept
{
    static_assert(std::numeric_limits<T>::is_integer && !std::numeric_limits<T>::is_signed,
                  "Can only count with unsigned integers");

    return impl::countr_impl(x);
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_CTZ_HPP
// ===== END boost/int256/detail/ctz.hpp =====

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>

#endif

namespace boost {
namespace int256 {

// Counts the leading zero bits, returning 256 for a zero argument. There is no
// 256-bit clz builtin, so the first nonzero word from the top decides.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int countl_zero(const uint256& x) noexcept
{
    if (x.words[3] != UINT64_C(0))
    {
        return detail::countl_zero(x.words[3]);
    }

    if (x.words[2] != UINT64_C(0))
    {
        return 64 + detail::countl_zero(x.words[2]);
    }

    if (x.words[1] != UINT64_C(0))
    {
        return 128 + detail::countl_zero(x.words[1]);
    }

    return 192 + detail::countl_zero(x.words[0]);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int countl_one(const uint256& x) noexcept
{
    return countl_zero(~x);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int bit_width(const uint256& x) noexcept
{
    return x ? 256 - countl_zero(x) : 0;
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 bit_ceil(const uint256& x) noexcept
{
    // __builtin_stdc_bit_ceil not available, but this is equivalent
    return x <= 1U ? uint256{1U} : uint256{2U} << (255 - countl_zero(x - 1U));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 bit_floor(const uint256& x) noexcept
{
    // __builtin_stdc_bit_floor not available, but this is equivalent
    return x == 0U ? uint256{} : uint256{1U} << (255 - countl_zero(x));
}

// Counts the trailing zero bits, returning 256 for a zero argument
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int countr_zero(const uint256& x) noexcept
{
    if (x.words[0] != UINT64_C(0))
    {
        return detail::countr_zero(x.words[0]);
    }

    if (x.words[1] != UINT64_C(0))
    {
        return 64 + detail::countr_zero(x.words[1]);
    }

    if (x.words[2] != UINT64_C(0))
    {
        return 128 + detail::countr_zero(x.words[2]);
    }

    return 192 + detail::countr_zero(x.words[3]);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int countr_one(const uint256& x) noexcept
{
    return countr_zero(~x);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 rotl(const uint256& x, const int s) noexcept
{
    // __builtin_stdc_rotate_left not available
    constexpr auto mask {255U};
    return x << (static_cast<unsigned>(s) & mask) | x >> (static_cast<unsigned>(-s) & mask);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 rotr(const uint256& x, const int s) noexcept
{
    // __builtin_stdc_rotate_right not available
    constexpr auto mask {255U};
    return x >> (static_cast<unsigned>(s) & mask) | x << (static_cast<unsigned>(-s) & mask);
}

namespace impl {

BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr int popcount_impl(std::uint64_t x) noexcept
{
    x = x - ((x >> 1U) & UINT64_C(0x5555555555555555));
    x = (x & UINT64_C(0x3333333333333333)) + ((x >> 2U) & UINT64_C(0x3333333333333333));
    x = (x + (x >> 4U)) & UINT64_C(0x0F0F0F0F0F0F0F0F);

    return static_cast<int>((x * UINT64_C(0x0101010101010101)) >> 56U);
}

// The exact-match overload above is selected for the 64-bit words
BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr int popcount_impl(const uint256& x) noexcept
{
    return popcount_impl(x.words[0]) + popcount_impl(x.words[1]) +
           popcount_impl(x.words[2]) + popcount_impl(x.words[3]);
}

} // namespace impl

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int popcount(const uint256& x) noexcept
{
    #if BOOST_INT256_HAS_BUILTIN(__builtin_popcountll) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

    return __builtin_popcountll(x.words[0]) + __builtin_popcountll(x.words[1]) +
           __builtin_popcountll(x.words[2]) + __builtin_popcountll(x.words[3]);

    #elif defined(_M_AMD64) && !defined(__GNUC__) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        return impl::popcount_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        #ifdef __AVX__

        return static_cast<int>(_mm_popcnt_u64(x.words[0]) + _mm_popcnt_u64(x.words[1]) +
                                _mm_popcnt_u64(x.words[2]) + _mm_popcnt_u64(x.words[3]));

        #else

        return static_cast<int>(__popcnt64(x.words[0]) + __popcnt64(x.words[1]) +
                                __popcnt64(x.words[2]) + __popcnt64(x.words[3]));

        #endif
    }

    #elif defined(_M_IX86) && !defined(__GNUC__) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        return impl::popcount_impl(x); // LCOV_EXCL_LINE
    }
    else
    {
        #ifdef __AVX__

        return static_cast<int>(
               _mm_popcnt_u32(static_cast<unsigned>(x.words[0])) +
               _mm_popcnt_u32(static_cast<unsigned>(x.words[0] >> 32U)) +
               _mm_popcnt_u32(static_cast<unsigned>(x.words[1])) +
               _mm_popcnt_u32(static_cast<unsigned>(x.words[1] >> 32U)) +
               _mm_popcnt_u32(static_cast<unsigned>(x.words[2])) +
               _mm_popcnt_u32(static_cast<unsigned>(x.words[2] >> 32U)) +
               _mm_popcnt_u32(static_cast<unsigned>(x.words[3])) +
               _mm_popcnt_u32(static_cast<unsigned>(x.words[3] >> 32U)));

        #else

        return static_cast<int>(
               __popcnt(static_cast<unsigned>(x.words[0])) +
               __popcnt(static_cast<unsigned>(x.words[0] >> 32U)) +
               __popcnt(static_cast<unsigned>(x.words[1])) +
               __popcnt(static_cast<unsigned>(x.words[1] >> 32U)) +
               __popcnt(static_cast<unsigned>(x.words[2])) +
               __popcnt(static_cast<unsigned>(x.words[2] >> 32U)) +
               __popcnt(static_cast<unsigned>(x.words[3])) +
               __popcnt(static_cast<unsigned>(x.words[3] >> 32U)));

        #endif
    }

    #else

    return impl::popcount_impl(x);

    #endif
}

namespace impl {

BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr std::uint64_t byteswap_impl(const std::uint64_t x) noexcept
{
    const auto step32 {x << 32U | x >> 32U};
    const auto step16 {(step32 & UINT64_C(0x0000FFFF0000FFFF)) << 16U | (step32 & UINT64_C(0xFFFF0000FFFF0000)) >> 16U};
    return (step16 & UINT64_C(0x00FF00FF00FF00FF)) << 8U | (step16 & UINT64_C(0xFF00FF00FF00FF00)) >> 8U;
}

} // namespace impl

// Reverses the byte order of the whole 256-bit value. The constructor takes the most
// significant word first, so the words appear here in ascending order.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 byteswap(const uint256& x) noexcept
{
    #if BOOST_INT256_HAS_BUILTIN(__builtin_bswap64) && !(defined(__CUDACC__) && defined(BOOST_INT256_ENABLE_CUDA))

    return uint256{__builtin_bswap64(x.words[0]), __builtin_bswap64(x.words[1]),
                   __builtin_bswap64(x.words[2]), __builtin_bswap64(x.words[3])};

    #elif defined(_MSC_VER) && !defined(BOOST_INT256_NO_CONSTEVAL_DETECTION)

    if (BOOST_INT256_IS_CONSTANT_EVALUATED(x))
    {
        // LCOV_EXCL_START
        return uint256{impl::byteswap_impl(x.words[0]), impl::byteswap_impl(x.words[1]),
                       impl::byteswap_impl(x.words[2]), impl::byteswap_impl(x.words[3])};
        // LCOV_EXCL_STOP
    }
    else
    {
        return uint256{_byteswap_uint64(x.words[0]), _byteswap_uint64(x.words[1]),
                       _byteswap_uint64(x.words[2]), _byteswap_uint64(x.words[3])};
    }

    #else

    return uint256{impl::byteswap_impl(x.words[0]), impl::byteswap_impl(x.words[1]),
                   impl::byteswap_impl(x.words[2]), impl::byteswap_impl(x.words[3])};

    #endif
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr bool has_single_bit(const uint256& x) noexcept
{
    return popcount(x) == 1;
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_BIT_HPP
// ===== END boost/int256/bit.hpp =====
// ===== BEGIN boost/int256/byte_conversions.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_BYTE_CONVERSIONS_HPP
#define BOOST_INT256_BYTE_CONVERSIONS_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/bit.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

#endif

namespace boost {
namespace int256 {

namespace detail {

// detail::valid_overload / is_valid_overload_v (the library types that the byte
// conversion functions accept as a target) now live in detail/conversions.hpp, the
// single definition shared with every other header that needs to accept both uint256
// and int256

// Reverses the word order, leaving the bytes inside each word alone
BOOST_INT256_HOST_DEVICE constexpr uint256 reverse_words(const uint256& value) noexcept
{
    return uint256{value.words[0], value.words[1], value.words[2], value.words[3]};
}

// Reverses the bytes of each word in place, leaving the word order alone. A big-endian
// host needs this because its object representation is word ascending with big-endian
// bytes inside each word.
BOOST_INT256_HOST_DEVICE constexpr uint256 byteswap_each_word(const uint256& value) noexcept
{
    return reverse_words(byteswap(value));
}

} // namespace detail

//=====================================
// Whole value byte order conversions
//=====================================

// Returns an object whose object representation is the big-endian encoding of value.
// The word order of uint256 is fixed, so on a big-endian host that is a word reversal
// rather than the identity.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 to_be(const uint256& value) noexcept
{
    #if BOOST_INT256_ENDIAN_BIG_BYTE

    return detail::reverse_words(value);

    #else

    return byteswap(value);

    #endif
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 from_be(const uint256& value) noexcept
{
    // Self-inverse
    return to_be(value);
}

// Returns an object whose object representation is the little-endian encoding of value
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 to_le(const uint256& value) noexcept
{
    #if BOOST_INT256_ENDIAN_LITTLE_BYTE

    return value;

    #else

    return detail::byteswap_each_word(value);

    #endif
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 from_le(const uint256& value) noexcept
{
    // Self-inverse
    return to_le(value);
}

// The signed twins: byte order has no notion of sign, so each of these is the
// corresponding uint256 overload run on the bit image and converted back
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 to_be(const int256& value) noexcept
{
    return detail::to_signed_bits(to_be(detail::to_unsigned_bits(value)));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 from_be(const int256& value) noexcept
{
    // Self-inverse
    return to_be(value);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 to_le(const int256& value) noexcept
{
    return detail::to_signed_bits(to_le(detail::to_unsigned_bits(value)));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 from_le(const int256& value) noexcept
{
    // Self-inverse
    return to_le(value);
}

namespace detail {

// The byte-like element types that the byte array functions operate on.
// std::byte only exists from C++17, and the library is usable from C++14.
template <typename T>
struct byte_like
{
    static constexpr bool value = std::is_same<T, char>::value ||
                                  std::is_same<T, signed char>::value ||
                                  std::is_same<T, unsigned char>::value
                                  #if defined(__cpp_lib_byte) && __cpp_lib_byte >= 201603L
                                  || std::is_same<T, std::byte>::value
                                  #endif
                                  ;
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_byte_like_v = byte_like<T>::value;

// Reads the byte sitting at bit offset shift of a 64-bit word
template <typename ByteType>
BOOST_INT256_HOST_DEVICE constexpr ByteType extract_byte(const std::uint64_t word, const unsigned shift) noexcept
{
    return static_cast<ByteType>(static_cast<unsigned char>((word >> shift) & UINT64_C(0xFF)));
}

// Places a byte at bit offset shift of a 64-bit word
template <typename ByteType>
BOOST_INT256_HOST_DEVICE constexpr std::uint64_t insert_byte(const ByteType value, const unsigned shift) noexcept
{
    return static_cast<std::uint64_t>(static_cast<unsigned char>(value)) << shift;
}

// Rebuilds a 64-bit word from eight most significant byte first elements
template <typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr std::uint64_t word_from_be(const Bytes& bytes, const std::size_t offset) noexcept
{
    return insert_byte(bytes[offset], 56U)     | insert_byte(bytes[offset + 1], 48U) |
           insert_byte(bytes[offset + 2], 40U) | insert_byte(bytes[offset + 3], 32U) |
           insert_byte(bytes[offset + 4], 24U) | insert_byte(bytes[offset + 5], 16U) |
           insert_byte(bytes[offset + 6], 8U)  | insert_byte(bytes[offset + 7], 0U);
}

// Rebuilds a 64-bit word from eight least significant byte first elements
template <typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr std::uint64_t word_from_le(const Bytes& bytes, const std::size_t offset) noexcept
{
    return insert_byte(bytes[offset], 0U)      | insert_byte(bytes[offset + 1], 8U)  |
           insert_byte(bytes[offset + 2], 16U) | insert_byte(bytes[offset + 3], 24U) |
           insert_byte(bytes[offset + 4], 32U) | insert_byte(bytes[offset + 5], 40U) |
           insert_byte(bytes[offset + 6], 48U) | insert_byte(bytes[offset + 7], 56U);
}

// The byte arrays are built from shifts rather than from the object representation, so
// the be and le forms are exact on either endianness. Bytes is anything that can be
// indexed with the subscript operator: a std::array or a pointer.

// Writes the 32 bytes of a most significant byte first encoding
template <typename ByteType, typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr void write_be_bytes(const uint256& value, Bytes& bytes) noexcept
{
    for (std::size_t word {}; word < 4U; ++word)
    {
        const auto w {value.words[3U - word]};
        for (std::size_t byte {}; byte < 8U; ++byte)
        {
            bytes[word * 8U + byte] = extract_byte<ByteType>(w, static_cast<unsigned>(56U - byte * 8U));
        }
    }
}

// Writes the 32 bytes of a least significant byte first encoding
template <typename ByteType, typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr void write_le_bytes(const uint256& value, Bytes& bytes) noexcept
{
    for (std::size_t word {}; word < 4U; ++word)
    {
        const auto w {value.words[word]};
        for (std::size_t byte {}; byte < 8U; ++byte)
        {
            bytes[word * 8U + byte] = extract_byte<ByteType>(w, static_cast<unsigned>(byte * 8U));
        }
    }
}

// Writes the object representation: ascending word order, and the host byte order
// inside each word
template <typename ByteType, typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr void write_ne_bytes(const uint256& value, Bytes& bytes) noexcept
{
    for (std::size_t word {}; word < 4U; ++word)
    {
        const auto w {value.words[word]};
        for (std::size_t byte {}; byte < 8U; ++byte)
        {
            #if BOOST_INT256_ENDIAN_LITTLE_BYTE
            bytes[word * 8U + byte] = extract_byte<ByteType>(w, static_cast<unsigned>(byte * 8U));
            #else
            bytes[word * 8U + byte] = extract_byte<ByteType>(w, static_cast<unsigned>(56U - byte * 8U));
            #endif
        }
    }
}

// std::array::operator[] is not constexpr before C++17, so the array forms are built
// as a braced list of 32 extract_byte calls instead of a loop. These three are host only:
// std::array is not usable from a device pass, and marking them HOST_DEVICE would draw
// nvcc #20011-D / #20013-D. Device code uses the raw array overloads instead.
template <typename ByteType>
constexpr std::array<ByteType, sizeof(uint256)> to_be_bytes_impl(const uint256& v) noexcept
{
    return {{extract_byte<ByteType>(v.words[3], 56U), extract_byte<ByteType>(v.words[3], 48U),
             extract_byte<ByteType>(v.words[3], 40U), extract_byte<ByteType>(v.words[3], 32U),
             extract_byte<ByteType>(v.words[3], 24U), extract_byte<ByteType>(v.words[3], 16U),
             extract_byte<ByteType>(v.words[3], 8U),  extract_byte<ByteType>(v.words[3], 0U),
             extract_byte<ByteType>(v.words[2], 56U), extract_byte<ByteType>(v.words[2], 48U),
             extract_byte<ByteType>(v.words[2], 40U), extract_byte<ByteType>(v.words[2], 32U),
             extract_byte<ByteType>(v.words[2], 24U), extract_byte<ByteType>(v.words[2], 16U),
             extract_byte<ByteType>(v.words[2], 8U),  extract_byte<ByteType>(v.words[2], 0U),
             extract_byte<ByteType>(v.words[1], 56U), extract_byte<ByteType>(v.words[1], 48U),
             extract_byte<ByteType>(v.words[1], 40U), extract_byte<ByteType>(v.words[1], 32U),
             extract_byte<ByteType>(v.words[1], 24U), extract_byte<ByteType>(v.words[1], 16U),
             extract_byte<ByteType>(v.words[1], 8U),  extract_byte<ByteType>(v.words[1], 0U),
             extract_byte<ByteType>(v.words[0], 56U), extract_byte<ByteType>(v.words[0], 48U),
             extract_byte<ByteType>(v.words[0], 40U), extract_byte<ByteType>(v.words[0], 32U),
             extract_byte<ByteType>(v.words[0], 24U), extract_byte<ByteType>(v.words[0], 16U),
             extract_byte<ByteType>(v.words[0], 8U),  extract_byte<ByteType>(v.words[0], 0U)}};
}

template <typename ByteType>
constexpr std::array<ByteType, sizeof(uint256)> to_le_bytes_impl(const uint256& v) noexcept
{
    return {{extract_byte<ByteType>(v.words[0], 0U),  extract_byte<ByteType>(v.words[0], 8U),
             extract_byte<ByteType>(v.words[0], 16U), extract_byte<ByteType>(v.words[0], 24U),
             extract_byte<ByteType>(v.words[0], 32U), extract_byte<ByteType>(v.words[0], 40U),
             extract_byte<ByteType>(v.words[0], 48U), extract_byte<ByteType>(v.words[0], 56U),
             extract_byte<ByteType>(v.words[1], 0U),  extract_byte<ByteType>(v.words[1], 8U),
             extract_byte<ByteType>(v.words[1], 16U), extract_byte<ByteType>(v.words[1], 24U),
             extract_byte<ByteType>(v.words[1], 32U), extract_byte<ByteType>(v.words[1], 40U),
             extract_byte<ByteType>(v.words[1], 48U), extract_byte<ByteType>(v.words[1], 56U),
             extract_byte<ByteType>(v.words[2], 0U),  extract_byte<ByteType>(v.words[2], 8U),
             extract_byte<ByteType>(v.words[2], 16U), extract_byte<ByteType>(v.words[2], 24U),
             extract_byte<ByteType>(v.words[2], 32U), extract_byte<ByteType>(v.words[2], 40U),
             extract_byte<ByteType>(v.words[2], 48U), extract_byte<ByteType>(v.words[2], 56U),
             extract_byte<ByteType>(v.words[3], 0U),  extract_byte<ByteType>(v.words[3], 8U),
             extract_byte<ByteType>(v.words[3], 16U), extract_byte<ByteType>(v.words[3], 24U),
             extract_byte<ByteType>(v.words[3], 32U), extract_byte<ByteType>(v.words[3], 40U),
             extract_byte<ByteType>(v.words[3], 48U), extract_byte<ByteType>(v.words[3], 56U)}};
}

// The native form is the object representation: ascending word order with the host byte
// order inside each word, which is mixed-endian on a big-endian host
template <typename ByteType>
constexpr std::array<ByteType, sizeof(uint256)> to_ne_bytes_impl(const uint256& v) noexcept
{
    #if BOOST_INT256_ENDIAN_LITTLE_BYTE

    return to_le_bytes_impl<ByteType>(v);

    #else

    return {{extract_byte<ByteType>(v.words[0], 56U), extract_byte<ByteType>(v.words[0], 48U),
             extract_byte<ByteType>(v.words[0], 40U), extract_byte<ByteType>(v.words[0], 32U),
             extract_byte<ByteType>(v.words[0], 24U), extract_byte<ByteType>(v.words[0], 16U),
             extract_byte<ByteType>(v.words[0], 8U),  extract_byte<ByteType>(v.words[0], 0U),
             extract_byte<ByteType>(v.words[1], 56U), extract_byte<ByteType>(v.words[1], 48U),
             extract_byte<ByteType>(v.words[1], 40U), extract_byte<ByteType>(v.words[1], 32U),
             extract_byte<ByteType>(v.words[1], 24U), extract_byte<ByteType>(v.words[1], 16U),
             extract_byte<ByteType>(v.words[1], 8U),  extract_byte<ByteType>(v.words[1], 0U),
             extract_byte<ByteType>(v.words[2], 56U), extract_byte<ByteType>(v.words[2], 48U),
             extract_byte<ByteType>(v.words[2], 40U), extract_byte<ByteType>(v.words[2], 32U),
             extract_byte<ByteType>(v.words[2], 24U), extract_byte<ByteType>(v.words[2], 16U),
             extract_byte<ByteType>(v.words[2], 8U),  extract_byte<ByteType>(v.words[2], 0U),
             extract_byte<ByteType>(v.words[3], 56U), extract_byte<ByteType>(v.words[3], 48U),
             extract_byte<ByteType>(v.words[3], 40U), extract_byte<ByteType>(v.words[3], 32U),
             extract_byte<ByteType>(v.words[3], 24U), extract_byte<ByteType>(v.words[3], 16U),
             extract_byte<ByteType>(v.words[3], 8U),  extract_byte<ByteType>(v.words[3], 0U)}};

    #endif
}

// T is either uint256 or int256 (is_valid_overload_v gates the public entry points on
// this). The words are always assembled into a uint256 first: its 4-word constructor
// takes every word as std::uint64_t, so nothing narrows. static_cast to T is then a no-op
// for T = uint256, or the bit-copying int256(const uint256&) constructor for T = int256.
// A generic T{word, word, word, word} here would narrow std::uint64_t into the signed
// top word of int256's own 4-word constructor
template <typename T, typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr T from_be_bytes_impl(const Bytes& bytes) noexcept
{
    const uint256 assembled {word_from_be(bytes, 0U), word_from_be(bytes, 8U),
                             word_from_be(bytes, 16U), word_from_be(bytes, 24U)};
    return static_cast<T>(assembled);
}

template <typename T, typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr T from_le_bytes_impl(const Bytes& bytes) noexcept
{
    const uint256 assembled {word_from_le(bytes, 24U), word_from_le(bytes, 16U),
                             word_from_le(bytes, 8U), word_from_le(bytes, 0U)};
    return static_cast<T>(assembled);
}

template <typename T, typename Bytes>
BOOST_INT256_HOST_DEVICE constexpr T from_ne_bytes_impl(const Bytes& bytes) noexcept
{
    #if BOOST_INT256_ENDIAN_LITTLE_BYTE

    return from_le_bytes_impl<T>(bytes);

    #else

    const uint256 assembled {word_from_be(bytes, 24U), word_from_be(bytes, 16U),
                             word_from_be(bytes, 8U), word_from_be(bytes, 0U)};
    return static_cast<T>(assembled);

    #endif
}

} // namespace detail

//=====================================
// Byte array conversions
//=====================================

// The std::array returning forms are host only: std::array is not usable from a device
// pass. Device code uses the raw array overloads below.
BOOST_INT256_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
constexpr std::array<ByteType, sizeof(uint256)> to_be_bytes(const uint256& value) noexcept
{
    return detail::to_be_bytes_impl<ByteType>(value);
}

BOOST_INT256_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
constexpr std::array<ByteType, sizeof(uint256)> to_le_bytes(const uint256& value) noexcept
{
    return detail::to_le_bytes_impl<ByteType>(value);
}

BOOST_INT256_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
constexpr std::array<ByteType, sizeof(uint256)> to_ne_bytes(const uint256& value) noexcept
{
    return detail::to_ne_bytes_impl<ByteType>(value);
}

// Signed twins: byte order and byte extraction have no notion of sign, so each of these
// runs the corresponding uint256 overload on the bit image
BOOST_INT256_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
constexpr std::array<ByteType, sizeof(int256)> to_be_bytes(const int256& value) noexcept
{
    return detail::to_be_bytes_impl<ByteType>(detail::to_unsigned_bits(value));
}

BOOST_INT256_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
constexpr std::array<ByteType, sizeof(int256)> to_le_bytes(const int256& value) noexcept
{
    return detail::to_le_bytes_impl<ByteType>(detail::to_unsigned_bits(value));
}

BOOST_INT256_EXPORT template <typename ByteType = std::uint8_t, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
constexpr std::array<ByteType, sizeof(int256)> to_ne_bytes(const int256& value) noexcept
{
    return detail::to_ne_bytes_impl<ByteType>(detail::to_unsigned_bits(value));
}

// Raw array forms, usable from a device pass
BOOST_INT256_EXPORT template <typename ByteType, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr void to_be_bytes(const uint256& value, ByteType (&out)[sizeof(uint256)]) noexcept
{
    detail::write_be_bytes<ByteType>(value, out);
}

BOOST_INT256_EXPORT template <typename ByteType, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr void to_le_bytes(const uint256& value, ByteType (&out)[sizeof(uint256)]) noexcept
{
    detail::write_le_bytes<ByteType>(value, out);
}

BOOST_INT256_EXPORT template <typename ByteType, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr void to_ne_bytes(const uint256& value, ByteType (&out)[sizeof(uint256)]) noexcept
{
    detail::write_ne_bytes<ByteType>(value, out);
}

BOOST_INT256_EXPORT template <typename ByteType, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr void to_be_bytes(const int256& value, ByteType (&out)[sizeof(int256)]) noexcept
{
    detail::write_be_bytes<ByteType>(detail::to_unsigned_bits(value), out);
}

BOOST_INT256_EXPORT template <typename ByteType, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr void to_le_bytes(const int256& value, ByteType (&out)[sizeof(int256)]) noexcept
{
    detail::write_le_bytes<ByteType>(detail::to_unsigned_bits(value), out);
}

BOOST_INT256_EXPORT template <typename ByteType, std::enable_if_t<detail::is_byte_like_v<ByteType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr void to_ne_bytes(const int256& value, ByteType (&out)[sizeof(int256)]) noexcept
{
    detail::write_ne_bytes<ByteType>(detail::to_unsigned_bits(value), out);
}

BOOST_INT256_EXPORT template <typename T, typename ByteType, std::size_t N>
constexpr T from_be_bytes(const std::array<ByteType, N>& bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int256::uint256 or boost::int256::int256");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");
    static_assert(N == sizeof(T), "The number of bytes provided, and the target type number of bytes do not match");

    return detail::from_be_bytes_impl<T>(bytes);
}

// Reads sizeof(T) bytes starting at bytes
BOOST_INT256_EXPORT template <typename T, typename ByteType>
BOOST_INT256_HOST_DEVICE constexpr T from_be_bytes(const ByteType* bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int256::uint256 or boost::int256::int256");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");

    return detail::from_be_bytes_impl<T>(bytes);
}

BOOST_INT256_EXPORT template <typename T, typename ByteType, std::size_t N>
constexpr T from_le_bytes(const std::array<ByteType, N>& bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int256::uint256 or boost::int256::int256");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");
    static_assert(N == sizeof(T), "The number of bytes provided, and the target type number of bytes do not match");

    return detail::from_le_bytes_impl<T>(bytes);
}

// Reads sizeof(T) bytes starting at bytes
BOOST_INT256_EXPORT template <typename T, typename ByteType>
BOOST_INT256_HOST_DEVICE constexpr T from_le_bytes(const ByteType* bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int256::uint256 or boost::int256::int256");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");

    return detail::from_le_bytes_impl<T>(bytes);
}

BOOST_INT256_EXPORT template <typename T, typename ByteType, std::size_t N>
constexpr T from_ne_bytes(const std::array<ByteType, N>& bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int256::uint256 or boost::int256::int256");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");
    static_assert(N == sizeof(T), "The number of bytes provided, and the target type number of bytes do not match");

    return detail::from_ne_bytes_impl<T>(bytes);
}

// Reads sizeof(T) bytes starting at bytes
BOOST_INT256_EXPORT template <typename T, typename ByteType>
BOOST_INT256_HOST_DEVICE constexpr T from_ne_bytes(const ByteType* bytes) noexcept
{
    static_assert(detail::is_valid_overload_v<T>,
                  "The target type must be boost::int256::uint256 or boost::int256::int256");
    static_assert(detail::is_byte_like_v<ByteType>,
                  "The source bytes must be char, signed char, unsigned char, or std::byte");

    return detail::from_ne_bytes_impl<T>(bytes);
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_BYTE_CONVERSIONS_HPP
// ===== END boost/int256/byte_conversions.hpp =====
// ===== BEGIN boost/int256/iostream.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_IOSTREAM_HPP
#define BOOST_INT256_IOSTREAM_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// ===== BEGIN boost/int256/detail/mini_from_chars.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Adapted from Boost.Int128 (Copyright 2022 Peter Dimov, Copyright 2023 Matt Borland)

#ifndef BOOST_INT256_DETAIL_MINI_FROM_CHARS_HPP
#define BOOST_INT256_DETAIL_MINI_FROM_CHARS_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cerrno>
#include <limits>
#include <cstddef>

#if !(defined(BOOST_INT256_HAS_GPU_SUPPORT) || defined(BOOST_INT256_DISABLE_EXCEPTIONS))
#include <stdexcept>
#endif

#endif

namespace boost {
namespace int256 {
namespace detail {

namespace impl {

// if constexpr in these constexpr parsers crashes MSVC 2017 (C1001).
// Both arms are well-formed, so a plain if matches the C++14 path.
// The warning push covers the constant-condition diagnostic.
#if defined(_MSC_VER) && _MSC_VER < 1920
#  define BOOST_INT256_FROM_CHARS_IF(cond) \
       __pragma(warning(push)) \
       __pragma(warning(disable:4127)) \
       if (cond)
#  define BOOST_INT256_FROM_CHARS_IF_END __pragma(warning(pop))
#else
#  define BOOST_INT256_FROM_CHARS_IF(cond) BOOST_INT256_IF_CONSTEXPR (cond)
#  define BOOST_INT256_FROM_CHARS_IF_END
#endif

#if !defined(BOOST_INT256_HAS_GPU_SUPPORT)

BOOST_INT256_INLINE_CONSTEXPR unsigned char uchar_values[] =
     {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 254, 255, 255, 255, 255, 255, 255, 255, 255,
        0,   1,   2,   3,   4,   5,   6,   7,   8,   9, 255, 255, 255, 255, 255, 255,
      255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
       25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
      255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
       25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
      255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};

static_assert(sizeof(uchar_values) == 256, "uchar_values should represent all 256 values of unsigned char");

#endif // Namespace scope tables are unavailable on the device

// Convert characters for 0-9, A-Z, a-z to 0-35. The digit separator ' is 254. Anything else is 255
BOOST_INT256_HOST_DEVICE BOOST_INT256_FORCE_INLINE constexpr auto digit_from_char(char val) noexcept -> unsigned char
{
    #if defined(BOOST_INT256_HAS_GPU_SUPPORT)

    constexpr unsigned char uchar_values[] =
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 254, 255, 255, 255, 255, 255, 255, 255, 255,
       0,   1,   2,   3,   4,   5,   6,   7,   8,   9, 255, 255, 255, 255, 255, 255,
     255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
      25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
     255,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,
      25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255};

    static_assert(sizeof(uchar_values) == 256, "uchar_values should represent all 256 values of unsigned char");

    #endif // Namespace scope tables are unavailable on the device

    return uchar_values[static_cast<unsigned char>(val)];
}

// Parses [first, last) in the given base. Returns an errno value on failure, and the
// negated number of characters consumed on success.
template <typename Integer, typename Unsigned_Integer, bool is_literal_parse = false>
BOOST_INT256_HOST_DEVICE constexpr int from_chars_integer_impl(const char* first, const char* last, Integer& value, int base) noexcept
{
    // Guard the base before it is used as a divisor below: base 0 would divide by zero
    // and base 1 would never terminate
    if (base < 2 || base > 36)
    {
        return EINVAL;
    }

    if (last - first <= 0)
    {
        return EINVAL;
    }

    Unsigned_Integer result {};
    Unsigned_Integer overflow_value {};
    Unsigned_Integer max_digit {};

    const auto unsigned_base {static_cast<Unsigned_Integer>(base)};

    // Strip sign if the type is signed
    // Negative sign will be appended at the end of parsing
    bool is_negative {false};
    static_cast<void>(is_negative);
    auto next {first};

    BOOST_INT256_FROM_CHARS_IF (std::numeric_limits<Integer>::is_signed)
    {
        if (*next == '-')
        {
            is_negative = true;
            ++next;
        }

        overflow_value = static_cast<Unsigned_Integer>((std::numeric_limits<Integer>::max)());
        max_digit = static_cast<Unsigned_Integer>((std::numeric_limits<Integer>::max)());

        if (is_negative)
        {
            ++overflow_value;
            ++max_digit;
        }
    }
    else
    {
        if (*next == '-' || *next == '+')
        {
            return EINVAL;
        }

        overflow_value = (std::numeric_limits<Unsigned_Integer>::max)();
        max_digit = (std::numeric_limits<Unsigned_Integer>::max)();
    }
    BOOST_INT256_FROM_CHARS_IF_END

    overflow_value /= unsigned_base;
    max_digit %= unsigned_base;

    // If the only character was a sign abort now
    if (next == last)
    {
        return EINVAL;
    }

    // Where the digits start, so that a parse which consumed none can be recognized
    const auto digits_first {next};

    bool overflowed {false};

    const std::ptrdiff_t nc {last - next};

    // For bases 2..10 the first digits10 characters always fit in the unsigned
    // For bases above 10, the safe window is shorter, so we must check with each iteration
    const std::ptrdiff_t nd {
        base <= 10
            ? static_cast<std::ptrdiff_t>(std::numeric_limits<Integer>::digits10)
            : std::ptrdiff_t{0}
    };

    const std::ptrdiff_t fast_limit {nd < nc ? nd : nc};
    std::ptrdiff_t i {0};

    for (; i < fast_limit; ++i)
    {
        const auto raw_digit {digit_from_char(*next)};

        // When parsing a user-defined literal skip the digit separator ' (marked as 254)
        BOOST_INT256_FROM_CHARS_IF (is_literal_parse)
        {
            if (raw_digit == 254)
            {
                ++next;
                continue;
            }
        }
        BOOST_INT256_FROM_CHARS_IF_END

        const auto current_digit {static_cast<Unsigned_Integer>(raw_digit)};

        if (current_digit >= unsigned_base)
        {
            break;
        }

        result = static_cast<Unsigned_Integer>(result * unsigned_base + current_digit);
        ++next;
    }

    for (; i < nc; ++i)
    {
        const auto raw_digit {digit_from_char(*next)};

        // When parsing a user-defined literal skip the digit separator ' (marked as 254)
        BOOST_INT256_FROM_CHARS_IF (is_literal_parse)
        {
            if (raw_digit == 254)
            {
                ++next;
                continue;
            }
        }
        BOOST_INT256_FROM_CHARS_IF_END

        const auto current_digit {static_cast<Unsigned_Integer>(raw_digit)};

        if (current_digit >= unsigned_base)
        {
            break;
        }

        if (result < overflow_value || (result == overflow_value && current_digit <= max_digit))
        {
            result = static_cast<Unsigned_Integer>(result * unsigned_base + current_digit);
        }
        else
        {
            overflowed = true;
            break;
        }

        ++next;
    }

    // Return the parsed value, adding the sign back if applicable
    // If we have overflowed, then we do not return the result
    if (overflowed)
    {
        return EDOM;
    }

    // std::from_chars leaves the caller's value untouched unless it extracted digits,
    // and this entry point follows the same contract. Consuming nothing is reported as
    // a count of zero rather than an errno value, so the caller can tell it apart from
    // an empty range.
    if (next != digits_first)
    {
        value = static_cast<Integer>(result);

        BOOST_INT256_FROM_CHARS_IF (std::numeric_limits<Integer>::is_signed)
        {
            if (is_negative)
            {
                value = static_cast<Integer>(-(static_cast<Unsigned_Integer>(value)));
            }
        }
        BOOST_INT256_FROM_CHARS_IF_END
    }

    // This value will be negative to differentiate from errno values
    // since they are in the range of acceptable distances

    // This cast is useless on 32-bit platforms
    #if defined(__GNUC__) && !defined(__clang__)
    #  pragma GCC diagnostic push
    #  pragma GCC diagnostic ignored "-Wuseless-cast"
    #endif

    return static_cast<int>(first - next);

    #if defined(__GNUC__) && !defined(__clang__)
    #  pragma GCC diagnostic pop
    #endif
}

} // namespace impl

BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr int from_chars(const char* first, const char* last, uint256& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<uint256, uint256>(first, last, value, base);
}

BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr int from_chars(const char* first, const char* last, int256& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<int256, uint256>(first, last, value, base);
}

// Parsing entry points for the user-defined literals. Unlike from_chars these skip the
// C++ digit separator ' so that literals such as 1'234'567_u256 are accepted.
BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr int from_chars_literal(const char* first, const char* last, uint256& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<uint256, uint256, true>(first, last, value, base);
}

BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr int from_chars_literal(const char* first, const char* last, int256& value, int base = 10) noexcept
{
    return impl::from_chars_integer_impl<int256, uint256, true>(first, last, value, base);
}

// Rejects an out of range literal
[[noreturn]] BOOST_INT256_HOST_DEVICE inline void parse_literal_out_of_range()
{
    #if defined(BOOST_INT256_HAS_GPU_SUPPORT) || defined(BOOST_INT256_DISABLE_EXCEPTIONS)
    BOOST_INT256_UNREACHABLE;
    #else
    BOOST_INT256_THROW_EXCEPTION(std::out_of_range("Literal is out of range of the target type"));
    #endif
}

// Rejects an invalid literal
[[noreturn]] BOOST_INT256_HOST_DEVICE inline void parse_invalid_literal()
{
    #if defined(BOOST_INT256_HAS_GPU_SUPPORT) || defined(BOOST_INT256_DISABLE_EXCEPTIONS)
    BOOST_INT256_UNREACHABLE;
    #else
    BOOST_INT256_THROW_EXCEPTION(std::invalid_argument("Literal is not a valid integer"));
    #endif
}

// GCC before 6 rejects a constexpr function that contains a throw-expression or a
// call to a non-constexpr function anywhere in its body so we need to use unreachable in that case
#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ < 6
#  define BOOST_INT256_REJECT_LITERAL(reporter) BOOST_INT256_UNREACHABLE
#else
#  define BOOST_INT256_REJECT_LITERAL(reporter) reporter()
#endif

// Parse a user-defined literal, hard-failing on any malformed or out-of-range input.
// A C++ base prefix (0x/0X hex, 0b/0B binary, or a leading 0 for octal) is stripped and
// the digits parsed in that base, otherwise handled as base 10
// A malformed or out-of-range literal is a compile-time error in a constant expression and
// terminates the program at run time (the reporters throw out of this noexcept function).
template <typename Integer>
BOOST_INT256_HOST_DEVICE constexpr Integer parse_literal(const char* first, const char* last) noexcept
{
    Integer value {};

    // A leading sign stays with the digits; a base prefix, if present, follows it.
    auto next {first};
    const bool negative {next != last && *next == '-'};
    if (negative)
    {
        ++next;
    }

    int base {10};
    bool prefixed {false};

    if (last - next >= 2 && *next == '0')
    {
        const char marker {next[1]};
        if (marker == 'x' || marker == 'X')
        {
            base = 16;
            next += 2;
            prefixed = true;
        }
        else if (marker == 'b' || marker == 'B')
        {
            base = 2;
            next += 2;
            prefixed = true;
        }
        else
        {
            base = 8;
            next += 1;
            prefixed = true;
        }
    }

    // With no prefix, from_chars_literal handles the sign and the full decimal range.
    // Overflow is reported as EDOM; anything else short of full consumption is malformed.
    if (!prefixed)
    {
        const auto status {from_chars_literal(first, last, value)};
        if (status == EDOM)
        {
            BOOST_INT256_REJECT_LITERAL(parse_literal_out_of_range);
        }
        else if (status != first - last)
        {
            BOOST_INT256_REJECT_LITERAL(parse_invalid_literal);
        }

        return value;
    }

    // Prefixed: parse the magnitude as uint256 in the detected base, reinterpret it as
    // Integer, then reapply the sign
    uint256 magnitude {};
    const auto status {from_chars_literal(next, last, magnitude, base)};
    if (status == EDOM)
    {
        BOOST_INT256_REJECT_LITERAL(parse_literal_out_of_range);
    }
    else if (status != next - last)
    {
        BOOST_INT256_REJECT_LITERAL(parse_invalid_literal);
    }

    // from_chars_literal above only range checked the magnitude against uint256's own
    // full width. A cooked literal never carries a '-' (-X_i256 is unary minus applied
    // to X_i256, so X alone reaches this function), and only the string/macro forms
    // pass a '-' through as part of the character sequence, so the bound tightens here:
    // at most max() with no sign, or 2^255 (one more, min()'s magnitude) with one
    BOOST_INT256_FROM_CHARS_IF (std::numeric_limits<Integer>::is_signed)
    {
        const uint256 limit {negative ? static_cast<uint256>((std::numeric_limits<Integer>::max)()) + UINT64_C(1)
                                       : static_cast<uint256>((std::numeric_limits<Integer>::max)())};

        if (magnitude > limit)
        {
            BOOST_INT256_REJECT_LITERAL(parse_literal_out_of_range);
        }
    }
    BOOST_INT256_FROM_CHARS_IF_END

    value = static_cast<Integer>(magnitude);

    if (negative)
    {
        BOOST_INT256_FROM_CHARS_IF (std::numeric_limits<Integer>::is_signed)
        {
            value = static_cast<Integer>(-value);
        }
        else
        {
            // parse_literal is a named detail entry point, so a negative sign for an
            // unsigned target is rejected rather than assumed impossible
            BOOST_INT256_REJECT_LITERAL(parse_invalid_literal);
        }
        BOOST_INT256_FROM_CHARS_IF_END
    }

    return value;
}

} // namespace detail
} // namespace int256
} // namespace boost

#undef BOOST_INT256_REJECT_LITERAL
#undef BOOST_INT256_FROM_CHARS_IF
#undef BOOST_INT256_FROM_CHARS_IF_END

#endif // BOOST_INT256_DETAIL_MINI_FROM_CHARS_HPP
// ===== END boost/int256/detail/mini_from_chars.hpp =====
// ===== BEGIN boost/int256/detail/mini_to_chars.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Adapted from Boost.Int128 (Copyright 2022 Peter Dimov, Copyright 2023 Matt Borland)

#ifndef BOOST_INT256_DETAIL_MINI_TO_CHARS_HPP
#define BOOST_INT256_DETAIL_MINI_TO_CHARS_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_div.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstddef>
#include <cstdint>

#endif

namespace boost {
namespace int256 {
namespace detail {

// A 256-bit integer needs up to 256 binary digits (base 2); allow for a leading sign and a
// null terminator so mini_to_chars is safe for every supported base (2, 8, 10, 16).
// The macro gives this external linkage in a module build: a plain namespace-scope
// constexpr is TU-local, and naming a TU-local entity in an exported template body
// (to_string, the formatters) is an exposure the module build rejects.
BOOST_INT256_INLINE_CONSTEXPR std::size_t mini_to_chars_buffer_size {258};

#if !defined(BOOST_INT256_HAS_GPU_SUPPORT)

BOOST_INT256_INLINE_CONSTEXPR char lower_case_digit_table[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'a', 'b', 'c', 'd', 'e', 'f'
};

static_assert(sizeof(lower_case_digit_table) == sizeof(char) * 16, "10 numbers, and 6 letters");

BOOST_INT256_INLINE_CONSTEXPR char upper_case_digit_table[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'A', 'B', 'C', 'D', 'E', 'F'
};

static_assert(sizeof(upper_case_digit_table) == sizeof(char) * 16, "10 numbers, and 6 letters");

#endif // Namespace scope tables are unavailable on the device

// Writes the digits of v in the requested base into the end of buffer, NUL terminating at
// buffer end, and returns a pointer to the first character written.
BOOST_INT256_HOST_DEVICE constexpr char* mini_to_chars(char (&buffer)[mini_to_chars_buffer_size], uint256 v, const int base, const bool uppercase) noexcept
{
    #if defined(BOOST_INT256_HAS_GPU_SUPPORT)
    constexpr char lower_case_digit_table[] = {
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
        'a', 'b', 'c', 'd', 'e', 'f'
    };

    constexpr char upper_case_digit_table[] = {
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
        'A', 'B', 'C', 'D', 'E', 'F'
    };
    #endif

    char* last {buffer + sizeof(buffer)};
    *--last = '\0';

    if (v == 0U)
    {
        *--last = '0';
        return last;
    }

    const auto digit_table {uppercase ? upper_case_digit_table : lower_case_digit_table};

    switch (base)
    {
        case 2:
            while (v != 0U)
            {
                *--last = (v.words[0] & UINT64_C(1)) != UINT64_C(0) ? '1' : '0';
                v >>= 1U;
            }
            break;

        case 8:
            while (v != 0U)
            {
                *--last = digit_table[static_cast<unsigned>(v.words[0] & UINT64_C(7))];
                v >>= 3U;
            }
            break;

        case 10:
        {
            // Peel nineteen decimal digits per wide division so the 256-bit division runs
            // at most four times. Every chunk but the last is zero padded.
            constexpr std::uint64_t decimal_chunk {UINT64_C(10000000000000000000)};
            constexpr int decimal_chunk_digits {19};

            while ((v.words[1] | v.words[2] | v.words[3]) != UINT64_C(0))
            {
                uint256 quotient {};
                std::uint64_t remainder {};
                one_word_div(v, decimal_chunk, quotient, remainder);
                v = quotient;

                for (int i {}; i < decimal_chunk_digits; ++i)
                {
                    *--last = digit_table[static_cast<unsigned>(remainder % UINT64_C(10))];
                    remainder /= UINT64_C(10);
                }
            }

            auto low_word {v.words[0]};
            while (low_word != UINT64_C(0))
            {
                *--last = digit_table[static_cast<unsigned>(low_word % UINT64_C(10))];
                low_word /= UINT64_C(10);
            }

            break;
        }

        case 16:
            while (v != 0U)
            {
                *--last = digit_table[static_cast<unsigned>(v.words[0] & UINT64_C(15))];
                v >>= 4U;
            }
            break;

        default:                        // LCOV_EXCL_LINE
            BOOST_INT256_UNREACHABLE;   // LCOV_EXCL_LINE
    }

    return last;
}

// Sign-magnitude: the magnitude is written by the uint256 overload above (abs() is
// already exact for min(), whose magnitude is 2^255), and a '-' is prepended for a
// negative value. The buffer is 258 (sign + 256 binary digits + NUL) so there is always
// room for the extra character
BOOST_INT256_HOST_DEVICE constexpr char* mini_to_chars(char (&buffer)[mini_to_chars_buffer_size], const int256& v, const int base, const bool uppercase) noexcept
{
    if (v.signed_high() < 0)
    {
        char* p {mini_to_chars(buffer, to_unsigned_bits(abs(v)), base, uppercase)};
        *--p = '-';
        return p;
    }

    return mini_to_chars(buffer, to_unsigned_bits(v), base, uppercase);
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_MINI_TO_CHARS_HPP
// ===== END boost/int256/detail/mini_to_chars.hpp =====
// ===== BEGIN boost/int256/detail/utilities.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_DETAIL_UTILITIES_HPP
#define BOOST_INT256_DETAIL_UTILITIES_HPP

// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstddef>

#endif

namespace boost {
namespace int256 {
namespace detail {

// A constexpr strlen for both char and wchar_t, since neither std::strlen nor
// std::wcslen is required to be usable in a constant expression
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr std::size_t strlen(const T* str) noexcept
{
    std::size_t i {};
    while (*str != '\0')
    {
        ++str;
        ++i;
    }

    return i;
}

} // namespace detail
} // namespace int256
} // namespace boost

#endif // BOOST_INT256_DETAIL_UTILITIES_HPP
// ===== END boost/int256/detail/utilities.hpp =====
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <type_traits>
#include <iostream>
#include <iomanip>
#include <cstddef>
#include <cstring>
#include <limits>

#endif

namespace boost {
namespace int256 {

namespace detail {

template <typename T>
struct streamable_overload
{
    static constexpr bool value = std::is_same<T, uint256>::value || std::is_same<T, int256>::value;
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_streamable_overload_v = streamable_overload<T>::value;

} // namespace detail

BOOST_INT256_EXPORT template <typename charT, typename traits, typename LibIntegerType>
auto operator>>(std::basic_istream<charT, traits>& is, LibIntegerType& v)
    -> std::enable_if_t<detail::is_streamable_overload_v<LibIntegerType>, std::basic_istream<charT, traits>&>
{
    charT t_buffer[detail::mini_to_chars_buffer_size] {};
    is >> std::ws >> std::setw(static_cast<int>(detail::mini_to_chars_buffer_size) - 1) >> t_buffer;

    const auto t_buffer_len {std::char_traits<charT>::length(t_buffer)};

    char buffer[detail::mini_to_chars_buffer_size] {};
    auto buffer_start {buffer};

    // Narrowed element by element even for char: a std::memcpy here makes GCC 15 ICE
    // (nonnull_arg_p) when this is instantiated from the module in a consumer
    auto first {buffer};
    auto t_first {t_buffer};
    const auto t_buffer_end {t_buffer + detail::strlen(t_buffer)};

    while (t_first != t_buffer_end)
    {
        *first++ = static_cast<char>(*t_first++);
    }

    const auto flags {is.flags()};
    int base {10};

    // How many characters were spliced out of the buffer as a base prefix (0 or 2 for an
    // explicit 0x/0X; octal never strips one, a leading zero there is an ordinary digit).
    // from_chars_integer_impl already strips a leading sign itself, for any base, and
    // widens its overflow allowance by one when it does, so nothing else here has to
    // special-case the sign: it stays wherever it was in the buffer
    std::size_t removed_prefix_chars {0};

    if (flags & std::ios_base::oct)
    {
        // No prefix is stripped: in base 8 a leading zero is already an ordinary digit,
        // so "017" reads as 15 and "08" reads as 0 leaving the '8' in the stream, which
        // is what num_get does for the builtin types.
        base = 8;
    }
    else if (flags & std::ios_base::hex)
    {
        base = 16;

        // The 0x/0X prefix can follow a leading sign ("-0x1a"), so the search for it
        // starts after one if the target type is signed. It is then spliced out in
        // place (the digits shift left over it) so the sign and the digits it strips
        // stay contiguous for from_chars_integer_impl, exactly as they would with no
        // prefix at all
        auto digit_scan {buffer_start};

        BOOST_INT256_IF_CONSTEXPR (std::numeric_limits<LibIntegerType>::is_signed)
        {
            if (*digit_scan == '-')
            {
                ++digit_scan;
            }
        }

        if (digit_scan[0] == '0' && (digit_scan[1] == 'x' || digit_scan[1] == 'X'))
        {
            char* dst {digit_scan};
            char* src {digit_scan + 2};

            while (*src != '\0')
            {
                *dst++ = *src++;
            }

            *dst = '\0';
            removed_prefix_chars = 2U;
        }
    }

    const auto r {detail::from_chars(buffer_start, buffer + detail::strlen(buffer), v, base)};

    // Put back unconsumed characters. Only a strictly negative r means digits (and any
    // sign) were extracted, and then -r of them were consumed on top of any spliced-out
    // base prefix. Anything else consumed nothing at all, so even the prefix goes back.
    std::size_t consumed {};
    if (r < 0)
    {
        consumed = removed_prefix_chars + static_cast<std::size_t>(-r);
    }

    BOOST_INT256_ASSERT(t_buffer_len >= consumed);
    const auto return_chars {t_buffer_len - consumed};

    for (std::size_t i {}; i < return_chars; ++i)
    {
        is.putback(t_buffer[t_buffer_len - i - 1]);
    }

    // from_chars returns the negated number of characters consumed on success, so
    // anything not negative means no digits were extracted: r == 0 is a first
    // character that is not a digit in the base, and r > 0 is an errno value
    // (EINVAL for an empty input or a sign, EDOM for a value that does not fit).
    // The stream has to report all of those as a failure. This must come after the
    // putback loop: putback fails its own sentry once failbit is set.
    if (r >= 0)
    {
        v = LibIntegerType{};
        is.setstate(std::ios_base::failbit);
    }

    return is;
}

BOOST_INT256_EXPORT template <typename charT, typename traits, typename LibIntegerType>
auto operator<<(std::basic_ostream<charT, traits>& os, const LibIntegerType& v)
    -> std::enable_if_t<detail::is_streamable_overload_v<LibIntegerType>, std::basic_ostream<charT, traits>&>
{
    char buffer[detail::mini_to_chars_buffer_size] {};

    const auto flags {os.flags()};
    int base {10};
    bool uppercase {false};
    if (flags & std::ios_base::oct)
    {
        base = 8;
    }
    else if (flags & std::ios_base::hex)
    {
        base = 16;
    }

    if (flags & std::ios_base::uppercase)
    {
        uppercase = true;
    }

    // mini_to_chars already writes a leading '-' for a negative int256 (never for
    // uint256), so the sign is peeled off the front here rather than reconstructed
    auto digits_first {detail::mini_to_chars(buffer, v, base, uppercase)};
    const bool negative {*digits_first == '-'};

    if (negative)
    {
        ++digits_first;
    }

    // "head" is the sign and the base prefix, kept as its own short run so that
    // std::internal can place the fill between it and the digits; the digits
    // themselves never move, unlike an earlier version of this function that spliced
    // the prefix in front of an already-written sign (Boost.Int128 finding C: that
    // gave "0x-ff" instead of "-0xff" when done in the wrong order)
    char head[3] {};
    std::size_t head_len {0};

    if (negative)
    {
        head[head_len++] = '-';
    }
    else
    {
        // showpos prints a '+' for a non-negative int256 in decimal only, exactly like
        // the builtin signed integer types; uint256 (is_signed false) never prints one
        BOOST_INT256_IF_CONSTEXPR (std::numeric_limits<LibIntegerType>::is_signed)
        {
            if ((flags & std::ios_base::showpos) && base == 10)
            {
                head[head_len++] = '+';
            }
        }
    }

    // A zero prints as a bare "0" with showbase, the same as the builtin types
    if ((flags & std::ios_base::showbase) && v != 0U)
    {
        if (base == 8)
        {
            head[head_len++] = '0';
        }
        else if (base == 16)
        {
            head[head_len++] = '0';
            head[head_len++] = uppercase ? 'X' : 'x';
        }
    }

    const auto digits_len {static_cast<std::size_t>(detail::strlen(digits_first))};
    const auto total_len {head_len + digits_len};

    // A formatted output function always consumes the requested width, whether or not
    // any padding is actually needed
    const auto requested_width {os.width()};
    os.width(0);
    const std::size_t pad {(requested_width > 0 && static_cast<std::size_t>(requested_width) > total_len) ?
                            static_cast<std::size_t>(requested_width) - total_len : std::size_t{0}};

    const charT fill_char {os.fill()};
    const auto adjust {flags & std::ios_base::adjustfield};

    charT t_head[3] {};
    charT t_digits[detail::mini_to_chars_buffer_size] {};

    // Widened element by element even for char: a std::memcpy here makes GCC 15 ICE
    // (nonnull_arg_p) when this is instantiated from the module in a consumer
    for (std::size_t i {}; i < head_len; ++i)
    {
        t_head[i] = static_cast<charT>(head[i]);
    }

    for (std::size_t i {}; i < digits_len; ++i)
    {
        t_digits[i] = static_cast<charT>(digits_first[i]);
    }

    // Unformatted output (write, put): the width was already consumed above, so using
    // the formatted inserters here would pad a second time
    const auto write_fill = [&os, fill_char](const std::size_t n)
    {
        for (std::size_t i {}; i < n; ++i)
        {
            os.put(fill_char);
        }
    };

    if (adjust == std::ios_base::left)
    {
        os.write(t_head, static_cast<std::streamsize>(head_len));
        os.write(t_digits, static_cast<std::streamsize>(digits_len));
        write_fill(pad);
    }
    else if (adjust == std::ios_base::internal)
    {
        os.write(t_head, static_cast<std::streamsize>(head_len));
        write_fill(pad);
        os.write(t_digits, static_cast<std::streamsize>(digits_len));
    }
    else
    {
        // right, or no adjustfield flag set: the builtin signed and unsigned integer
        // types both pad before the whole sign-and-prefix-and-digits sequence here
        write_fill(pad);
        os.write(t_head, static_cast<std::streamsize>(head_len));
        os.write(t_digits, static_cast<std::streamsize>(digits_len));
    }

    return os;
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_IOSTREAM_HPP
// ===== END boost/int256/iostream.hpp =====
// ===== BEGIN boost/int256/literals.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Adapted from Boost.Int128 (Copyright 2022 Peter Dimov, Copyright 2025 Matt Borland)

#ifndef BOOST_INT256_LITERALS_HPP
#define BOOST_INT256_LITERALS_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/mini_from_chars.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/utilities.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstddef>

#endif

namespace boost {
namespace int256 {
namespace literals {

// A malformed or out-of-range literal is a compile-time error wherever the literal is a
// constant expression. Reached at run time there is no value to return, so the operators
// are noexcept and the failure terminates the program.

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator ""_u256(const char* str) noexcept
{
    return detail::parse_literal<uint256>(str, str + detail::strlen(str));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator ""_U256(const char* str) noexcept
{
    return detail::parse_literal<uint256>(str, str + detail::strlen(str));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator ""_u256(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<uint256>(str, str + len);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 operator ""_U256(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<uint256>(str, str + len);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator ""_i256(const char* str) noexcept
{
    return detail::parse_literal<int256>(str, str + detail::strlen(str));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator ""_I256(const char* str) noexcept
{
    return detail::parse_literal<int256>(str, str + detail::strlen(str));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator ""_i256(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<int256>(str, str + len);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 operator ""_I256(const char* str, std::size_t len) noexcept
{
    return detail::parse_literal<int256>(str, str + len);
}

} // namespace literals
} // namespace int256
} // namespace boost

// ===== BEGIN boost/int256/detail/literal_macros.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt
//
// Adapted from Boost.Int128 (Copyright 2022 Peter Dimov, Copyright 2025 Matt Borland)

#ifndef BOOST_INT256_DETAIL_LITERAL_MACROS_HPP
#define BOOST_INT256_DETAIL_LITERAL_MACROS_HPP

// Convenience macros for the user-defined literals. This header intentionally has
// no includes and declares nothing, so module consumers can pull it in on its own
// to obtain the macros (macros are never part of a module's exported interface).

#define BOOST_INT256_STRINGIFY(x) #x
#define BOOST_INT256_UINT256_C(x) boost::int256::literals::operator""_u256(BOOST_INT256_STRINGIFY(x))
#define BOOST_INT256_INT256_C(x) boost::int256::literals::operator""_i256(BOOST_INT256_STRINGIFY(x))

#endif // BOOST_INT256_DETAIL_LITERAL_MACROS_HPP
// ===== END boost/int256/detail/literal_macros.hpp =====

#endif // BOOST_INT256_LITERALS_HPP
// ===== END boost/int256/literals.hpp =====
// ===== BEGIN boost/int256/numeric.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_NUMERIC_HPP
#define BOOST_INT256_NUMERIC_HPP

// [amalgamate] skipped duplicate include of boost/int256/bit.hpp
// ===== BEGIN boost/int256/cstdlib.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_CSTDLIB_HPP
#define BOOST_INT256_CSTDLIB_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/common_div.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

namespace boost {
namespace int256 {

BOOST_INT256_EXPORT struct u256div_t
{
    uint256 quot;
    uint256 rem;
};

// Quotient and remainder of a single division, in the style of std::div
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr u256div_t div(const uint256& x, const uint256& y) noexcept
{
    if (y == 0U)
    {
        BOOST_INT256_UNREACHABLE;
    }

    u256div_t res {};
    detail::divide<true>(x, y, res.quot, res.rem);
    return res;
}

BOOST_INT256_EXPORT struct i256div_t
{
    int256 quot;
    int256 rem;
};

// Quotient and remainder of a single division, in the style of std::div
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr i256div_t div(const int256& x, const int256& y) noexcept
{
    if (y == 0)
    {
        BOOST_INT256_UNREACHABLE;
    }

    const auto abs_x {detail::to_unsigned_bits(abs(x))};
    const auto abs_y {detail::to_unsigned_bits(abs(y))};
    const auto negative_quot {(x.signed_high() < 0) != (y.signed_high() < 0)};
    const auto negative_rem {x.signed_high() < 0};

    i256div_t res {};

    if (abs_x < abs_y)
    {
        res.rem = x;
        return res;
    }

    uint256 quotient {};
    uint256 remainder {};
    detail::divide<true>(abs_x, abs_y, quotient, remainder);

    const auto signed_quotient {detail::to_signed_bits(quotient)};
    const auto signed_remainder {detail::to_signed_bits(remainder)};

    res.quot = negative_quot ? -signed_quotient : signed_quotient;
    res.rem = negative_rem ? -signed_remainder : signed_remainder;

    return res;
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_CSTDLIB_HPP
// ===== END boost/int256/cstdlib.hpp =====
// ===== BEGIN boost/int256/utilities.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_UTILITIES_HPP
#define BOOST_INT256_UTILITIES_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/bit.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/traits.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int256 {

namespace detail {

// Modular addition for 256-bit operands assuming 0 <= a, b < m
BOOST_INT256_HOST_DEVICE constexpr uint256 addmod(const uint256& a, const uint256& b, const uint256& m) noexcept
{
    const uint256 s {a + b};

    if (s < a || s >= m)
    {
        return s - m;
    }

    return s;
}

// Modular multiplication via shift-and-add for the full 256-bit modulus case
BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 mulmod_shift(uint256 a, uint256 b, const uint256& m) noexcept
{
    uint256 result {};

    while (b != 0U)
    {
        if ((b.words[0] & UINT64_C(1)) != UINT64_C(0))
        {
            result = addmod(result, a, m);
        }

        a = addmod(a, a, m);
        b >>= 1U;
    }

    return result;
}

// Modular multiplication when the modulus fits in 64 bits. The 128-bit product is
// exact in a 256-bit type, so a single reduction suffices.
BOOST_INT256_HOST_DEVICE constexpr std::uint64_t mulmod_word(const std::uint64_t a, const std::uint64_t b, const std::uint64_t m) noexcept
{
    return ((uint256{a} * uint256{b}) % uint256{m}).words[0];
}

} // namespace detail

// Computes (base ^ exp) mod m using fast modular exponentiation with
// optimizations specific to the boost::int256 library type
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 powm(uint256 base, uint256 exp, const uint256& m) noexcept
{
    if (BOOST_INT256_UNLIKELY(m == 0U))
    {
        return uint256{};
    }

    if (m == 1U)
    {
        return uint256{};
    }

    if (exp == 0U)
    {
        return uint256{1U};
    }

    base %= m;

    if (base == 0U)
    {
        return uint256{};
    }

    // Power-of-two modulus: reduction is just a bitmask.
    if (has_single_bit(m))
    {
        const uint256 mask {m - 1U};
        uint256 result {1U};

        while (exp != 0U)
        {
            if ((exp.words[0] & UINT64_C(1)) != UINT64_C(0))
            {
                result = (result * base) & mask;
            }

            base = (base * base) & mask;
            exp >>= 1U;
        }

        return result;
    }

    // Modulus fits in 64 bits: stay in 64-bit lanes.
    if ((m.words[1] | m.words[2] | m.words[3]) == UINT64_C(0))
    {
        const auto mm {m.words[0]};
        std::uint64_t result {1};
        auto b {base.words[0]};

        while (exp != 0U)
        {
            if ((exp.words[0] & UINT64_C(1)) != UINT64_C(0))
            {
                result = detail::mulmod_word(result, b, mm);
            }

            b = detail::mulmod_word(b, b, mm);
            exp >>= 1U;
        }

        return uint256{result};
    }

    // General 256-bit modulus: shift-and-add for each squaring keeps every
    // intermediate strictly below m without needing a 512-bit product.
    uint256 result {1U};

    while (exp != 0U)
    {
        if ((exp.words[0] & UINT64_C(1)) != UINT64_C(0))
        {
            result = detail::mulmod_shift(result, base, m);
        }

        base = detail::mulmod_shift(base, base, m);
        exp >>= 1U;
    }

    return result;
}

// Computes base^exp using exponentiation by squaring. The result is reduced
// modulo 2^256, mirroring the wrap-around behavior of operator*.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 ipow(uint256 base, std::uint64_t exp) noexcept
{
    uint256 result {1U};

    while (exp != 0U)
    {
        if ((exp & 1U) != 0U)
        {
            result *= base;
        }

        exp >>= 1U;

        if (exp != 0U)
        {
            base *= base;
        }
    }

    return result;
}

// Integer square root: returns floor(sqrt(n)).
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 isqrt(const uint256& n) noexcept
{
    if (n < 2U)
    {
        return n;
    }

    // 2^ceil(bit_width(n)/2) is the smallest power of two whose square exceeds n.
    uint256 x {uint256{1U} << ((bit_width(n) + 1) / 2)};

    while (true)
    {
        const uint256 y {(x + n / x) >> 1U};

        if (y >= x)
        {
            return x;
        }

        x = y;
    }
}

// Signed overload of powm. Returns the non-negative residue in [0, m); m <= 0 or
// exp < 0 gives 0. A negative base is reduced into [0, m) before the unsigned
// exponentiation runs, rather than letting a negative residue come back out of it.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 powm(const int256& base, const int256& exp, const int256& m) noexcept
{
    if (BOOST_INT256_UNLIKELY(m <= 0 || exp < 0))
    {
        return int256{};
    }

    // Explicit types: nvcc 12.8 drops the cast from `const auto x {static_cast<T>(e)}`
    const uint256 um {static_cast<uint256>(m)};

    uint256 ub {};

    if (base.signed_high() < 0)
    {
        const uint256 magnitude {static_cast<uint256>(abs(base))};
        const auto r {magnitude % um};
        ub = r == 0U ? uint256{} : um - r;
    }
    else
    {
        ub = static_cast<uint256>(base) % um;
    }

    return detail::to_signed_bits(powm(ub, static_cast<uint256>(exp), um));
}

// Signed overload of ipow. Wraps modulo 2^256 on overflow, matching operator*.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 ipow(int256 base, std::uint64_t exp) noexcept
{
    int256 result {1};

    while (exp != 0U)
    {
        if (static_cast<bool>(exp & 1U))
        {
            result *= base;
        }

        exp >>= 1U;

        if (exp != 0U)
        {
            base *= base;
        }
    }

    return result;
}

// Signed overload of isqrt. A negative input returns 0.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 isqrt(const int256& n) noexcept
{
    if (BOOST_INT256_UNLIKELY(n.signed_high() < 0))
    {
        return int256{};
    }

    return detail::to_signed_bits(isqrt(static_cast<uint256>(n)));
}

namespace detail {

// The C23 checked integer macros accept any integer type for their operands
// except bool, plain char, enumerated types, and bit-precise (_BitInt) types.
// The builtin 128-bit types are not std::is_integral in strict mode, so the
// library traits decide instead.
template <typename T>
struct valid_checked_type : std::integral_constant<bool, ((std::is_integral<T>::value || is_any_integer_v<T>) &&
                                                          !std::is_same<T, bool>::value &&
                                                          !std::is_same<T, char>::value) ||
                                                         is_int128_interop_v<T>> {};

template <>
struct valid_checked_type<uint256> : std::true_type {};

template <>
struct valid_checked_type<int256> : std::true_type {};

// Whether an operand type carries a sign. std::numeric_limits is not required to be
// specialized for the builtin 128-bit types, so the library trait answers instead.
// int256 is added directly rather than through is_signed_integer_v, which backs the
// SignedInteger concept used to mix a builtin into int256 itself and must not also
// match int256 (that would make int256 op int256 ambiguous with int256 op SignedInteger)
template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_signed_operand_v = is_signed_integer_v<T> || std::is_same<T, int256>::value ||
                                                        int128_interop<T>::is_signed;

// The extreme values of a target type expressed as 256-bit magnitudes, so the checked
// and comparison functions never need std::numeric_limits of a builtin 128-bit type
template <typename T>
struct decomposed_limits
{
    static BOOST_INT256_HOST_DEVICE constexpr T max_value() noexcept
    {
        return (std::numeric_limits<T>::max)();
    }

    static BOOST_INT256_HOST_DEVICE constexpr uint256 max_magnitude() noexcept
    {
        return static_cast<uint256>((std::numeric_limits<T>::max)());
    }

    // Magnitude of the most negative value, and zero for an unsigned type
    static BOOST_INT256_HOST_DEVICE constexpr uint256 min_magnitude() noexcept
    {
        return is_signed_operand_v<T> ? max_magnitude() + uint256{1U} : uint256{};
    }
};

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

template <>
struct decomposed_limits<builtin_u128>
{
    static BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR builtin_u128 max_value() noexcept
    {
        return ~static_cast<builtin_u128>(0);
    }

    static BOOST_INT256_HOST_DEVICE constexpr uint256 max_magnitude() noexcept
    {
        return uint256{UINT64_C(0), UINT64_C(0), UINT64_MAX, UINT64_MAX};
    }

    static BOOST_INT256_HOST_DEVICE constexpr uint256 min_magnitude() noexcept
    {
        return uint256{};
    }
};

template <>
struct decomposed_limits<builtin_i128>
{
    static BOOST_INT256_HOST_DEVICE BOOST_INT256_BUILTIN_CONSTEXPR builtin_i128 max_value() noexcept
    {
        // On MSVC this is routed through the isolated-namespace helper (see
        // config.hpp): a plain infix >> here, even with an exactly typed right
        // operand, is ambiguous between std::_Unsigned128's hidden friend and
        // uint256's own operator>>(uint256, builtin_u128) exact match (finding F12)
        #ifdef BOOST_INT256_HAS_MSVC_INT128
        return static_cast<builtin_i128>(boost::int256_detail::builtin128_shr_u(~static_cast<builtin_u128>(0), 1));
        #else
        return static_cast<builtin_i128>(~static_cast<builtin_u128>(0) >> static_cast<builtin_u128>(1));
        #endif
    }

    static BOOST_INT256_HOST_DEVICE constexpr uint256 max_magnitude() noexcept
    {
        return uint256{UINT64_C(0), UINT64_C(0), UINT64_C(0x7FFFFFFFFFFFFFFF), UINT64_MAX};
    }

    static BOOST_INT256_HOST_DEVICE constexpr uint256 min_magnitude() noexcept
    {
        return uint256{UINT64_C(0), UINT64_C(0), UINT64_C(0x8000000000000000), UINT64_C(0)};
    }
};

#endif // Builtin 128-bit limits

// Widen an integer operand to its 256-bit two's complement bit pattern. The converting
// constructor sign fills the upper words for a signed operand and zero fills for an
// unsigned one, so a single conversion covers both.
template <typename T>
BOOST_INT256_HOST_DEVICE constexpr uint256 ckd_widen(const T value) noexcept
{
    return static_cast<uint256>(value);
}

// Sign and magnitude of an operand together with its 256-bit two's complement
// image. magnitude is the absolute value; negative records the sign.
struct ckd_operand
{
    uint256 raw;
    uint256 magnitude;
    bool negative;
};

template <typename T>
BOOST_INT256_HOST_DEVICE constexpr ckd_operand ckd_decompose(const T value) noexcept
{
    const uint256 raw {ckd_widen(value)};
    const bool negative {is_signed_operand_v<T> && ((raw >> 255U) != 0U)};
    return ckd_operand{raw, negative ? uint256{} - raw : raw, negative};
}

// Exact signed sum of two operands given as (magnitude, sign). carry marks a
// 257th bit, which no 256-bit or narrower target can represent.
struct ckd_sum_result
{
    uint256 magnitude;
    bool negative;
    bool carry;
};

BOOST_INT256_HOST_DEVICE constexpr ckd_sum_result ckd_signed_sum(const uint256& a_magnitude, const bool a_negative,
                                                                const uint256& b_magnitude, const bool b_negative) noexcept
{
    if (a_negative == b_negative)
    {
        // Equal signs: magnitudes add and may overflow into a 257th bit.
        const uint256 magnitude {a_magnitude + b_magnitude};
        return ckd_sum_result{magnitude, a_negative, magnitude < a_magnitude};
    }

    // Opposite signs: the smaller magnitude is subtracted and never carries.
    if (a_magnitude >= b_magnitude)
    {
        return ckd_sum_result{a_magnitude - b_magnitude, a_negative, false};
    }

    return ckd_sum_result{b_magnitude - a_magnitude, b_negative, false};
}

// Whether a result of the given sign and magnitude fits in T1. exceeds_width
// forces overflow when the true magnitude does not even fit in 256 bits.
template <typename T1>
BOOST_INT256_HOST_DEVICE constexpr bool ckd_overflows(const uint256& magnitude, const bool negative, const bool exceeds_width) noexcept
{
    if (exceeds_width)
    {
        return true;
    }

    if (negative)
    {
        return magnitude > decomposed_limits<T1>::min_magnitude();
    }

    return magnitude > decomposed_limits<T1>::max_magnitude();
}

} // namespace detail

// Checked addition following the C23 <stdckdint.h> ckd_add contract.
//
// Computes a + b as if both operands were represented in a signed integer
// type of infinite range and then converts that exact result to the type
// pointed to by result. *result always receives the exact result wrapped
// around to the width of *result. Returns false when *result represents the
// exact mathematical sum, and true when the sum did not fit and wrap-around
// occurred.
BOOST_INT256_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT256_HOST_DEVICE constexpr bool ckd_add(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_add operands must be integer types other than bool and plain char.");

    const auto op_a {detail::ckd_decompose(a)};
    const auto op_b {detail::ckd_decompose(b)};

    // The modular sum of the widened images is the exact sum mod 2^256, which
    // is all the wrapped result needs for any target no wider than 256 bits.
    *result = detail::convert_to<T1>(op_a.raw + op_b.raw);

    const auto sum {detail::ckd_signed_sum(op_a.magnitude, op_a.negative, op_b.magnitude, op_b.negative)};
    return detail::ckd_overflows<T1>(sum.magnitude, sum.negative, sum.carry);
}

// Checked subtraction following the C23 <stdckdint.h> ckd_sub contract.
//
// Behaves as ckd_add for a - b: *result receives the exact difference wrapped
// to its width, and the return value reports whether that difference did not
// fit.
BOOST_INT256_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT256_HOST_DEVICE constexpr bool ckd_sub(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_sub operands must be integer types other than bool and plain char.");

    const auto op_a {detail::ckd_decompose(a)};
    const auto op_b {detail::ckd_decompose(b)};

    *result = detail::convert_to<T1>(op_a.raw - op_b.raw);

    // a - b is a + (-b): negating b flips its sign while keeping its magnitude.
    const auto difference {detail::ckd_signed_sum(op_a.magnitude, op_a.negative, op_b.magnitude, !op_b.negative)};
    return detail::ckd_overflows<T1>(difference.magnitude, difference.negative, difference.carry);
}

// Checked multiplication following the C23 <stdckdint.h> ckd_mul contract.
//
// Computes a * b as if both operands had infinite range, stores the result
// wrapped to the width of *result, and returns true when the exact product did
// not fit.
BOOST_INT256_EXPORT template <typename T1, typename T2, typename T3>
BOOST_INT256_HOST_DEVICE constexpr bool ckd_mul(T1* result, const T2 a, const T3 b) noexcept
{
    static_assert(detail::valid_checked_type<T1>::value &&
                  detail::valid_checked_type<T2>::value &&
                  detail::valid_checked_type<T3>::value,
                  "ckd_mul operands must be integer types other than bool and plain char.");

    const auto op_a {detail::ckd_decompose(a)};
    const auto op_b {detail::ckd_decompose(b)};

    *result = detail::convert_to<T1>(op_a.raw * op_b.raw);

    // The product magnitude needs more than 256 bits exactly when it exceeds
    // the 256-bit maximum. Dividing the maximum by one magnitude tests that
    // without forming a 512-bit product.
    const bool exceeds_width {op_a.magnitude != 0U &&
                              op_b.magnitude > ((std::numeric_limits<uint256>::max)() / op_a.magnitude)};

    const uint256 product_magnitude {op_a.magnitude * op_b.magnitude};
    const bool product_negative {op_a.negative != op_b.negative};

    return detail::ckd_overflows<T1>(product_magnitude, product_negative, exceeds_width);
}

namespace detail {

// See: https://eel.is/c++draft/utility.intcmp
// [Note 1: These function templates cannot be used to compare byte, char, char8_t,
// char16_t, char32_t, wchar_t, and bool. end note]
template <typename T>
struct valid_comparison_type
{
    static constexpr bool value = std::is_integral<T>::value &&
                                  !std::is_same<T, char>::value &&
                                  !std::is_same<T, char16_t>::value &&
                                  !std::is_same<T, char32_t>::value &&
                                  !std::is_same<T, wchar_t>::value &&
                                  !std::is_same<T, bool>::value
                                  #if defined(__cpp_char8_t)
                                  && !std::is_same<T, char8_t>::value
                                  #endif
                                  #if defined(__cpp_lib_byte) && __cpp_lib_byte >= 201603L
                                  && !std::is_same<T, std::byte>::value
                                  #endif
                                  ;
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_valid_comparison_type_v = valid_comparison_type<T>::value;

// Allow the builtins to be used when available
template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_wide_type_v = std::is_same<T, uint256>::value ||
                                                    std::is_same<T, int256>::value
    #if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)
                                                    || std::is_same<T, builtin_i128>::value
                                                    || std::is_same<T, builtin_u128>::value
    #endif
                                                    || is_int128_interop_v<T>;

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_valid_comparison_operand_v = is_valid_comparison_type_v<T> ||
                                                                   is_wide_type_v<T>;

// Mathematical equality of two integers regardless of their signedness, via the
// same (sign, magnitude) decomposition.
template <typename T, typename U>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_equal_impl(const T lhs, const U rhs) noexcept
{
    const auto a {ckd_decompose(lhs)};
    const auto b {ckd_decompose(rhs)};

    return (a.negative == b.negative) && (a.magnitude == b.magnitude);
}

// Mathematical less-than of two integers regardless of their signedness, via the
// same (sign, magnitude) decomposition.
template <typename T, typename U>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_less_impl(const T lhs, const U rhs) noexcept
{
    const auto a {ckd_decompose(lhs)};
    const auto b {ckd_decompose(rhs)};

    if (a.negative != b.negative)
    {
        return a.negative;
    }

    return a.negative ? (a.magnitude > b.magnitude) : (a.magnitude < b.magnitude);
}

template <typename T, typename U>
BOOST_INT256_INLINE_CONSTEXPR bool enable_comparison_v = is_valid_comparison_operand_v<T> &&
                                                         is_valid_comparison_operand_v<U> &&
                                                         (is_wide_type_v<T> || is_wide_type_v<U>);

} // namespace detail

// C++26 integer comparison functions (https://eel.is/c++draft/utility.intcmp)
// extended to the library and builtin wide types and available from C++14.

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_equal(const T lhs, const U rhs) noexcept
{
    return detail::cmp_equal_impl(lhs, rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_not_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_equal_impl(lhs, rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_less(const T lhs, const U rhs) noexcept
{
    return detail::cmp_less_impl(lhs, rhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_greater(const T lhs, const U rhs) noexcept
{
    return detail::cmp_less_impl(rhs, lhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_less_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_less_impl(rhs, lhs);
}

BOOST_INT256_EXPORT template <typename T, typename U, std::enable_if_t<detail::enable_comparison_v<T, U>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool cmp_greater_equal(const T lhs, const U rhs) noexcept
{
    return !detail::cmp_less_impl(lhs, rhs);
}

// Whether t is representable in the target type R.
BOOST_INT256_EXPORT template <typename R, typename T, std::enable_if_t<detail::enable_comparison_v<R, T>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr bool in_range(const T t) noexcept
{
    const auto op {detail::ckd_decompose(t)};

    if (op.negative)
    {
        return detail::is_signed_operand_v<R> && op.magnitude <= detail::decomposed_limits<R>::min_magnitude();
    }

    return op.magnitude <= detail::decomposed_limits<R>::max_magnitude();
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_UTILITIES_HPP
// ===== END boost/int256/utilities.hpp =====
// [amalgamate] skipped duplicate include of boost/int256/detail/traits.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/ctz.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstdint>
#include <limits>
#include <type_traits>

#endif

namespace boost {
namespace int256 {

namespace detail {

// The target types saturating_cast accepts: the ten standard integer types, the
// library type itself, and the builtin 128-bit types where they exist
template <typename IntegerType>
struct reduced_integers
{
    static constexpr bool value {std::is_same<IntegerType, signed char>::value ||
                                 std::is_same<IntegerType, unsigned char>::value ||
                                 std::is_same<IntegerType, signed short>::value ||
                                 std::is_same<IntegerType, unsigned short>::value ||
                                 std::is_same<IntegerType, signed int>::value ||
                                 std::is_same<IntegerType, unsigned int>::value ||
                                 std::is_same<IntegerType, signed long>::value ||
                                 std::is_same<IntegerType, unsigned long>::value ||
                                 std::is_same<IntegerType, signed long long>::value ||
                                 std::is_same<IntegerType, unsigned long long>::value ||
                                 std::is_same<IntegerType, uint256>::value ||
                                 std::is_same<IntegerType, int256>::value};
};

#if defined(BOOST_INT256_HAS_INT128) || defined(BOOST_INT256_HAS_MSVC_INT128)

template <typename IntegerType>
BOOST_INT256_INLINE_CONSTEXPR bool is_reduced_integer_v {reduced_integers<IntegerType>::value ||
                                                         std::is_same<IntegerType, detail::builtin_i128>::value ||
                                                         std::is_same<IntegerType, detail::builtin_u128>::value ||
                                                         is_int128_interop_v<IntegerType>};

#else

template <typename IntegerType>
BOOST_INT256_INLINE_CONSTEXPR bool is_reduced_integer_v {reduced_integers<IntegerType>::value || is_int128_interop_v<IntegerType>};

#endif // 128-bit

} // namespace detail

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 saturating_add(const uint256& x, const uint256& y) noexcept
{
    const auto z {x + y};

    if (z < x)
    {
        return (std::numeric_limits<uint256>::max)();
    }

    return z;
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 saturating_sub(const uint256& x, const uint256& y) noexcept
{
    const auto z {x - y};

    if (z > x)
    {
        return (std::numeric_limits<uint256>::min)();
    }

    return z;
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 saturating_mul(const uint256& x, const uint256& y) noexcept
{
    uint256 res {};
    return ckd_mul(&res, x, y) ? (std::numeric_limits<uint256>::max)() : res;
}

// An unsigned quotient can never overflow, so this is a plain division. A zero divisor
// is undefined, exactly as it is for operator/ and for the builtin integer types.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 saturating_div(const uint256& x, const uint256& y) noexcept
{
    return x / y;
}

BOOST_INT256_EXPORT template <typename TargetType, std::enable_if_t<detail::is_reduced_integer_v<TargetType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr TargetType saturating_cast(const uint256& value) noexcept
{
    BOOST_INT256_IF_CONSTEXPR (std::is_same<uint256, TargetType>::value)
    {
        return detail::convert_to<TargetType>(value);
    }
    // A uint256 target int256 source clamps to int256's max(); a negative source can
    // never occur here because value is itself unsigned
    else BOOST_INT256_IF_CONSTEXPR (std::is_same<int256, TargetType>::value)
    {
        if (value > detail::decomposed_limits<int256>::max_magnitude())
        {
            return (std::numeric_limits<int256>::max)();
        }

        return static_cast<int256>(value);
    }
    else
    {
        if (value > detail::decomposed_limits<TargetType>::max_magnitude())
        {
            return detail::decomposed_limits<TargetType>::max_value();
        }

        return detail::convert_to<TargetType>(value);
    }
}

#ifdef _MSC_VER
#  pragma warning(push)
#  pragma warning(disable : 4146) // Unary minus applied to unsigned type, result still unsigned
#endif

// Detects overflow before the addition or subtraction, so neither ever triggers
// signed overflow UB. Same reasoning as Boost.Int128's own signed saturating_add/sub
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 saturating_add(const int256& x, const int256& y) noexcept
{
    if (x.signed_high() >= 0 && y.signed_high() >= 0)
    {
        if (x > (std::numeric_limits<int256>::max)() - y)
        {
            return (std::numeric_limits<int256>::max)();
        }
    }
    else if (x.signed_high() < 0 && y.signed_high() < 0)
    {
        if (x < (std::numeric_limits<int256>::min)() - y)
        {
            return (std::numeric_limits<int256>::min)();
        }
    }

    return x + y;
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 saturating_sub(const int256& x, const int256& y) noexcept
{
    if (x.signed_high() >= 0 && y.signed_high() < 0)
    {
        if (x > (std::numeric_limits<int256>::max)() + y)
        {
            return (std::numeric_limits<int256>::max)();
        }
    }
    else if (x.signed_high() < 0 && y.signed_high() >= 0)
    {
        if (x < (std::numeric_limits<int256>::min)() + y)
        {
            return (std::numeric_limits<int256>::min)();
        }
    }

    return x - y;
}

#ifdef _MSC_VER
#  pragma warning(pop)
#endif

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 saturating_mul(const int256& x, const int256& y) noexcept
{
    int256 res {};
    const auto overflowed {ckd_mul(&res, x, y)};

    if (overflowed)
    {
        return (x.signed_high() < 0) != (y.signed_high() < 0) ? (std::numeric_limits<int256>::min)()
                                                               : (std::numeric_limits<int256>::max)();
    }

    return res;
}

// The only possible overflow is min() / -1, whose exact quotient (2^255) does not fit
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 saturating_div(const int256& x, const int256& y) noexcept
{
    if (BOOST_INT256_UNLIKELY(x == (std::numeric_limits<int256>::min)() && y == -1))
    {
        return (std::numeric_limits<int256>::max)();
    }

    return x / y;
}

BOOST_INT256_EXPORT template <typename TargetType, std::enable_if_t<detail::is_reduced_integer_v<TargetType>, bool> = true>
BOOST_INT256_HOST_DEVICE constexpr TargetType saturating_cast(const int256& value) noexcept
{
    BOOST_INT256_IF_CONSTEXPR (std::is_same<int256, TargetType>::value)
    {
        return detail::convert_to<TargetType>(value);
    }
    // uint256 holds every non-negative int256, so only a negative source clamps (to 0)
    else BOOST_INT256_IF_CONSTEXPR (std::is_same<uint256, TargetType>::value)
    {
        return value.signed_high() < 0 ? static_cast<TargetType>(0) : detail::convert_to<TargetType>(value);
    }
    else
    {
        // decomposed_limits rather than std::numeric_limits, which is not required to be
        // specialized for the builtin 128-bit types
        const int256 max_value {detail::decomposed_limits<TargetType>::max_magnitude()};
        const int256 min_value {-int256{detail::decomposed_limits<TargetType>::min_magnitude()}};

        if (value > max_value)
        {
            return detail::decomposed_limits<TargetType>::max_value();
        }
        else if (value < min_value)
        {
            return detail::convert_to<TargetType>(min_value);
        }

        return detail::convert_to<TargetType>(value);
    }
}

namespace detail {

// Binary GCD on a single word, used once both operands are narrow enough
BOOST_INT256_TEST_EXPORT BOOST_INT256_HOST_DEVICE constexpr std::uint64_t gcd64(std::uint64_t x, std::uint64_t y) noexcept
{
    if (x == 0)
    {
        return y;
    }
    if (y == 0)
    {
        return x;
    }

    const auto s {countr_zero(x | y)};
    x >>= countr_zero(x);

    do
    {
        y >>= countr_zero(y);
        if (x > y)
        {
            const auto temp {x};
            x = y;
            y = temp;
        }

        y -= x;
    } while (y != 0);

    return x << s;
}

} // namespace detail

// Binary (Stein) GCD. The loop drops into the 64-bit routine as soon as both
// operands fit in a single word.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 gcd(uint256 a, uint256 b) noexcept
{
    if (a == 0U)
    {
        return b;
    }
    if (b == 0U)
    {
        return a;
    }

    const auto a_zero {countr_zero(a)};
    const auto b_zero {countr_zero(b)};
    const auto shift {b_zero < a_zero ? b_zero : a_zero};
    a >>= shift;
    b >>= shift;

    // The invariant of the loop below is that a is odd
    a >>= countr_zero(a);

    while (true)
    {
        b >>= countr_zero(b);

        if (a > b)
        {
            const uint256 temp {a};
            a = b;
            b = temp;
        }

        b -= a;

        if (b == 0U)
        {
            return a << shift;
        }

        // Stop doing 256-bit math as soon as we can
        if (((a.words[1] | a.words[2] | a.words[3]) | (b.words[1] | b.words[2] | b.words[3])) == UINT64_C(0))
        {
            return uint256{detail::gcd64(a.words[0], b.words[0])} << shift;
        }
    }
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 lcm(const uint256& a, const uint256& b) noexcept
{
    if (a == 0U || b == 0U)
    {
        return uint256{};
    }

    // Calculate GCD first
    const auto g {gcd(a, b)};

    // Compute LCM avoiding overflow: (a/gcd) * b
    return (a / g) * b;
}

// Both gcd and lcm work on the magnitudes: abs() is exact for min() (its magnitude is
// 2^255, which to_unsigned_bits reports correctly), and converting the unsigned result
// back reinterprets that same bit pattern, so gcd(min(), 0) == min() and lcm wraps
// modulo 2^256 exactly like operator*, matching Boost.Int128
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 gcd(const int256& a, const int256& b) noexcept
{
    return detail::to_signed_bits(gcd(detail::to_unsigned_bits(abs(a)), detail::to_unsigned_bits(abs(b))));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 lcm(const int256& a, const int256& b) noexcept
{
    return detail::to_signed_bits(lcm(detail::to_unsigned_bits(abs(a)), detail::to_unsigned_bits(abs(b))));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 midpoint(const uint256& a, const uint256& b) noexcept
{
    // Bit manipulation formula works for unsigned integers
    auto mid {(a & b) + ((a ^ b) >> 1U)};

    // std::midpoint rounds towards the first parameter
    if (((a ^ b) & 1U) && a > b)
    {
        ++mid;
    }

    return mid;
}

// For signed integers: a + (b - a) / 2, or a - (a - b) / 2, whichever keeps the
// intermediate difference non-negative. The difference is computed in the unsigned
// domain (never negative there, and always < 2^255 since it is a distance between two
// values in a 256-bit two's complement range), so it converts back to a non-negative
// int256 exactly, and integer division truncates toward the first argument, as required
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 midpoint(const int256& a, const int256& b) noexcept
{
    const auto ua {detail::to_unsigned_bits(a)};
    const auto ub {detail::to_unsigned_bits(b)};

    if (a <= b)
    {
        const auto diff {ub - ua};
        return a + detail::to_signed_bits(diff / 2U);
    }
    else
    {
        const auto diff {ua - ub};
        return a - detail::to_signed_bits(diff / 2U);
    }
}

// Quotient and remainder of a single division, following the div_result<T> proposed for the
// standard library by P3724 (Integer division)
BOOST_INT256_EXPORT template <typename T>
struct div_result
{
    T quotient;
    T remainder;
};

BOOST_INT256_EXPORT template <typename T>
BOOST_INT256_HOST_DEVICE constexpr bool operator==(const div_result<T>& lhs, const div_result<T>& rhs) noexcept
{
    return lhs.quotient == rhs.quotient && lhs.remainder == rhs.remainder;
}

BOOST_INT256_EXPORT template <typename T>
BOOST_INT256_HOST_DEVICE constexpr bool operator!=(const div_result<T>& lhs, const div_result<T>& rhs) noexcept
{
    return !(lhs == rhs);
}

#ifdef BOOST_INT256_HAS_SPACESHIP_OPERATOR

BOOST_INT256_EXPORT template <typename T>
BOOST_INT256_HOST_DEVICE constexpr std::strong_ordering operator<=>(const div_result<T>& lhs, const div_result<T>& rhs) noexcept
{
    const auto quotient_order {lhs.quotient <=> rhs.quotient};
    return quotient_order != std::strong_ordering::equal ? quotient_order : lhs.remainder <=> rhs.remainder;
}

#endif // BOOST_INT256_HAS_SPACESHIP_OPERATOR

namespace detail {

// An unsigned quotient is never rounded down, so the only offsets are 0 and 1. The remainder
// of an incremented quotient is negative, and is returned reduced modulo 2^256.
BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> offset_quotient(const u256div_t& truncated, const uint256& y, const bool increment) noexcept
{
    return div_result<uint256>{increment ? truncated.quot + 1U : truncated.quot,
                               increment ? truncated.rem - y : truncated.rem};
}

// Round-to-nearest comparison shared by the ties functions: the truncated quotient grows in
// magnitude when the remainder is more than half the divisor. truncate_ties selects the strict
// form, which both breaks an exact tie towards zero and recovers the bit that y / 2 drops
// when y is odd.
BOOST_INT256_HOST_DEVICE constexpr bool nearest_increment(const uint256& abs_rem, const uint256& abs_half_y, const bool truncate_ties) noexcept
{
    return truncate_ties ? abs_rem > abs_half_y : abs_rem >= abs_half_y;
}

// An odd divisor cannot produce an exact tie, so every ties function truncates on it
BOOST_INT256_HOST_DEVICE constexpr bool is_odd(const uint256& x) noexcept
{
    return (x.words[0] & UINT64_C(1)) != UINT64_C(0);
}

// -1 when the exact quotient of x / y is negative, and 1 otherwise
BOOST_INT256_HOST_DEVICE constexpr int quotient_sign(const int256& x, const int256& y) noexcept
{
    return (x.signed_high() < 0) != (y.signed_high() < 0) ? -1 : 1;
}

// Applies the quotient offset d (-1, 0, or 1) to a truncated division result, and
// returns the remainder matching the adjusted quotient. The remainder is evaluated in
// unsigned arithmetic so that the d * y term cannot overflow when y is min()
BOOST_INT256_HOST_DEVICE constexpr div_result<int256> offset_quotient(const i256div_t& truncated, const int256& y, const int d) noexcept
{
    const auto unsigned_rem {to_unsigned_bits(truncated.rem)};
    const auto unsigned_y {to_unsigned_bits(y)};

    uint256 rem {unsigned_rem};

    if (d > 0)
    {
        rem = unsigned_rem - unsigned_y;
    }
    else if (d < 0)
    {
        rem = unsigned_rem + unsigned_y;
    }

    return div_result<int256>{truncated.quot + d, to_signed_bits(rem)};
}

// Magnitude of the remainder of a truncated signed division. The magnitude is always
// less than abs(y), so it is representable for every valid divisor (it can never itself
// be min(), whose magnitude equals abs(y) only when y is min() itself, and even then
// |rem| < |y|)
BOOST_INT256_HOST_DEVICE constexpr uint256 abs_remainder(const i256div_t& truncated) noexcept
{
    return to_unsigned_bits(abs(truncated.rem));
}

// floor(abs(y) / 2), exact for every y including min()
BOOST_INT256_HOST_DEVICE constexpr uint256 abs_half_divisor(const int256& y) noexcept
{
    return to_unsigned_bits(abs(y)) >> 1U;
}

// An odd divisor cannot produce an exact tie, so every ties function truncates on it.
// Two's complement negation preserves bit 0, so this reads the correct parity of y's
// magnitude directly from its own bit pattern, negative or not
BOOST_INT256_HOST_DEVICE constexpr bool is_odd(const int256& x) noexcept
{
    return (x.words[0] & UINT64_C(1)) != UINT64_C(0);
}

} // namespace detail

// Rounds towards zero, which is what operator/ already does
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_to_zero(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<uint256>{truncated.quot, truncated.rem};
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_to_zero(const uint256& x, const uint256& y) noexcept
{
    return x / y;
}

// Rounds away from zero, so the quotient grows unless the division is exact
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_away_zero(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem != 0U);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_away_zero(const uint256& x, const uint256& y) noexcept
{
    return div_rem_away_zero(x, y).quotient;
}

// Rounds towards positive infinity, which for an unsigned quotient is away from zero
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_to_pos_inf(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem != 0U);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_to_pos_inf(const uint256& x, const uint256& y) noexcept
{
    return div_rem_to_pos_inf(x, y).quotient;
}

// Rounds towards negative infinity, which for an unsigned quotient is truncation
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_to_neg_inf(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<uint256>{truncated.quot, truncated.rem};
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_to_neg_inf(const uint256& x, const uint256& y) noexcept
{
    return x / y;
}

// Euclidean division, whose remainder is always in [0, y). An unsigned truncated
// remainder is already non-negative, so nothing needs fixing.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_euclid(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<uint256>{truncated.quot, truncated.rem};
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_euclid(const uint256& x, const uint256& y) noexcept
{
    return x / y;
}

// Rounds to nearest, breaking an exact tie towards zero
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_ties_to_zero(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, true));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_ties_to_zero(const uint256& x, const uint256& y) noexcept
{
    return div_rem_ties_to_zero(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie away from zero
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_ties_away_zero(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y)));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_ties_away_zero(const uint256& x, const uint256& y) noexcept
{
    return div_rem_ties_away_zero(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards positive infinity. An unsigned
// quotient is positive, so a tie always grows it.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_ties_to_pos_inf(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y)));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_ties_to_pos_inf(const uint256& x, const uint256& y) noexcept
{
    return div_rem_ties_to_pos_inf(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards negative infinity, so an unsigned
// tie always truncates.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_ties_to_neg_inf(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, detail::nearest_increment(truncated.rem, y >> 1U, true));
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_ties_to_neg_inf(const uint256& x, const uint256& y) noexcept
{
    return div_rem_ties_to_neg_inf(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie to the odd quotient, so a tie only grows the
// quotient when truncation would have produced an even one
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_ties_to_odd(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y) || detail::is_odd(truncated.quot))};
    return detail::offset_quotient(truncated, y, increment);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_ties_to_odd(const uint256& x, const uint256& y) noexcept
{
    return div_rem_ties_to_odd(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie to the even quotient, so a tie only grows the
// quotient when truncation would have produced an odd one
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<uint256> div_rem_ties_to_even(const uint256& x, const uint256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(truncated.rem, y >> 1U, detail::is_odd(y) || !detail::is_odd(truncated.quot))};
    return detail::offset_quotient(truncated, y, increment);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 div_ties_to_even(const uint256& x, const uint256& y) noexcept
{
    return div_rem_ties_to_even(x, y).quotient;
}

// The Euclidean remainder, which is always in [0, y)
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr uint256 rem_euclid(const uint256& x, const uint256& y) noexcept
{
    return x % y;
}

//=====================================
// Signed P3724 division, built on div(const int256&, const int256&) (cstdlib.hpp)
//=====================================

// Rounds towards zero, which is what operator/ already does
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_to_zero(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    return div_result<int256>{truncated.quot, truncated.rem};
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_to_zero(const int256& x, const int256& y) noexcept
{
    return x / y;
}

// Rounds away from zero, so the quotient grows in magnitude unless the division is exact
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_away_zero(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem != 0 ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_away_zero(const int256& x, const int256& y) noexcept
{
    return div_rem_away_zero(x, y).quotient;
}

// Rounds towards positive infinity. A tie only grows the quotient when the exact
// quotient is positive: a negative quotient with a remainder is already at its
// positive-infinity-ward candidate after truncation.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_to_pos_inf(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto adjust {truncated.rem != 0 && detail::quotient_sign(x, y) > 0};
    return detail::offset_quotient(truncated, y, adjust ? 1 : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_to_pos_inf(const int256& x, const int256& y) noexcept
{
    return div_rem_to_pos_inf(x, y).quotient;
}

// Rounds towards negative infinity, the mirror image of to_pos_inf
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_to_neg_inf(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto adjust {truncated.rem != 0 && detail::quotient_sign(x, y) < 0};
    return detail::offset_quotient(truncated, y, adjust ? -1 : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_to_neg_inf(const int256& x, const int256& y) noexcept
{
    return div_rem_to_neg_inf(x, y).quotient;
}

// Euclidean division, whose remainder is always in [0, abs(y)). Only a negative
// remainder needs fixing (x < 0 and inexact), and growing the quotient's magnitude by
// one in the direction away from zero makes the remainder non-negative
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_euclid(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    return detail::offset_quotient(truncated, y, truncated.rem.signed_high() < 0 ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_euclid(const int256& x, const int256& y) noexcept
{
    return div_rem_euclid(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards zero
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_ties_to_zero(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), true)};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_ties_to_zero(const int256& x, const int256& y) noexcept
{
    return div_rem_ties_to_zero(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie away from zero
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_ties_away_zero(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), detail::is_odd(y))};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_ties_away_zero(const int256& x, const int256& y) noexcept
{
    return div_rem_ties_away_zero(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards positive infinity. A tie only grows
// the quotient's magnitude when the exact quotient is positive.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_ties_to_pos_inf(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto sign {detail::quotient_sign(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), detail::is_odd(y) || sign < 0)};
    return detail::offset_quotient(truncated, y, increment ? sign : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_ties_to_pos_inf(const int256& x, const int256& y) noexcept
{
    return div_rem_ties_to_pos_inf(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie towards negative infinity. A tie only grows
// the quotient's magnitude when the exact quotient is negative.
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_ties_to_neg_inf(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto sign {detail::quotient_sign(x, y)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), detail::is_odd(y) || sign > 0)};
    return detail::offset_quotient(truncated, y, increment ? sign : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_ties_to_neg_inf(const int256& x, const int256& y) noexcept
{
    return div_rem_ties_to_neg_inf(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie to the odd quotient, so a tie only grows the
// magnitude when truncation would have produced an even quotient
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_ties_to_odd(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto truncate_ties {detail::is_odd(y) || detail::is_odd(truncated.quot)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), truncate_ties)};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_ties_to_odd(const int256& x, const int256& y) noexcept
{
    return div_rem_ties_to_odd(x, y).quotient;
}

// Rounds to nearest, breaking an exact tie to the even quotient, so a tie only grows the
// magnitude when truncation would have produced an odd quotient
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr div_result<int256> div_rem_ties_to_even(const int256& x, const int256& y) noexcept
{
    const auto truncated {div(x, y)};
    const auto truncate_ties {detail::is_odd(y) || !detail::is_odd(truncated.quot)};
    const auto increment {detail::nearest_increment(detail::abs_remainder(truncated), detail::abs_half_divisor(y), truncate_ties)};
    return detail::offset_quotient(truncated, y, increment ? detail::quotient_sign(x, y) : 0);
}

BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 div_ties_to_even(const int256& x, const int256& y) noexcept
{
    return div_rem_ties_to_even(x, y).quotient;
}

// The Euclidean remainder, which is always in [0, abs(y)). Only a negative remainder
// needs fixing, and abs(y) is added in unsigned arithmetic so that min() is handled
BOOST_INT256_EXPORT BOOST_INT256_HOST_DEVICE constexpr int256 rem_euclid(const int256& x, const int256& y) noexcept
{
    const auto rem {x % y};

    if (rem.signed_high() < 0)
    {
        return detail::to_signed_bits(detail::to_unsigned_bits(rem) + detail::to_unsigned_bits(abs(y)));
    }

    return rem;
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_NUMERIC_HPP
// ===== END boost/int256/numeric.hpp =====
// ===== BEGIN boost/int256/format.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_FORMAT_HPP
#define BOOST_INT256_FORMAT_HPP

// The feature-test macros below are only visible once <version> has been seen.
// The module build gets them from the global module fragment instead.
#ifndef BOOST_INT256_BUILD_MODULE
#  if __has_include(<version>)
#    include <version>
#  endif
#endif

#if __has_include(<format>) && defined(__cpp_lib_format) && __cpp_lib_format >= 201907L

// [amalgamate] skipped duplicate include of boost/int256/detail/mini_to_chars.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/config.hpp
// [amalgamate] skipped duplicate include of boost/int256/int256.hpp

#ifndef BOOST_INT256_BUILD_MODULE
#include <string>
#include <format>
#include <tuple>
#include <type_traits>
#endif

#define BOOST_INT256_HAS_FORMAT

#if defined(__cpp_lib_constexpr_format) && __cpp_lib_constexpr_format >= 202511L
#  define BOOST_INT256_HAS_CONSTEXPR_FORMAT
#  define BOOST_INT256_CONSTEXPR_FORMAT constexpr
#else
#  define BOOST_INT256_CONSTEXPR_FORMAT
#endif

namespace boost::int256::detail {

enum class sign_option
{
    plus,
    negative,
    space
};

enum class alignment
{
    none,
    left,   // <
    right,  // >
    center  // ^
};

template <typename ParseContext>
constexpr auto parse_impl(ParseContext& ctx)
{
    auto it {ctx.begin()};
    int base {10};
    bool is_upper {false};
    int padding_digits {0};
    auto sign {sign_option::negative};
    bool prefix {false};
    bool zero_pad {false};
    char fill_char {' '};
    auto align {alignment::none};

    // Parse fill and alignment: [[fill]align]
    // Alignment characters are: < (left), > (right), ^ (center)
    if (it != ctx.end())
    {
        // Check if we have [fill]align (fill char followed by alignment)
        auto next {it};
        ++next;
        if (next != ctx.end() && (*next == '<' || *next == '>' || *next == '^'))
        {
            fill_char = *it;
            it = next;
            switch (*it)
            {
                case '<':
                    align = alignment::left;
                    break;
                case '>':
                    align = alignment::right;
                    break;
                case '^':
                    align = alignment::center;
                    break;
                default:                        // LCOV_EXCL_LINE
                    BOOST_INT256_UNREACHABLE;   // LCOV_EXCL_LINE
            }
            ++it;
        }
        // Check if we just have align (no fill char)
        else if (*it == '<' || *it == '>' || *it == '^')
        {
            switch (*it)
            {
                case '<':
                    align = alignment::left;
                    break;
                case '>':
                    align = alignment::right;
                    break;
                case '^':
                    align = alignment::center;
                    break;
                default:                        // LCOV_EXCL_LINE
                    BOOST_INT256_UNREACHABLE;   // LCOV_EXCL_LINE
            }
            ++it;
        }
    }

    // Handle sign or space
    if (it != ctx.end())
    {
        switch (*it)
        {
            case ' ':
                sign = sign_option::space;
                ++it;
                break;
            case '+':
                sign = sign_option::plus;
                ++it;
                break;
            case '-':
                sign = sign_option::negative;
                ++it;
                break;
            default:
                break;
        }
    }

    // Alternate form option
    if (it != ctx.end() && *it == '#')
    {
        prefix = true;
        ++it;
    }

    // Zero-pad flag (std::format places '0' before the width)
    if (it != ctx.end() && *it == '0')
    {
        zero_pad = true;
        ++it;
    }

    // Parse the width
    while (it != ctx.end() && *it >= '0' && *it <= '9')
    {
        padding_digits = padding_digits * 10 + (*it - '0');
        ++it;
    }

    // Integer presentation
    if (it != ctx.end() && *it != '}')
    {
        switch (*it++)
        {
            case 'b':
                base = 2;
                break;
            case 'B':
                base = 2;
                is_upper = true;
                break;

            case 'o':
                base = 8;
                break;

            case 'd':
                base = 10;
                break;

            case 'x':
                base = 16;
                break;
            case 'X':
                base = 16;
                is_upper = true;
                break;
            default:                                                                                // LCOV_EXCL_LINE
                BOOST_INT256_THROW_EXCEPTION(std::format_error("Unsupported format specifier"));    // LCOV_EXCL_LINE
        }
    }

    // Verify we're at the closing brace
    if (it != ctx.end() && *it != '}')
    {
        BOOST_INT256_THROW_EXCEPTION(std::format_error("Expected '}' in format string")); // LCOV_EXCL_LINE
    }

    return std::make_tuple(base, padding_digits, sign, is_upper, prefix, zero_pad, fill_char, align, it);
}

template <typename T>
struct is_library_type_impl
{
    static constexpr bool value {std::is_same_v<T, boost::int256::uint256> || std::is_same_v<T, boost::int256::int256>};
};

template <typename T>
BOOST_INT256_INLINE_CONSTEXPR bool is_library_type_v = is_library_type_impl<T>::value;

template <typename T>
concept is_library_type = is_library_type_v<T>;

} // namespace boost::int256::detail

namespace std {

template <boost::int256::detail::is_library_type T>
struct formatter<T>
{
    int base;
    int padding_digits;
    boost::int256::detail::sign_option sign;
    bool is_upper;
    bool prefix;
    bool zero_pad;
    char fill_char;
    boost::int256::detail::alignment align;

    constexpr formatter() : base {10},
                            padding_digits {0},
                            sign {boost::int256::detail::sign_option::negative},
                            is_upper {false},
                            prefix {false},
                            zero_pad {false},
                            fill_char {' '},
                            align {boost::int256::detail::alignment::none}
    {}

    constexpr auto parse(format_parse_context& ctx)
    {
        const auto res {boost::int256::detail::parse_impl(ctx)};

        base = std::get<0>(res);
        padding_digits = std::get<1>(res);
        sign = std::get<2>(res);
        is_upper = std::get<3>(res);
        prefix = std::get<4>(res);
        zero_pad = std::get<5>(res);
        fill_char = std::get<6>(res);
        align = std::get<7>(res);

        return std::get<8>(res);
    }

    template <typename FormatContext>
    BOOST_INT256_CONSTEXPR_FORMAT auto format(T v, FormatContext& ctx) const
    {
        char buffer[boost::int256::detail::mini_to_chars_buffer_size] {};

        // The sign is managed by this function, not by mini_to_chars, so the magnitude
        // is what gets formatted: abs() is exact for min() (its magnitude is 2^255,
        // which to_unsigned_bits reports correctly), so there is no special case needed
        bool isneg {false};
        boost::int256::uint256 abs_v {};

        if constexpr (std::is_same_v<T, boost::int256::int256>)
        {
            isneg = v.signed_high() < 0;
            abs_v = boost::int256::detail::to_unsigned_bits(boost::int256::abs(v));
        }
        else
        {
            abs_v = v;
        }

        const auto end {boost::int256::detail::mini_to_chars(buffer, abs_v, base, is_upper)};
        std::string s {end, buffer + sizeof(buffer)};

        // std::format prints {:#o} of zero as "0", not "00": the octal prefix is the
        // leading digit itself, so it is only added for a nonzero value. The 0x and 0b
        // prefixes are printed for zero.
        const bool add_prefix {prefix && !(base == 8 && abs_v == 0U)};

        // Calculate prefix length that will be added later
        std::size_t prefix_len {0};
        if (add_prefix)
        {
            switch (base)
            {
                case 2:
                case 16:
                    prefix_len = 2;  // "0b", "0B", "0x", or "0X"
                    break;
                case 8:
                    prefix_len = 1;  // "0"
                    break;
                default:
                    break;
            }
        }

        // Calculate sign length that will be added later. For uint256 only an explicit
        // + or space ever produces one; for a negative int256 there is always one.
        std::size_t sign_len {0};
        if (sign == boost::int256::detail::sign_option::plus || sign == boost::int256::detail::sign_option::space || isneg)
        {
            sign_len = 1;
        }

        // Zero-padding applies only with the '0' flag and no explicit alignment.
        // Account for prefix and sign in the padding calculation.
        if (zero_pad && align == boost::int256::detail::alignment::none && padding_digits > 0)
        {
            auto target_digit_width {static_cast<std::size_t>(padding_digits)};
            if (target_digit_width > prefix_len + sign_len)
            {
                target_digit_width -= prefix_len + sign_len;
            }
            else
            {
                target_digit_width = 0;
            }

            if (s.size() - 1u < target_digit_width)
            {
                s.insert(s.begin(), target_digit_width - s.size() + 1u, '0');
            }
        }

        if (add_prefix)
        {
            switch (base)
            {
                case 2:
                    if (is_upper)
                    {
                        s.insert(s.begin(), 'B');
                    }
                    else
                    {
                        s.insert(s.begin(), 'b');
                    }
                    s.insert(s.begin(), '0');
                    break;
                case 8:
                    s.insert(s.begin(), '0');
                    break;
                case 16:
                    if (is_upper)
                    {
                        s.insert(s.begin(), 'X');
                    }
                    else
                    {
                        s.insert(s.begin(), 'x');
                    }
                    s.insert(s.begin(), '0');
                    break;
                default:
                    // Nothing to do
                    break;
            }
        }

        // Insert our sign. A negative int256 always carries one regardless of the sign
        // option, and it is never doubled up with the + or space that option would
        // otherwise add for a non-negative value
        switch (sign)
        {
            case boost::int256::detail::sign_option::plus:
                if (isneg)
                {
                    s.insert(s.begin(), '-');
                }
                else
                {
                    s.insert(s.begin(), '+');
                }
                break;
            case boost::int256::detail::sign_option::space:
                if (isneg)
                {
                    s.insert(s.begin(), '-');
                }
                else
                {
                    s.insert(s.begin(), ' ');
                }
                break;
            case boost::int256::detail::sign_option::negative:
                if (isneg)
                {
                    s.insert(s.begin(), '-');
                }
                break;
            default:                        // LCOV_EXCL_LINE
                BOOST_INT256_UNREACHABLE;   // LCOV_EXCL_LINE
        }

        s.erase(0, s.find_first_not_of('\0'));
        s.erase(s.find_last_not_of('\0') + 1);

        // Apply alignment. An explicit alignment uses fill_char; with no explicit
        // alignment and no zero-padding, integer types default to right alignment
        // with the fill character (matching std::format).
        if (s.size() < static_cast<std::size_t>(padding_digits) &&
            (align != boost::int256::detail::alignment::none || !zero_pad))
        {
            auto fill_count {static_cast<std::size_t>(padding_digits) - s.size()};
            const auto effective_align {(align == boost::int256::detail::alignment::none)
                                             ? boost::int256::detail::alignment::right
                                             : align};
            switch (effective_align)
            {
                case boost::int256::detail::alignment::left:
                    s.append(fill_count, fill_char);
                    break;
                case boost::int256::detail::alignment::right:
                    s.insert(s.begin(), fill_count, fill_char);
                    break;
                case boost::int256::detail::alignment::center:
                {
                    auto left_fill {fill_count / 2};
                    auto right_fill {fill_count - left_fill};
                    s.insert(s.begin(), left_fill, fill_char);
                    s.append(right_fill, fill_char);
                    break;
                }
                case boost::int256::detail::alignment::none:     // LCOV_EXCL_LINE
                default:                        // LCOV_EXCL_LINE
                    break;                      // LCOV_EXCL_LINE
            }
        }

        return std::format_to(ctx.out(), "{}", s);
    }
};

} // namespace std

#endif // Has format headers

#endif // BOOST_INT256_FORMAT_HPP
// ===== END boost/int256/format.hpp =====
// ===== BEGIN boost/int256/limits.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_LIMITS_HPP
#define BOOST_INT256_LIMITS_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp

#endif // BOOST_INT256_LIMITS_HPP
// ===== END boost/int256/limits.hpp =====
// ===== BEGIN boost/int256/climits.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_CLIMITS_HPP
#define BOOST_INT256_CLIMITS_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <climits>
#include <cstdint>

#endif

#define BOOST_INT256_UINT256_MAX boost::int256::uint256{UINT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX}
#define BOOST_INT256_INT256_MAX  boost::int256::int256{INT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX}
#define BOOST_INT256_INT256_MIN  boost::int256::int256{INT64_MIN, UINT64_C(0), UINT64_C(0), UINT64_C(0)}

#endif // BOOST_INT256_CLIMITS_HPP
// ===== END boost/int256/climits.hpp =====
// [amalgamate] skipped duplicate include of boost/int256/cstdlib.hpp
// ===== BEGIN boost/int256/string.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_STRING_HPP
#define BOOST_INT256_STRING_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp
// [amalgamate] skipped duplicate include of boost/int256/detail/mini_to_chars.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <string>
#include <type_traits>

#endif

namespace boost {
namespace int256 {

BOOST_INT256_EXPORT template <typename T>
auto to_string(const T& value) -> std::enable_if_t<std::is_same<T, uint256>::value || std::is_same<T, int256>::value, std::string>
{
    char buffer[detail::mini_to_chars_buffer_size] {};
    const auto last {detail::mini_to_chars(buffer, value, 10, false)};
    return std::string{last, buffer + sizeof(buffer) - 1};
}

BOOST_INT256_EXPORT template <typename T>
auto to_wstring(const T& value) -> std::enable_if_t<std::is_same<T, uint256>::value || std::is_same<T, int256>::value, std::wstring>
{
    char buffer[detail::mini_to_chars_buffer_size] {};
    const auto last {detail::mini_to_chars(buffer, value, 10, false)};
    return std::wstring{last, buffer + sizeof(buffer) - 1};
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_STRING_HPP
// ===== END boost/int256/string.hpp =====
// [amalgamate] skipped duplicate include of boost/int256/utilities.hpp
// ===== BEGIN boost/int256/hash.hpp =====
// Copyright 2026 Matt Borland
// Distributed under the Boost Software License, Version 1.0.
// https://www.boost.org/LICENSE_1_0.txt

#ifndef BOOST_INT256_HASH_HPP
#define BOOST_INT256_HASH_HPP

// [amalgamate] skipped duplicate include of boost/int256/int256.hpp

#ifndef BOOST_INT256_BUILD_MODULE

#include <cstddef>
#include <cstdint>
#include <functional>

#endif

namespace boost {
namespace int256 {
namespace detail {

// The cast is only useless for 64-bit platforms
// Without we get an implicit conversion warning which is arguably worse
#if defined(__GNUC__) && !defined(__clang__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wuseless-cast"
#endif

// splitmix64 finalizer: mixes all 64 input bits into the result before any narrowing to size_t.
// This is required for correctness on platforms where size_t is 32 bits
inline std::size_t hash_finalize_64(std::uint64_t v) noexcept
{
    v ^= v >> 30;
    v *= UINT64_C(0xbf58476d1ce4e5b9);
    v ^= v >> 27;
    v *= UINT64_C(0x94d049bb133111eb);
    v ^= v >> 31;
    return static_cast<std::size_t>(v);
}

#if defined(__GNUC__) && !defined(__clang__)
#  pragma GCC diagnostic pop
#endif

// boost::hash_combine style mixing of one finalized word into the running seed
inline std::size_t hash_combine_64(const std::size_t seed, const std::uint64_t word) noexcept
{
    constexpr std::size_t golden_ratio {0x9e3779b9U};
    const std::size_t word_hash {hash_finalize_64(word)};
    return seed ^ (word_hash + golden_ratio + (seed << 6) + (seed >> 2));
}

} // namespace detail
} // namespace int256
} // namespace boost

namespace std {

template <>
struct hash<boost::int256::uint256>
{
    auto operator()(const boost::int256::uint256& v) const noexcept -> std::size_t
    {
        std::size_t seed {boost::int256::detail::hash_finalize_64(v.words[0])};
        seed = boost::int256::detail::hash_combine_64(seed, v.words[1]);
        seed = boost::int256::detail::hash_combine_64(seed, v.words[2]);
        seed = boost::int256::detail::hash_combine_64(seed, v.words[3]);
        return seed;
    }
};

// Same algorithm as uint256, run on int256's own words directly: the hash is of the
// two's complement bit pattern, not a magnitude, so hash(v) != hash(-v) in general
template <>
struct hash<boost::int256::int256>
{
    auto operator()(const boost::int256::int256& v) const noexcept -> std::size_t
    {
        std::size_t seed {boost::int256::detail::hash_finalize_64(v.words[0])};
        seed = boost::int256::detail::hash_combine_64(seed, v.words[1]);
        seed = boost::int256::detail::hash_combine_64(seed, v.words[2]);
        seed = boost::int256::detail::hash_combine_64(seed, v.words[3]);
        return seed;
    }
};

} // namespace std

namespace boost {
namespace int256 {

BOOST_INT256_EXPORT inline std::size_t hash_value(const uint256& v) noexcept
{
    return std::hash<uint256>{}(v);
}

BOOST_INT256_EXPORT inline std::size_t hash_value(const int256& v) noexcept
{
    return std::hash<int256>{}(v);
}

} // namespace int256
} // namespace boost

#endif // BOOST_INT256_HASH_HPP
// ===== END boost/int256/hash.hpp =====

// Opt-in integrations, deliberately not included here:
//   <boost/int256/charconv.hpp>   requires Boost.Charconv
//   <boost/int256/fmt_format.hpp> requires {fmt}
//   <boost/int256/random.hpp>     requires Boost.Random

#endif // BOOST_INT256_HPP
// ===== END boost/int256.hpp =====
