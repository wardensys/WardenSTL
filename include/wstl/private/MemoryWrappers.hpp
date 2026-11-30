// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for details.

#ifndef __WSTL_MEMORYWRAPPERS_HPP__
#define __WSTL_MEMORYWRAPPERS_HPP__

#include "Platform.hpp"
#include <stdint.h>
#include <stddef.h>
#include "../NullPointer.hpp"

#ifdef __WSTL_MEMOPS_USE_LIBC__
#include <string.h>
#endif


// Defines introduced

/// @def __WSTL_MEMOPS_USE_LIBC__
/// @brief If defined, the library will use functions from the C standard library for memory operations
/// @ingroup memory
#ifdef __DOXYGEN__
    #define __WSTL_MEMOPS_USE_LIBC__ 
#endif

/// @def __WSTL_MEMOPS_USE_BUILTINS__
/// @brief If defined, the library will use compiler built-in functions for memory operations where available
/// @ingroup memory
#ifdef __DOXYGEN__
    #define __WSTL_MEMOPS_USE_BUILTINS__ 
#endif

namespace wstl {
    /// @brief Namespace for memory-related functions
    namespace memory {
        // Copy - memcpy

        /// @brief Copies bytes from source range to a destination range
        /// @details Default implementation is not optimized! Define `__WSTL_MEMOPS_USE_LIBC__` 
        /// to use `memcpy` from the <string.h> header (can be used from libc or provided manually), 
        /// or `__WSTL_MEMOPS_USE_BUILTINS__` to use compiler built-ins if available.
        /// @param destination Pointer to the destination range
        /// @param source Pointer to the source range
        /// @param count Number of bytes to copy
        /// @return Pointer to the destination range
        /// @ingroup memory
        inline void* Copy(void* destination, const void* source, size_t count) __WSTL_NOEXCEPT__ {
            #ifdef __WSTL_MEMOPS_USE_LIBC__
            return ::memcpy(destination, source, count);
            #elif defined(__WSTL_MEMOPS_USE_BUILTINS__)
            return __builtin_memcpy(destination, source, count);
            #else
            uint8_t* to = static_cast<uint8_t*>(destination);
            const uint8_t* from = static_cast<const uint8_t*>(source);

            for(size_t i = 0; i < count; ++i) to[i] = from[i];

            return destination;
            #endif
        }

        // Set - memset

        /// @brief Sets a range of memory to a specified value
        /// @details Default implementation is not optimized! Define `__WSTL_MEMOPS_USE_LIBC__` 
        /// to use `memset` from the <string.h> header (can be used from libc or provided manually), 
        /// or `__WSTL_MEMOPS_USE_BUILTINS__` to use compiler built-ins if available.
        /// @param pointer Pointer to the memory range
        /// @param value Value to set
        /// @param count Number of bytes to set
        /// @return Pointer to the memory range
        /// @ingroup memory
        inline void* Set(void* pointer, int value, size_t count) __WSTL_NOEXCEPT__ {
            #ifdef __WSTL_MEMOPS_USE_LIBC__
            return ::memset(pointer, value, count);
            #elif defined(__WSTL_MEMOPS_USE_BUILTINS__)
            return __builtin_memset(pointer, value, count);
            #else
            uint8_t* to = static_cast<uint8_t*>(pointer);

            for(size_t i = 0; i < count; ++i) to[i] = static_cast<uint8_t>(value);

            return pointer;
            #endif
        }

        // Move - memmove

        /// @brief Moves memory range from source to destination, handling overlapping regions
        /// @details Default implementation is not optimized! Define `__WSTL_MEMOPS_USE_LIBC__` 
        /// to use `memmove` from the <string.h> header (can be used from libc or provided manually), 
        /// or `__WSTL_MEMOPS_USE_BUILTINS__` to use compiler built-ins if available.
        /// @param destination Pointer to the destination range
        /// @param source Pointer to the source range
        /// @param count Number of bytes to move
        /// @return Pointer to the destination range
        /// @ingroup memory
        inline void* Move(void* destination, const void* source, size_t count) __WSTL_NOEXCEPT__ {
            #ifdef __WSTL_MEMOPS_USE_LIBC__
            return ::memmove(destination, source, count);
            #elif defined(__WSTL_MEMOPS_USE_BUILTINS__)
            return __builtin_memmove(destination, source, count);
            #else
            uint8_t* to = static_cast<uint8_t*>(destination);
            const uint8_t* from = static_cast<const uint8_t*>(source);

            if(destination < source) {
                for(size_t i = 0; i < count; ++i) to[i] = from[i];
            }
            else if(destination > source) {
                while(count != 0U) {
                    --count;
                    to[count] = from[count];
                }
            }

            return destination;
            #endif
        }

