// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// This file is inspired by the Embedded Template Library (ETL)'s bit.h and binary.h,
// but it has been re-implemented with custom logic for WardenSTL.
//
// Licensed under the MIT License. See LICENSE file for full details.


#ifndef __WSTL_BIT_HPP__
#define __WSTL_BIT_HPP__

#include "private/Platform.hpp"
#include "private/MemoryWrappers.hpp"
#include "Byte.hpp"
#include "Array.hpp"
#include "Limits.hpp"

#ifndef __WSTL_ENDIAN_NATIVE__
    #ifdef __BYTE_ORDER__
        #ifdef __ORDER_LITTLE_ENDIAN__
            #define __WSTL_LITTLE_ENDIAN__ __ORDER_LITTLE_ENDIAN__
            #define __WSTL_BIG_ENDIAN__ __ORDER_BIG_ENDIAN__
            #define __WSTL_NATIVE_ENDIAN__ __BYTE_ORDER__
        #elif defined(__LITTLE_ENDIAN__)
            #define __WSTL_LITTLE_ENDIAN__ __LITTLE_ENDIAN__
            #define __WSTL_BIG_ENDIAN__ __BIG_ENDIAN__
            #define __WSTL_NATIVE_ENDIAN__ __BYTE_ORDER__
        #endif
    #elif defined(__WSTL_MSVC__)
        #define __WSTL_LITTLE_ENDIAN__ 0
        #define __WSTL_BIG_ENDIAN__ 1
        #define __WSTL_NATIVE_ENDIAN__ __WSTL_LITTLE_ENDIAN__
    #else
        #error Unable to determine native endianness. Define __WSTL_NATIVE_ENDIAN__ as 0 for 'little endian' or 1 for 'big endian'.
    #endif
#else
    #define __WSTL_LITTLE_ENDIAN__ 0
    #define __WSTL_BIG_ENDIAN__ 1
#endif


// Defines introduced

/// @def __WSTL_BIT_USE_BUILTINS__
/// @brief If defined, compiler built-in functions will be used for certain bit operations where available
/// @details This greatly improves runtime performance but at the cost of constexpr-ness
/// @ingroup binary
#ifdef __DOXYGEN__
    #define __WSTL_BIT_USE_BUILTINS__ 
#endif

namespace wstl {
    /// @brief Enum class representing the endianness of the system
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/types/endian
    struct Endian {
        enum Type {
            LITTLE = __WSTL_LITTLE_ENDIAN__,
            BIG = __WSTL_BIG_ENDIAN__,
            NATIVE = __WSTL_NATIVE_ENDIAN__
        };
    };

    // Bit cast

    /// @brief Reinterprets the bits of one type as another type
    /// @tparam To Type to reinterpret the bits as
    /// @tparam From Type to reinterpret the bits from
    /// @param source The source value to reinterpret
    /// @return The value of type `To` that has the same bit representation as `source`
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/bit_cast
    template<typename To, typename From>
    __WSTL_NODISCARD__
    typename EnableIf<!IsIntegral<To>::Value && !IsIntegral<From>::Value && sizeof(To) == sizeof(From) && IsTriviallyCopyable<From>::Value && IsTriviallyCopyable<To>::Value, To>::Type
    BitCast(const From& source) __WSTL_NOEXCEPT__ {
        To destination;
        memory::Copy(&destination, &source, sizeof(To));
        return destination;
    }

    /// @brief Reinterprets the bits of one type as another type
    /// @tparam To Type to reinterpret the bits as
    /// @tparam From Type to reinterpret the bits from
    /// @param source The source value to reinterpret
    /// @return The value of type `To` that has the same bit representation as `source`
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/bit_cast
    template<typename To, typename From>
    __WSTL_NODISCARD__
    typename EnableIf<IsIntegral<To>::Value && IsIntegral<From>::Value && sizeof(To) == sizeof(From) && IsTriviallyCopyable<From>::Value && IsTriviallyCopyable<To>::Value, To>::Type
    BitCast(const From& source) __WSTL_NOEXCEPT__ {
        return static_cast<To>(source);
    }

    // Byte swap

    // 1-byte

    /// @brief Swaps the byte order of an integral value - for 1-byte types, no-op
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to swap
    /// @return The value with its byte order swapped
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/byteswap
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, T>::Type ByteSwap(T value) {
        return value;
    }

    // 1-byte, compile-time

    namespace __private {
        template<typename T, T N, size_t TSize = sizeof(T)>
        struct __ByteSwap;

        template<typename T, T N>
        struct __ByteSwap<T, N, 1> {
            static const __WSTL_CONSTEXPR__ T Value = N;
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ByteSwap<T, N, 1>::Value;
    }

    // 2-byte

    /// @brief Swaps the byte order of an integral value - for 2-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to swap
    /// @return The value with its byte order swapped
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/byteswap
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, T>::Type ByteSwap(T value) {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return __builtin_bswap16(value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return _byteswap_ushort(value);
        #else
        return static_cast<T>((value << 8) | (value >> 8));
        #endif
    }

    // 2-byte, compile-time

    namespace __private {
        template<typename T, T N>
        struct __ByteSwap<T, N, 2> {
            static const __WSTL_CONSTEXPR__ T Value = static_cast<T>((N << 8) | (N >> 8));
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ByteSwap<T, N, 2>::Value;
    }

    // 4-byte

    /// @brief Swaps the byte order of an integral value - for 4-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to swap
    /// @return The value with its byte order swapped
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/byteswap
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, T>::Type ByteSwap(T value) {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return __builtin_bswap32(value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return _byteswap_ulong(value);
        #else
        value = (value >> 24) | ((value >> 8) & 0x0000FF00UL) | ((value << 8) & 0x00FF0000) | (value << 24);
        return value;
        #endif
    }

    // 4-byte, compile-time

    namespace __private {
        template<typename T, T N>
        struct __ByteSwap<T, N, 4> {
            static const __WSTL_CONSTEXPR__ T Value = (N >> 24) | ((N >> 8) & 0x0000FF00UL) | 
                ((N << 8) & 0x00FF0000) | (N << 24);
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ByteSwap<T, N, 4>::Value;
    }

    // 8-byte

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Swaps the byte order of an integral value - for 8-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to swap
    /// @return The value with its byte order swapped
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/byteswap
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, T>::Type ByteSwap(T value) {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return __builtin_bswap64(value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return _byteswap_uint64(value);
        #else
        value = ((value & 0xFF00FF00FF00FF00ULL) >> 8) | ((value & 0x00FF00FF00FF00FFULL) << 8);
        value = ((value & 0xFFFF0000FFFF0000ULL) >> 16) | ((value & 0x0000FFFF0000FFFFULL) << 16);
        return static_cast<T>((value >> 32) | (value << 32));
        #endif
    }

    // 8-byte, compile-time

    namespace __private {
        template<typename T, T N>
        struct __ByteSwap<T, N, 8> {
        private:
            static const __WSTL_CONSTEXPR__ T Value1 = ((N & 0xFF00FF00FF00FF00ULL) >> 8) | ((N & 0x00FF00FF00FF00FFULL) << 8);
            static const __WSTL_CONSTEXPR__ T Value2 = ((Value1 & 0xFFFF0000FFFF0000ULL) >> 16) | ((Value1 & 0x0000FFFF0000FFFFULL) << 16);
        
        public:
            static const __WSTL_CONSTEXPR__ T Value = (Value2 >> 32) | (Value2 << 32);
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ByteSwap<T, N, 8>::Value;
    }
    #endif

    namespace compile {
        /// @brief Compile-time byte swap for integral values
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to swap
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct ByteSwap : IntegralConstant<T, __private::__ByteSwap<T, N>::Value> {};
    }

    // To endian

    namespace __private {
        template<typename T, bool Swap>
        struct __EndianSwap;

        template<typename T>
        struct __EndianSwap<T, true> {
            static __WSTL_CONSTEXPR14__ T Swap(T value) {
                return ByteSwap(value);
            }
        };

        template<typename T>
        struct __EndianSwap<T, false> {
            static __WSTL_CONSTEXPR14__ T Swap(T value) {
                return value;
            }
        };
    }

    /// @brief Converts an unsigned integral value from native endianness to the specified target endianness
    /// @tparam Target The target endianness (Endian::LITTLE or Endian::BIG)
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to convert
    /// @return The value converted to the specified target endianness
    /// @ingroup binary
    template<Endian::Type Target, typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<(IsIntegral<T>::Value && IsUnsigned<T>::Value &&
    (Target == Endian::LITTLE || Target == Endian::BIG)), T>::Type ToEndian(T value) {
        return __private::__EndianSwap<T, (Endian::NATIVE != Target)>::Swap(value);
    }

    // From endian

    /// @brief Converts an unsigned integral value from the specified source endianness to native endianness
    /// @tparam Source The source endianness (Endian::LITTLE or Endian::BIG)
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to convert
    /// @return The value converted to native endianness
    /// @ingroup binary
    template<Endian::Type Source, typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<(IsIntegral<T>::Value && IsUnsigned<T>::Value &&
    (Source == Endian::LITTLE || Source == Endian::BIG)), T>::Type FromEndian(T value) {
        return __private::__EndianSwap<T, (Endian::NATIVE != Source)>::Swap(value);
    }

    // Has single bit 

    /// @brief Checks if a value has only a single bit set (i.e., is a power of two)
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to check
    /// @return `true` if the value has only a single bit set, `false` otherwise
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/has_single_bit
    template<typename T>
    __WSTL_CONSTEXPR__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value, bool>::Type HasSingleBit(T value) __WSTL_NOEXCEPT__ {
        return value != 0 && (value & (value - 1)) == 0;
    }

    namespace compile {
        /// @brief Compile-time check if a value has only a single bit set (i.e., is a power of two)
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to check
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct HasSingleBit : BoolConstant<(N != 0 && (N & (N - 1)) == 0)> {};
    }

    // Count left zero

    // 1-byte

    /// @brief Counts the number of leading zero bits in an unsigned integral value - for 1-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading zeros in
    /// @return The number of leading zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, uint_least8_t>::Type CountLeftZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return (value != 0) ? (uint_least8_t) (__builtin_clz((unsigned int) value) - 24) : 8;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanReverse(&index, (unsigned long) value) ? (uint_least8_t) (7 - index) : 8;
        #else
        if(value == 0) return 8;

        uint_least8_t count = 0;

        if((value & 0xF0U) == 0) { 
            count += 4; 
            value = static_cast<T>(value << 4);
        }

        if((value & 0xC0U) == 0) { 
            count += 2; 
            value = static_cast<T>(value << 2); 
        }

        if((value & 0x80U) == 0) count += 1;

        return count;
        #endif
    }

    // 2-byte

    /// @brief Counts the number of leading zero bits in an unsigned integral value - for 2-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading zeros in
    /// @return The number of leading zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, uint_least8_t>::Type CountLeftZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0) ? (uint_least8_t) (__builtin_clz((unsigned int) value) - 16) : 16;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanReverse(&index, (unsigned long) value) ? (uint_least8_t) (15 - index) : 16;
        #else
        if(value == 0) return 16;

        uint_least8_t count = 0;

        if((value & 0xFF00U) == 0) {
            count += 8;
            value = static_cast<T>(value << 8);
        }

        if((value & 0xF000U) == 0) { 
            count += 4; 
            value = static_cast<T>(value << 4); 
        }

        if((value & 0xC000U) == 0) { 
            count += 2; 
            value = static_cast<T>(value << 2); 
        }

        if((value & 0x8000U) == 0) count += 1;

        return count;
        #endif
    }

    // 4-byte

    /// @brief Counts the number of leading zero bits in an unsigned integral value - for 4-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading zeros in
    /// @return The number of leading zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, uint_least8_t>::Type CountLeftZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0) ? (uint_least8_t) __builtin_clz(value) : 32;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanReverse(&index, value) ? (uint_least8_t) (31 - index) : 32;
        #else
        if(value == 0) return 32;

        uint_least8_t count = 0;

        if((value & 0xFFFF0000UL) == 0) {
            count += 16;
            value = static_cast<T>(value << 16);
        }

        if((value & 0xFF000000UL) == 0) {
            count += 8;
            value = static_cast<T>(value << 8);
        }

        if((value & 0xF0000000UL) == 0) { 
            count += 4; 
            value = static_cast<T>(value << 4); 
        }

        if((value & 0xC0000000UL) == 0) { 
            count += 2; 
            value = static_cast<T>(value << 2); 
        }

        if((value & 0x80000000UL) == 0) count += 1;

        return count;
        #endif
    }

    // 8-byte

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Counts the number of leading zero bits in an unsigned integral value - for 8-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading zeros in
    /// @return The number of leading zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, uint_least8_t>::Type CountLeftZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0) ? (uint_least8_t) __builtin_clzll(value) : 64;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanReverse64(&index, value) ? (uint_least8_t) (63 - index) : 64;
        #else
        if(value == 0) return 64;

        uint_least8_t count = 0;

        if((value & 0xFFFFFFFF00000000ULL) == 0) {
            count += 32;
            value = static_cast<T>(value << 32);
        }

        if((value & 0xFFFF000000000000ULL) == 0) {
            count += 16;
            value = static_cast<T>(value << 16);
        }

        if((value & 0xFF00000000000000ULL) == 0) {
            count += 8;
            value = static_cast<T>(value << 8);
        }

        if((value & 0xF000000000000000ULL) == 0) { 
            count += 4; 
            value = static_cast<T>(value << 4); 
        }

        if((value & 0xC000000000000000ULL) == 0) { 
            count += 2; 
            value = static_cast<T>(value << 2); 
        }

        if((value & 0x8000000000000000ULL) == 0) count += 1;

        return count;
        #endif
    }
    #endif

    namespace __private {
        template<typename T, T N, uint_least8_t Count = 0, bool = (N == 0),
        bool = ((N & (T(1) << ((sizeof(T) * CHAR_BIT) - 1))) != 0)>
        struct __CountLeftZero;

        // All bits are clear
        template<typename T, T N, uint_least8_t Count, bool MSB>
        struct __CountLeftZero<T, N, Count, true, MSB> : 
            IntegralConstant<uint_least8_t, sizeof(T) * CHAR_BIT> {};

        // MSB is set, stop the counting
        template<typename T, T N, uint_least8_t Count>
        struct __CountLeftZero<T, N, Count, false, true> : 
            IntegralConstant<uint_least8_t, Count> {};

        // MSB is clear
        template<typename T, T N, uint_least8_t Count>
        struct __CountLeftZero<T, N, Count, false, false> : 
            __CountLeftZero<T, T(N << 1), Count + 1> {};
    }

    namespace compile {
        /// @brief Compile-time count of leading zero bits in an unsigned integral value
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to count leading zeros in
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct CountLeftZero : __private::__CountLeftZero<T, N> {};
    }
    
    // Count right zero

    // 1-byte

    /// @brief Counts the number of trailing zero bits in an unsigned integral value - for 1-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing zeros in
    /// @return The number of trailing zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, uint_least8_t>::Type CountRightZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return (value != 0) ? (uint_least8_t) __builtin_ctz((unsigned int) value) : 8;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanForward(&index, (unsigned long) value) ? (uint_least8_t) index : 8;
        #else
        if(value == 0) return 8;

        uint_least8_t count = 0;

        if((value & 0xFU) == 0) { 
            count += 4; 
            value = static_cast<T>(value >> 4); 
        }

        if((value & 0x3U) == 0) { 
            count += 2; 
            value = static_cast<T>(value >> 2); 
        }

        if((value & 0x1U) == 0) count += 1;

        return count;
        #endif
    }

    // 2-byte

    /// @brief Counts the number of trailing zero bits in an unsigned integral value - for 2-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing zeros in
    /// @return The number of trailing zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, uint_least8_t>::Type CountRightZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0) ? (uint_least8_t) __builtin_ctz((unsigned int) value) : 16;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanForward(&index, (unsigned long) value) ? (uint_least8_t) index : 16;
        #else
        if(value == 0) return 16;

        uint_least8_t count = 0;

        if((value & 0xFFU) == 0) { 
            count += 8; 
            value = static_cast<T>(value >> 8); 
        }

        if((value & 0xFU) == 0) { 
            count += 4; 
            value = static_cast<T>(value >> 4); 
        }

        if((value & 0x3U) == 0) { 
            count += 2; 
            value = static_cast<T>(value >> 2); 
        }

        if((value & 0x1U) == 0) count += 1;

        return count;
        #endif
    }