        // Compare - memcmp

        /// @brief Compares two ranges of memory
        /// @details Default implementation is not optimized! Define `__WSTL_MEMOPS_USE_LIBC__` 
        /// to use `memcmp` from the <string.h> header (can be used from libc or provided manually), 
        /// or `__WSTL_MEMOPS_USE_BUILTINS__` to use compiler built-ins if available.
        /// @param pointer1 Pointer to the first memory range
        /// @param pointer2 Pointer to the second memory range
        /// @param count Number of bytes to compare
        /// @return Zero if equal, negative if `pointer1 < pointer2`, positive if `pointer1 > pointer2`
        /// @ingroup memory
        inline int Compare(const void* pointer1, const void* pointer2, size_t count) __WSTL_NOEXCEPT__ {
            #ifdef __WSTL_MEMOPS_USE_LIBC__
            return ::memcmp(pointer1, pointer2, count);
            #elif defined(__WSTL_MEMOPS_USE_BUILTINS__)
            return __builtin_memcmp(pointer1, pointer2, count);
            #else
            const uint8_t* a = static_cast<const uint8_t*>(pointer1);
            const uint8_t* b = static_cast<const uint8_t*>(pointer2);

            while(count != 0U) {
                if(*a != *b) return (*a < *b) ? -1 : 1;
                ++a;
                ++b;
                --count;
            }

            return 0;
            #endif
        }

        // Locate - memchr

        /// @brief Finds the first occurrence of a byte in a memory range
        /// @details Default implementation is not optimized! Define `__WSTL_MEMOPS_USE_LIBC__` 
        /// to use `memchr` from the <string.h> header (can be used from libc or provided manually), 
        /// or `__WSTL_MEMOPS_USE_BUILTINS__` to use compiler built-ins if available.
        /// @param pointer Pointer to the memory range
        /// @param value Value to find
        /// @param count Number of bytes to search
        /// @return Pointer to the first occurrence of `value` in memory, or `nullptr` if not found
        /// @ingroup memory
        inline const void* Locate(const void* pointer, int value, size_t count) __WSTL_NOEXCEPT__ {
            #ifdef __WSTL_MEMOPS_USE_LIBC__
            return ::memchr(pointer, value, count);
            #elif defined(__WSTL_MEMOPS_USE_BUILTINS__)
            return __builtin_memchr(pointer, value, count);
            #else
            const uint8_t* to = static_cast<const uint8_t*>(pointer);

            while(count != 0U) {
                if(*to == static_cast<uint8_t>(value)) 
                    return const_cast<void*>(static_cast<const void*>(to));

                ++to;
                --count;
            }

            return NullPointer;
            #endif
        }

        /// @brief Finds the first occurrence of a byte in a memory range
        /// @details Default implementation is not optimized! Define `__WSTL_MEMOPS_USE_LIBC__` 
        /// to use `memchr` from the <string.h> header (can be used from libc or provided manually), 
        /// or `__WSTL_MEMOPS_USE_BUILTINS__` to use compiler built-ins if available.
        /// @param pointer Pointer to the memory range
        /// @param value Value to find
        /// @param count Number of bytes to search
        /// @return Pointer to the first occurrence of `value` in memory, or `nullptr` if not found
        /// @ingroup memory
        inline void* Locate(void* pointer, int value, size_t count) __WSTL_NOEXCEPT__ {
            #ifdef __WSTL_MEMOPS_USE_LIBC__
            return ::memchr(pointer, value, count);
            #elif defined(__WSTL_MEMOPS_USE_BUILTINS__)
            return __builtin_memchr(pointer, value, count);
            #else
            uint8_t* to = static_cast<uint8_t*>(pointer);

            while(count != 0U) {
                if(*to == static_cast<uint8_t>(value)) 
                    return static_cast<void*>(to);

                ++to;
                --count;
            }

            return NullPointer;
            #endif
        }
    }
}

#endif