    // 4-byte

    /// @brief Counts the number of trailing zero bits in an unsigned integral value - for 4-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing zeros in
    /// @return The number of trailing zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, uint_least8_t>::Type CountRightZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0) ? (uint_least8_t) __builtin_ctz(value) : 32;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanForward(&index, value) ? (uint_least8_t) index : 32;
        #else
        if(value == 0) return 32;

        uint_least8_t count = 0;

        if((value & 0xFFFFUL) == 0) { 
            count += 16; 
            value = static_cast<T>(value >> 16); 
        }

        if((value & 0xFFUL) == 0) { 
            count += 8; 
            value = static_cast<T>(value >> 8); 
        }

        if((value & 0xFUL) == 0) { 
            count += 4; 
            value = static_cast<T>(value >> 4); 
        }

        if((value & 0x3UL) == 0) { 
            count += 2; 
            value = static_cast<T>(value >> 2); 
        }

        if((value & 0x1UL) == 0) count += 1;

        return count;
        #endif
    }

    // 8-byte

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Counts the number of trailing zero bits in an unsigned integral value - for 8-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing zeros in
    /// @return The number of trailing zero bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_zero
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, uint_least8_t>::Type CountRightZero(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0) ? (uint_least8_t) __builtin_ctzll(value) : 64;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        unsigned long index;
        return _BitScanForward64(&index, value) ? (uint_least8_t) index : 64;
        #else
        if(value == 0) return 64;

        uint_least8_t count = 0;

        if((value & 0xFFFFFFFFULL) == 0) { 
            count += 32; 
            value = static_cast<T>(value >> 32); 
        }

        if((value & 0xFFFFULL) == 0) { 
            count += 16; 
            value = static_cast<T>(value >> 16); 
        }

        if((value & 0xFFULL) == 0) { 
            count += 8; 
            value = static_cast<T>(value >> 8); 
        }

        if((value & 0xFULL) == 0) { 
            count += 4; 
            value = static_cast<T>(value >> 4); 
        }

        if((value & 0x3ULL) == 0) { 
            count += 2; 
            value = static_cast<T>(value >> 2); 
        }

        if((value & 0x1ULL) == 0) count += 1;

        return count;
        #endif
    }
    #endif

    namespace __private {
        template<typename T, T N, uint_least8_t Count = 0, bool = (N == 0),
        bool = ((N & T(1)) != 0)>
        struct __CountRightZero;

        // All bits are clear
        template<typename T, T N, uint_least8_t Count, bool LSB>
        struct __CountRightZero<T, N, Count, true, LSB> : 
            IntegralConstant<uint_least8_t, sizeof(T) * CHAR_BIT> {};

        // LSB is set, stop the counting
        template<typename T, T N, uint_least8_t Count>
        struct __CountRightZero<T, N, Count, false, true> : 
            IntegralConstant<uint_least8_t, Count> {};

        // LSB is clear
        template<typename T, T N, uint_least8_t Count>
        struct __CountRightZero<T, N, Count, false, false> : 
            __CountRightZero<T, T(N >> 1), Count + 1> {};
    }

    namespace compile {
        /// @brief Compile-time count of trailing zero bits in an unsigned integral value
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to count trailing zeros in
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct CountRightZero : __private::__CountRightZero<T, N> {};
    }

    // Count left one

    // 1-byte

    /// @brief Counts the number of leading one bits in an unsigned integral value - for 1-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading ones in
    /// @return The number of leading one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, uint_least8_t>::Type CountLeftOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0xFFU) ? (uint_least8_t) (__builtin_clz((unsigned int) ~value) - 24) : 8;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFU) return 8;

        unsigned long index;
        _BitScanReverse(&index, (unsigned long) ~value);

        return (uint_least8_t) (7 - index);
        #else
        if(value == 0xFFU) return 8;

        uint_least8_t count = 0;

        if((value & 0xF0U) == 0xF0U) {
            count += 4;
            value = static_cast<T>(value << 4);
        }

        if((value & 0xC0U) == 0xC0U) {
            count += 2;
            value = static_cast<T>(value << 2);
        }

        if((value & 0x80U) == 0x80U) count += 1;

        return count;
        #endif
    }

    // 2-byte

    /// @brief Counts the number of leading one bits in an unsigned integral value - for 2-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading ones in
    /// @return The number of leading one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, uint_least8_t>::Type CountLeftOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0xFFFFU) ? (uint_least8_t) (__builtin_clz((unsigned int) ~value) - 16) : 16;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFFFU) return 16;

        unsigned long index;
        _BitScanReverse(&index, (unsigned long) ~value);

        return (uint_least8_t) (15 - index);
        #else
        if(value == 0xFFFFU) return 16;

        uint_least8_t count = 0;

        if((value & 0xFF00U) == 0xFF00U) {
            count += 8;
            value = static_cast<T>(value << 8);
        }

        if((value & 0xF000U) == 0xF000U) {
            count += 4;
            value = static_cast<T>(value << 4);
        }

        if((value & 0xC000U) == 0xC000U) {
            count += 2;
            value = static_cast<T>(value << 2);
        }

        if((value & 0x8000U) == 0x8000U) count += 1;

        return count;
        #endif
    }

    // 4-byte

    /// @brief Counts the number of leading one bits in an unsigned integral value - for 4-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading ones in
    /// @return The number of leading one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, uint_least8_t>::Type CountLeftOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0xFFFFFFFFUL) ? (uint_least8_t) __builtin_clz(~value) : 32;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFFFFFFFUL) return 32;

        unsigned long index;
        _BitScanReverse(&index, ~value);

        return (uint_least8_t) (31 - index);
        #else
        if(value == 0xFFFFFFFFUL) return 32;

        uint_least8_t count = 0;

        if((value & 0xFFFF0000UL) == 0xFFFF0000UL) {
            count += 16;
            value = static_cast<T>(value << 16);
        }

        if((value & 0xFF000000UL) == 0xFF000000UL) {
            count += 8;
            value = static_cast<T>(value << 8);
        }

        if((value & 0xF0000000UL) == 0xF0000000UL) {
            count += 4;
            value = static_cast<T>(value << 4);
        }

        if((value & 0xC0000000UL) == 0xC0000000UL) {
            count += 2;
            value = static_cast<T>(value << 2);
        }

        if((value & 0x80000000UL) == 0x80000000UL) count += 1;

        return count;
        #endif
    }

    // 8-byte

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Counts the number of leading one bits in an unsigned integral value - for 8-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count leading ones in
    /// @return The number of leading one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countl_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, uint_least8_t>::Type CountLeftOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0xFFFFFFFFFFFFFFFFULL) ? (uint_least8_t) __builtin_clzll(~value) : 64;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFFFFFFFFFFFFFFFULL) return 64;

        unsigned long index;
        _BitScanReverse64(&index, ~value);

        return (uint_least8_t) (63 - index);
        #else
        if(value == 0xFFFFFFFFFFFFFFFFULL) return 64;

        uint_least8_t count = 0;

        if((value & 0xFFFFFFFF00000000ULL) == 0xFFFFFFFF00000000ULL) {
            count += 32;
            value = static_cast<T>(value << 32);
        }

        if((value & 0xFFFF000000000000ULL) == 0xFFFF000000000000ULL) {
            count += 16;
            value = static_cast<T>(value << 16);
        }

        if((value & 0xFF00000000000000ULL) == 0xFF00000000000000ULL) {
            count += 8;
            value = static_cast<T>(value << 8);
        }

        if((value & 0xF000000000000000ULL) == 0xF000000000000000ULL) {
            count += 4;
            value = static_cast<T>(value << 4);
        }

        if((value & 0xC000000000000000ULL) == 0xC000000000000000ULL) {
            count += 2;
            value = static_cast<T>(value << 2);
        }

        if((value & 0x8000000000000000ULL) == 0x8000000000000000ULL) count += 1;

        return count;
        #endif
    }
    #endif

    namespace __private {
        template<typename T, T N, uint_least8_t Count = 0, bool = (N == ~T(0)),
        bool = ((N & (T(1) << ((sizeof(T) * CHAR_BIT) - 1))) != 0)>
        struct __CountLeftOne;

        // All bits are set
        template<typename T, T N, uint_least8_t Count, bool MSB>
        struct __CountLeftOne<T, N, Count, true, MSB> : 
            IntegralConstant<uint_least8_t, sizeof(T) * CHAR_BIT> {};

        // MSB is clear, stop the counting
        template<typename T, T N, uint_least8_t Count>
        struct __CountLeftOne<T, N, Count, false, false> : 
            IntegralConstant<uint_least8_t, Count> {};

        // MSB is set
        #ifdef __WSTL_MSVC__
        #pragma warning(push)
        #pragma warning(disable: 4310)
        #endif

        template<typename T, T N, uint_least8_t Count>
        struct __CountLeftOne<T, N, Count, false, true> : 
            __CountLeftOne<T, T(N << 1), Count + 1> {};
        
        #ifdef __WSTL_MSVC__
        #pragma warning(pop)
        #endif
    }

    namespace compile {
        /// @brief Compile-time count of leading one bits in an unsigned integral value
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to count leading ones in
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct CountLeftOne : __private::__CountLeftOne<T, N> {};
    }
    
    // Count right one

    // 1-byte

    /// @brief Counts the number of trailing one bits in an unsigned integral value - for 1-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing ones in
    /// @return The number of trailing one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, uint_least8_t>::Type CountRightOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0xFFU) ? (uint_least8_t) __builtin_ctz((unsigned int) ~value) : 8;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFU) return 8;

        unsigned long index;
        _BitScanForward(&index, (unsigned long) ~value);

        return (uint_least8_t) index;
        #else
        if(value == 0xFFU) return 8;

        uint_least8_t count = 0;

        if((value & 0xFU) == 0xFU) {
            count += 4;
            value = static_cast<T>(value >> 4);
        }

        if((value & 0x3U) == 0x3U) {
            count += 2;
            value = static_cast<T>(value >> 2);
        }

        if((value & 0x1U) == 0x1U) count += 1;

        return count;
        #endif
    }

    // 2-byte

    /// @brief Counts the number of trailing one bits in an unsigned integral value - for 2-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing ones in
    /// @return The number of trailing one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, uint_least8_t>::Type CountRightOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0xFFFFU) ? (uint_least8_t) __builtin_ctz((unsigned int) ~value) : 16;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFFFU) return 16;

        unsigned long index;
        _BitScanForward(&index, (unsigned long) ~value);

        return (uint_least8_t) index;
        #else
        if(value == 0xFFFFU) return 16;

        uint_least8_t count = 0;

        if((value & 0xFFU) == 0xFFU) {
            count += 8;
            value = static_cast<T>(value >> 8);
        }

        if((value & 0xFU) == 0xFU) {
            count += 4;
            value = static_cast<T>(value >> 4);
        }

        if((value & 0x3U) == 0x3U) {
            count += 2;
            value = static_cast<T>(value >> 2);
        }

        if((value & 0x1U) == 0x1U) count += 1;

        return count;
        #endif
    }

    // 4-byte

    /// @brief Counts the number of trailing one bits in an unsigned integral value - for 4-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing ones in
    /// @return The number of trailing one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, uint_least8_t>::Type CountRightOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (value != 0xFFFFFFFFUL) ? (uint_least8_t) __builtin_ctz(~value) : 32;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFFFFFFFUL) return 32;

        unsigned long index;
        _BitScanForward(&index, ~value);

        return (uint_least8_t) index;
        #else
        if(value == 0xFFFFFFFFUL) return 32;

        uint_least8_t count = 0;

        if((value & 0xFFFFUL) == 0xFFFFUL) {
            count += 16;
            value = static_cast<T>(value >> 16);
        }

        if((value & 0xFFUL) == 0xFFUL) {
            count += 8;
            value = static_cast<T>(value >> 8);
        }

        if((value & 0xFUL) == 0xFUL) {
            count += 4;
            value = static_cast<T>(value >> 4);
        }

        if((value & 0x3UL) == 0x3UL) {
            count += 2;
            value = static_cast<T>(value >> 2);
        }

        if((value & 0x1UL) == 0x1UL) count += 1;

        return count;
        #endif
    }

    // 8-byte

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Counts the number of trailing one bits in an unsigned integral value - for 8-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count trailing ones in
    /// @return The number of trailing one bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/countr_one
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, uint_least8_t>::Type CountRightOne(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return (value != 0xFFFFFFFFFFFFFFFFUL) ? (uint_least8_t) __builtin_ctzll(~value) : 64;
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        if(value == 0xFFFFFFFFFFFFFFFFUL) return 64;

        unsigned long index;
        _BitScanForward64(&index, ~value);

        return (uint_least8_t) index;
        #else
        if(value == 0xFFFFFFFFFFFFFFFFUL) return 64;

        uint_least8_t count = 0;

        if((value & 0xFFFFFFFFUL) == 0xFFFFFFFFUL) {
            count += 32;
            value = static_cast<T>(value >> 32);
        }

        if((value & 0xFFFFUL) == 0xFFFFUL) {
            count += 16;
            value = static_cast<T>(value >> 16);
        }

        if((value & 0xFFUL) == 0xFFUL) {
            count += 8;
            value = static_cast<T>(value >> 8);
        }

        if((value & 0xFUL) == 0xFUL) {
            count += 4;
            value = static_cast<T>(value >> 4);
        }

        if((value & 0x3UL) == 0x3UL) {
            count += 2;
            value = static_cast<T>(value >> 2);
        }

        if((value & 0x1UL) == 0x1UL) count += 1;

        return count;
        #endif
    }
    #endif

    namespace __private {
        template<typename T, T N, uint_least8_t Count = 0, bool = (N == ~T(0)),
        bool = ((N & T(1)) != 0)>
        struct __CountRightOne;

        // All bits are clear
        template<typename T, T N, uint_least8_t Count, bool LSB>
        struct __CountRightOne<T, N, Count, true, LSB> : 
            IntegralConstant<uint_least8_t, sizeof(T) * CHAR_BIT> {};

        // LSB is clear, stop the counting
        template<typename T, T N, uint_least8_t Count>
        struct __CountRightOne<T, N, Count, false, false> : 
            IntegralConstant<uint_least8_t, Count> {};

        // LSB is set
        template<typename T, T N, uint_least8_t Count>
        struct __CountRightOne<T, N, Count, false, true> : 
            __CountRightOne<T, T(N >> 1), Count + 1> {};
    }

    namespace compile {
        /// @brief Compile-time count of trailing one bits in an unsigned integral value
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to count trailing ones in
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct CountRightOne : __private::__CountRightOne<T, N> {};
    }

    // Bit width

    /// @brief Finds the number of bits required to represent an unsigned integral value
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to analyze
    /// @return The number of bits required to represent the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/bit_width
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value, uint_least8_t>::Type BitWidth(T value) __WSTL_NOEXCEPT__ {
        return NumericLimits<T>::Digits - CountLeftZero(value);
    }

    namespace compile {
        /// @brief Compile-time calculation of the number of bits required to represent an unsigned integral value
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to analyze
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct BitWidth : IntegralConstant<uint_least8_t, (NumericLimits<T>::Digits - CountLeftZero<T, N>::Value)> {};
    }

    // Bit floor

    /// @brief Rounds the given unsigned integral value down to the nearest power of two
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to analyze
    /// @return The largest power of two that is less than or equal to the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/bit_floor
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value, T>::Type BitFloor(T value) __WSTL_NOEXCEPT__ {
        return (value == T(0)) ? T(0) : static_cast<T>(T(1) << (BitWidth(value) - T(1)));
    }

    namespace __private {
        template<typename T, T N, bool = (N == 0)>
        struct __BitFloor;

        template<typename T, T N>
        struct __BitFloor<T, N, true> : IntegralConstant<T, 0> {};

        template<typename T, T N>
        struct __BitFloor<T, N, false> : 
            IntegralConstant<T, static_cast<T>(T(1) << (compile::BitWidth<T, N>::Value - T(1)))> {};
    }

    namespace compile {
        /// @brief Compile-time rounding of the given unsigned integral value down to the nearest power of two
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to analyze
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct BitFloor : __private::__BitFloor<T, N> {};
    }

    // Bit ceil

    /// @brief Rounds the given unsigned integral value up to the nearest power of two
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to analyze
    /// @return The smallest power of two that is greater than or equal to the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/bit_ceil
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value, T>::Type BitCeil(T value) __WSTL_NOEXCEPT__ {
        return (value == T(0)) ? T(1) : static_cast<T>(T(1) << BitWidth(T(value - T(1))));
    }

    namespace __private {
        template<typename T, T N, bool = (N == 0)>
        struct __BitCeil;

        template<typename T, T N>
        struct __BitCeil<T, N, true> : IntegralConstant<T, 1> {};

        template<typename T, T N>
        struct __BitCeil<T, N, false> : 
            IntegralConstant<T, static_cast<T>(T(1) << compile::BitWidth<T, T(N - T(1))>::Value)> {};
    }

    namespace compile {
        /// @brief Compile-time rounding of the given unsigned integral value up to the nearest power of two
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to analyze
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct BitCeil : __private::__BitCeil<T, N> {};
    }

    // Rotate left

    /// @brief Rotates the bits of an unsigned integral value to the left by a specified number of positions
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to rotate
    /// @param shift The number of positions to rotate
    /// @return The value with its bits rotated to the left
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/rotl
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value, T>::Type RotateLeft(T value, int shift) __WSTL_NOEXCEPT__ {
        const __WSTL_CONSTEXPR14__ int n = NumericLimits<T>::Digits;
        const int r = ((shift % n) + n) % n;
        if(r == 0) return value;

        return static_cast<T>((value << r) | (value >> (n - r)));
    }

    // Rotate right

    /// @brief Rotates the bits of an unsigned integral value to the right by a specified number of positions
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to rotate
    /// @param shift The number of positions to rotate
    /// @return The value with its bits rotated to the right
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/rotr
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value, T>::Type RotateRight(T value, int shift) __WSTL_NOEXCEPT__ {
        const int __WSTL_CONSTEXPR14__ n = NumericLimits<T>::Digits;
        const int r = ((shift % n) + n) % n;
        if(r == 0) return value;
        
        return static_cast<T>((value >> r) | (value << (n - r)));
    }

    // Population count

    // 1-byte

    /// @brief Counts the number of set bits (population count) in an unsigned integral value - for 1-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count set bits in
    /// @return The number of set bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/popcount
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, uint_least8_t>::Type PopulationCount(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return (uint_least8_t) __builtin_popcount((unsigned int) value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) __popcnt((unsigned int) value);
        #else
        value -= static_cast<T>((value >> 1) & 0x55);
        value = static_cast<T>((value & 0x33) + ((value >> 2) & 0x33));
        value = static_cast<T>((value + (value >> 4)) & 0x0F);

        return static_cast<uint_least8_t>(value);
        #endif
    }

    // 2-byte

    /// @brief Counts the number of set bits (population count) in an unsigned integral value - for 2-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count set bits in
    /// @return The number of set bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/popcount
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, uint_least8_t>::Type PopulationCount(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (uint_least8_t) __builtin_popcount((unsigned int) value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) __popcnt((unsigned int) value);
        #else
        value -= static_cast<T>((value >> 1) & 0x5555U);
        value = static_cast<T>((value & 0x3333U) + ((value >> 2) & 0x3333U));
        value = static_cast<T>((value + (value >> 4)) & 0x0F0FU);
        value = static_cast<T>((value + (value >> 8)) & 0x00FFU);

        return static_cast<uint_least8_t>(value);
        #endif
    }

    // 4-byte

    /// @brief Counts the number of set bits (population count) in an unsigned integral value - for 4-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count set bits in
    /// @return The number of set bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/popcount
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, uint_least8_t>::Type PopulationCount(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (uint_least8_t) __builtin_popcount(value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) __popcnt(value);
        #else
        value -= static_cast<T>((value >> 1) & 0x55555555U);
        value = static_cast<T>((value & 0x33333333U) + ((value >> 2) & 0x33333333U));
        value = static_cast<T>((value + (value >> 4)) & 0x0F0F0F0FU);

        return static_cast<uint_least8_t>((value * 0x01010101U) >> 24);
        #endif
    }

    // 8-byte

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Counts the number of set bits (population count) in an unsigned integral value - for 8-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to count set bits in
    /// @return The number of set bits in the value
    /// @ingroup binary
    /// @see https://en.cppreference.com/w/cpp/numeric/popcount
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, uint_least8_t>::Type PopulationCount(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return (uint_least8_t) __builtin_popcountll(value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) __popcnt64(value);
        #else
        value -= static_cast<T>((value >> 1) & 0x5555555555555555ULL);
        value = static_cast<T>((value & 0x3333333333333333ULL) + ((value >> 2) & 0x3333333333333333ULL));
        value = static_cast<T>((value + (value >> 4)) & 0x0F0F0F0F0F0F0F0FULL);
        value *= 0x0101010101010101ULL;

        return static_cast<uint_least8_t>(value >> 56);
        #endif
    }
    #endif

    namespace __private {
        template<typename T, T N, uint_least8_t Count = 0, bool = (N == 0)>
        struct __PopulationCount;

        // No bits to count, stop counting
        template<typename T, T N, uint_least8_t Count>
        struct __PopulationCount<T, N, Count, true> : IntegralConstant<uint_least8_t, Count> {};

        // Continue counting
        template<typename T, T N, uint_least8_t Count>
        struct __PopulationCount<T, N, Count, false> : 
            __PopulationCount<T, T(N >> 1), Count + uint_least8_t(N & 1)> {};
    }

    namespace compile {
        /// @brief Compile-time count of set bits (population count) in an unsigned integral value
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to count set bits in
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct PopulationCount : __private::__PopulationCount<T, N> {};
    }

    // Parity

    // 1-byte

    /// @brief Computes the parity of an unsigned integral value - for 1-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to compute parity for
    /// @return The parity of the value (0 for even number of 1 bits, 1 for odd number of 1 bits)
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, uint_least8_t>::Type Parity(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return (uint_least8_t) __builtin_parity((unsigned int) value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) __popcnt((unsigned int) value) & 1;
        #else
        value = static_cast<T>(value ^ (value >> 4U)); // NOLINT(bugprone-signed-bitwise)
        value &= 0x0FU;
        return static_cast<uint_least8_t>((0x6996U >> value) & 1U);
        #endif
    }

    // 2-byte

    /// @brief Computes the parity of an unsigned integral value - for 2-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to compute parity for
    /// @return The parity of the value (0 for even number of 1 bits, 1 for odd number of 1 bits)
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, uint_least8_t>::Type Parity(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (uint_least8_t) __builtin_parity((unsigned int) value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) (__popcnt((unsigned int) value) & 1);
        #else
        value = static_cast<T>(value ^ (value >> 8U));
        value = static_cast<T>(value ^ (value >> 4U));
        value &= 0x0FU;
        return static_cast<uint_least8_t>((0x6996U >> value) & 1U);
        #endif
    }

    // 4-byte

    /// @brief Computes the parity of an unsigned integral value - for 4-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to compute parity for
    /// @return The parity of the value (0 for even number of 1 bits, 1 for odd number of 1 bits)
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, uint_least8_t>::Type Parity(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__))
        return (uint_least8_t) __builtin_parity(value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) __popcnt(value) & 1;
        #else
        value = static_cast<T>(value ^ (value >> 16U));
        value = static_cast<T>(value ^ (value >> 8U));
        value = static_cast<T>(value ^ (value >> 4U));
        value &= 0x0FU;
        return static_cast<uint_least8_t>((0x6996U >> value) & 1U);
        #endif
    }

    // 8-byte

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Computes the parity of an unsigned integral value - for 8-byte types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to compute parity for
    /// @return The parity of the value (0 for even number of 1 bits, 1 for odd number of 1 bits)
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, uint_least8_t>::Type Parity(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && (defined(__WSTL_GCC__) || defined(__WSTL_CLANG__) || defined(__WSTL_ICC__)) 
        return (uint_least8_t) __builtin_parityll(value);
        #elif defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_MSVC__)
        return (uint_least8_t) __popcnt64(value) & 1;
        #else
        value = static_cast<T>(value ^ (value >> 32U));
        value = static_cast<T>(value ^ (value >> 16U));
        value = static_cast<T>(value ^ (value >> 8U));
        value = static_cast<T>(value ^ (value >> 4U));
        value &= 0x0FU;
        return static_cast<uint_least8_t>((0x69966996UL >> value) & 1U);
        #endif
    }
    #endif

    namespace compile {
        /// @brief Compile-time computation of the parity of an unsigned integral value
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to compute parity for
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct Parity : IntegralConstant<uint_least8_t, (PopulationCount<T, N>::Value & 1)> {};
    }

    // Reverse bits

    // 8-bit

    /// @brief Reverses the bits of an unsigned integral value - for 8-bit types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to reverse bits for
    /// @return The value with its bits reversed
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 1, T>::Type ReverseBits(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_CLANG__)
        return __builtin_bitreverse8(value);
        #else
        value = static_cast<T>(((value >> 1) & 0x55) | ((value << 1) & 0xAA));
        value = static_cast<T>(((value >> 2) & 0x33) | ((value << 2) & 0xCC));
        return static_cast<T>((value >> 4) | ((value << 4) & 0xF0));
        #endif
    }

    // 8-bit, compile-time

    namespace __private {
        template<typename T, T N, size_t TSize = sizeof(T)>
        struct __ReverseBits;

        template<typename T, T N>
        struct __ReverseBits<T, N, 1> {
        private:
            static const __WSTL_CONSTEXPR__ T Value1 = ((N >> 1) & 0x55) | ((N << 1) & 0xAA);
            static const __WSTL_CONSTEXPR__ T Value2 = ((Value1 >> 2) & 0x33) | ((Value1 << 2) & 0xCC);
        
        public:
            static const __WSTL_CONSTEXPR__ T Value = (Value2 >> 4) | ((Value2 << 4) & 0xF0);
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ReverseBits<T, N, 1>::Value;
    }

    // 16-bit

    /// @brief Reverses the bits of an unsigned integral value - for 16-bit types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to reverse bits for
    /// @return The value with its bits reversed
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 2, T>::Type ReverseBits(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_CLANG__)
        return __builtin_bitreverse16(value);
        #else
        value = static_cast<T>(((value >> 1) & 0x5555) | ((value << 1) & 0xAAAA));
        value = static_cast<T>(((value >> 2) & 0x3333) | ((value << 2) & 0xCCCC));
        value = static_cast<T>(((value >> 4) & 0x0F0F) | ((value << 4) & 0xF0F0));
        return static_cast<T>((value >> 8) | (value << 8));
        #endif
    }

    // 16-bit, compile-time

    namespace __private {
        template<typename T, T N>
        struct __ReverseBits<T, N, 2> {
        private:
            static const __WSTL_CONSTEXPR__ T Value1 = ((N >> 1) & 0x5555) | ((N << 1) & 0xAAAA);
            static const __WSTL_CONSTEXPR__ T Value2 = ((Value1 >> 2) & 0x3333) | ((Value1 << 2) & 0xCCCC);
            static const __WSTL_CONSTEXPR__ T Value3 = ((Value2 >> 4) & 0x0F0F) | ((Value2 << 4) & 0xF0F0);
        
        public:
            static const __WSTL_CONSTEXPR__ T Value = static_cast<T>((Value3 >> 8) | (Value3 << 8));
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ReverseBits<T, N, 2>::Value;
    }

    // 32-bit

    /// @brief Reverses the bits of an unsigned integral value - for 32-bit types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to reverse bits for
    /// @return The value with its bits reversed
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 4, T>::Type ReverseBits(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_CLANG__)
        return __builtin_bitreverse32(value);
        #else
        value = static_cast<T>(((value >> 1) & 0x55555555) | ((value << 1) & 0xAAAAAAAA));
        value = static_cast<T>(((value >> 2) & 0x33333333) | ((value << 2) & 0xCCCCCCCC));
        value = static_cast<T>(((value >> 4) & 0x0F0F0F0F) | ((value << 4) & 0xF0F0F0F0));
        value = static_cast<T>(((value >> 8) & 0x00FF00FF) | ((value << 8) & 0xFF00FF00));
        return static_cast<T>((value >> 16) | (value << 16));
        #endif
    }

    // 32-bit, compile-time

    namespace __private {
        template<typename T, T N>
        struct __ReverseBits<T, N, 4> {
        private:
            static const __WSTL_CONSTEXPR__ T Value1 = ((N >> 1) & 0x55555555) | ((N << 1) & 0xAAAAAAAA);
            static const __WSTL_CONSTEXPR__ T Value2 = ((Value1 >> 2) & 0x33333333) | ((Value1 << 2) & 0xCCCCCCCC);
            static const __WSTL_CONSTEXPR__ T Value3 = ((Value2 >> 4) & 0x0F0F0F0F) | ((Value2 << 4) & 0xF0F0F0F0);
            static const __WSTL_CONSTEXPR__ T Value4 = ((Value3 >> 8) & 0x00FF00FF) | ((Value3 << 8) & 0xFF00FF00);
        
        public:
            static const __WSTL_CONSTEXPR__ T Value = (Value4 >> 16) | (Value4 << 16);
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ReverseBits<T, N, 4>::Value;
    }

    // 64-bit

    #ifndef __WSTL_NO_64BIT_TYPES__
    /// @brief Reverses the bits of an unsigned integral value - for 64-bit types
    /// @tparam T Type of the value, must be an unsigned integral type
    /// @param value The value to reverse bits for
    /// @return The value with its bits reversed
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ typename EnableIf<IsIntegral<T>::Value && IsUnsigned<T>::Value && sizeof(T) == 8, T>::Type ReverseBits(T value) __WSTL_NOEXCEPT__ {
        #if defined(__WSTL_BIT_USE_BUILTINS__) && defined(__WSTL_CLANG__)
        return __builtin_bitreverse64(value);
        #else
        value = static_cast<T>(((value >> 1) & 0x5555555555555555ULL) | ((value << 1) & 0xAAAAAAAAAAAAAAAAULL));
        value = static_cast<T>(((value >> 2) & 0x3333333333333333ULL) | ((value << 2) & 0xCCCCCCCCCCCCCCCCULL));
        value = static_cast<T>(((value >> 4) & 0x0F0F0F0F0F0F0F0FULL) | ((value << 4) & 0xF0F0F0F0F0F0F0F0ULL));
        value = static_cast<T>(((value >> 8) & 0x00FF00FF00FF00FFULL) | ((value << 8) & 0xFF00FF00FF00FF00ULL));
        value = static_cast<T>(((value >> 16) & 0x0000FFFF0000FFFFULL) | ((value << 16) & 0xFFFF0000FFFF0000ULL));
        return static_cast<T>((value >> 32) | (value << 32));
        #endif
    }

    // 64-bit, compile-time

    namespace __private {
        template<typename T, T N>
        struct __ReverseBits<T, N, 8> {
        private:
            static const __WSTL_CONSTEXPR__ T Value1 = ((N >> 1) & 0x5555555555555555ULL) | ((N << 1) & 0xAAAAAAAAAAAAAAAAULL);
            static const __WSTL_CONSTEXPR__ T Value2 = ((Value1 >> 2) & 0x3333333333333333ULL) | ((Value1 << 2) & 0xCCCCCCCCCCCCCCCCULL);
            static const __WSTL_CONSTEXPR__ T Value3 = ((Value2 >> 4) & 0x0F0F0F0F0F0F0F0FULL) | ((Value2 << 4) & 0xF0F0F0F0F0F0F0F0ULL);
            static const __WSTL_CONSTEXPR__ T Value4 = ((Value3 >> 8) & 0x00FF00FF00FF00FFULL) | ((Value3 << 8) & 0xFF00FF00FF00FF00ULL);
            static const __WSTL_CONSTEXPR__ T Value5 = ((Value4 >> 16) & 0x0000FFFF0000FFFFULL) | ((Value4 << 16) & 0xFFFF0000FFFF0000ULL);
        
        public:
            static const __WSTL_CONSTEXPR__ T Value = (Value5 >> 32) | (Value5 << 32);
        };

        template<typename T, T N>
        const __WSTL_CONSTEXPR__ T __ReverseBits<T, N, 8>::Value;
    }
    #endif

    namespace compile {
        /// @brief Reverses the bits of an unsigned integral value at compile time
        /// @tparam T Type of the value, must be an unsigned integral type
        /// @tparam N The value to reverse bits for
        /// @ingroup binary
        template<typename T, T N, WSTL_REQUIRES(IsIntegral<T>::Value && IsUnsigned<T>::Value)>
        struct ReverseBits : IntegralConstant<T, __private::__ReverseBits<T, N>::Value> {};
    }

    // Set flag

    /// @brief Sets a specific flag in an object
    /// @param object The object to modify
    /// @param flag The flag to set
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ inline void SetFlag(T& object, T flag) __WSTL_NOEXCEPT__ {
        object |= flag;
    }

    // Unset flag

    /// @brief Unsets a specific flag in an object
    /// @param object The object to modify
    /// @param flag The flag to unset
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ inline void UnsetFlag(T& object, T flag) __WSTL_NOEXCEPT__ {
        object &= ~flag;
    }

    // Test flag

    /// @brief Tests if a specific flag is set in an object
    /// @param object The object to check
    /// @param flag The flag to test
    /// @return True if the flag is set, false otherwise
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR14__ inline bool TestFlag(const T& object, T flag) __WSTL_NOEXCEPT__ {
        return (object & flag) != 0;
    }

    // Is even

    /// @brief Checks if an integral value is even
    /// @param value The value to check
    /// @return True if the value is even, false otherwise
    /// @ingroup binary
    template<typename T>
    __WSTL_CONSTEXPR__ typename EnableIf<IsIntegral<T>::Value, bool>::Type IsEven(T value) {
        return (static_cast<typename MakeUnsigned<T>::Type>(value) & 1) == 0;
    }
}

#endif
