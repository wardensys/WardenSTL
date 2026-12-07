// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// This file is inspired by the Embedded Template Library (ETL)'s character traits implementation,
// but it has been re-implemented with custom logic for WardenSTL.
//
// Licensed under the MIT License. See LICENSE file for full details.

#ifndef __WSTL_CHARACTERTRAITS_HPP__
#define __WSTL_CHARACTERTRAITS_HPP__

#include "private/Platform.hpp"
#include "private/ns/string.hpp"
#include "TypeTraits.hpp"


namespace wstl {
    namespace __private {
        template<typename T> 
        struct __CharacterTraitsTypes;

        template<> 
        struct __CharacterTraitsTypes<char> {
            typedef char CharacterType;
            typedef int IntegerType;
            typedef ptrdiff_t OffsetType;
            typedef size_t PositionType;
            typedef char StateType;
        };
        
        template<> 
        struct __CharacterTraitsTypes<signed char> {
            typedef signed char CharacterType;
            typedef int IntegerType;
            typedef ptrdiff_t OffsetType;
            typedef size_t PositionType;
            typedef signed char StateType;
        };

        template<> 
        struct __CharacterTraitsTypes<unsigned char> {
            typedef unsigned char CharacterType;
            typedef int IntegerType;
            typedef ptrdiff_t OffsetType;
            typedef size_t PositionType;
            typedef unsigned char StateType;
        };

        template<> 
        struct __CharacterTraitsTypes<wchar_t> {
            typedef wchar_t CharacterType;
            typedef Conditional<sizeof(wchar_t) == 2U, uint_least16_t, uint_least32_t>::Type IntegerType;
            typedef ptrdiff_t OffsetType;
            typedef size_t PositionType;
            typedef char StateType;
        };

        #ifdef __WSTL_CXX20__
        template<>
        struct __CharacterTraitsTypes<char8_t> {
            typedef char8_t CharacterType;
            typedef unsigned int IntegerType;
            typedef ptrdiff_t OffsetType;
            typedef size_t PositionType;
            typedef char StateType;
        };
        #endif

        #ifdef __WSTL_CXX11__
        template<>
        struct __CharacterTraitsTypes<char16_t> {
            typedef char16_t CharacterType;
            typedef uint_least16_t IntegerType;
            typedef ptrdiff_t OffsetType;
            typedef size_t PositionType;
            typedef char StateType;
        };

        template<>
        struct __CharacterTraitsTypes<char32_t> {
            typedef char32_t CharacterType;
            typedef uint_least32_t IntegerType;
            typedef ptrdiff_t OffsetType;
            typedef size_t PositionType;
            typedef char StateType;
        };
        #endif
    }

    /// @brief Class that stores character traits and provides static methods for character operations
    /// @tparam T Character type
    /// @ingroup string
    /// @see https://en.cppreference.com/w/cpp/string/char_traits.html
    template<typename T>
    struct CharacterTraits : __private::__CharacterTraitsTypes<T> {
        typedef typename __private::__CharacterTraitsTypes<T>::CharacterType CharacterType;
        typedef typename __private::__CharacterTraitsTypes<T>::IntegerType IntegerType;
        typedef typename __private::__CharacterTraitsTypes<T>::OffsetType OffsetType;
        typedef typename __private::__CharacterTraitsTypes<T>::PositionType PositionType;
        typedef typename __private::__CharacterTraitsTypes<T>::StateType StateType;

        /// @brief Compares two characters for equality
        /// @param a First character
        /// @param b Second character
        static __WSTL_CONSTEXPR__ bool Equal(CharacterType a, CharacterType b) {
            return a == b;
        }

        /// @brief Compares two characters for less-than relation
        /// @param a First character
        /// @param b Second character
        static __WSTL_CONSTEXPR__ bool LessThan(CharacterType a, CharacterType b) {
            return a < b;
        }

        /// @brief Gets the length of a C-style string
        /// @param string C-style string pointer
        static __WSTL_CONSTEXPR14__ size_t Length(const CharacterType* string) {
            size_t count = 0;

            while(!Equal(*string, CharacterType(0))) {
                ++count;
                ++string;
            }

            return count;
        }

        /// @brief Assigns a character to a reference
        /// @param ref Reference to the character
        /// @param chr Character to assign
        static __WSTL_CONSTEXPR14__ void Assign(CharacterType& ref, CharacterType chr) {
            ref = chr;
        }

        /// @brief Assigns a character to a range of characters
        /// @param pointer Pointer to the start of the range
        /// @param count Number of characters in the range
        /// @param c Character to assign
        /// @return Pointer to the start of the range
        static __WSTL_CONSTEXPR14__ CharacterType* Assign(CharacterType* pointer, size_t count, CharacterType c) {
            if(pointer != NullPointer) for(size_t i = 0; i < count; ++i) Assign(pointer[i], c);
            return pointer;
        }

        /// @brief Moves a range of characters from source to destination, handling overlapping ranges
        /// @param destination Pointer to the destination range
        /// @param source Pointer to the source range
        /// @param count Number of characters to move
        /// @return Pointer to the destination range
        static __WSTL_CONSTEXPR14__ CharacterType* Move(CharacterType* destination, const CharacterType* source, size_t count) {
            if(destination < source) {
                for(size_t i = 0; i < count; ++i) Assign(destination[i], source[i]);
            }
            else if(destination > source) {
                while(count != 0U) {
                    --count;
                    Assign(destination[count], source[count]);
                }
            }

            return destination;
        }

        /// @brief Copies a range of characters from source to destination
        /// @param destination Pointer to the destination range
        /// @param source Pointer to the source range
        /// @param count Number of characters to copy
        /// @return Pointer to the destination range
        static __WSTL_CONSTEXPR14__ CharacterType* Copy(CharacterType* destination, const CharacterType* source, size_t count) {
            for(size_t i = 0; i < count; ++i) Assign(destination[i], source[i]);
            return destination;
        }

        /// @brief Compares two C-style strings for equality
        /// @param string1 First C-style string pointer
        /// @param string2 Second C-style string pointer
        /// @param count Maximum number of characters to compare
        /// @return `0` if equal, negative if `string1 < string2`, positive if `string1 > string2`
        static __WSTL_CONSTEXPR14__ int Compare(const CharacterType* string1, const CharacterType* string2, size_t count) {
            while(count && Equal(*string1, *string2)) {
                ++string1;
                ++string2;
                --count;
            }

            return int(ToIntegerType(*string1)) - int(ToIntegerType(*string2));
        }

        /// @brief Finds the first occurrence of a character in a range
        /// @param pointer Pointer to the start of the range
        /// @param count Number of characters in the range
        /// @param c Character to find
        /// @return Pointer to the first occurrence of the character, or `0` if not found
        static __WSTL_CONSTEXPR14__ const CharacterType* Find(const CharacterType* pointer, size_t count, const CharacterType& c) {
            for(size_t i = 0; i < count; ++i, ++pointer) if(Equal(*pointer, c)) return pointer;
            return NullPointer;
        }

        /// @brief Converts an integer to a character
        /// @param c Integer to convert
        static __WSTL_CONSTEXPR__ CharacterType ToCharacterType(IntegerType c) {
            return static_cast<CharacterType>(c);
        }
        
        /// @brief Converts a character to an integer
        /// @param c Character to convert
        static __WSTL_CONSTEXPR__ IntegerType ToIntegerType(CharacterType c) {
            return static_cast<IntegerType>(c);
        }

        /// @brief Compares two integers for equality
        /// @param c1 First integer
        /// @param c2 Second integer
        static __WSTL_CONSTEXPR__ CharacterType EqualsIntegerType(IntegerType c1, IntegerType c2) {
            return c1 == c2;
        }
        
        /// @brief Returns the end-of-file (EOF) value
        static __WSTL_CONSTEXPR__ IntegerType EOFValue() {
            return static_cast<IntegerType>(-1);
        }

        /// @brief Checks whether a character is not EOF
        /// @param e Integer to check
        static __WSTL_CONSTEXPR__ IntegerType NotEOFValue(IntegerType e) {
            return (e == EOFValue()) ? EOFValue() - 1 : e;
        }
    };

    namespace string {
        /// @brief Gets the length of a C-style string
        /// @param string C-style string pointer
        /// @ingroup string
        template<typename T>
        __WSTL_CONSTEXPR14__ size_t Length(const T* string) {
            return CharacterTraits<T>::Length(string);
        }

        /// @brief Compares two C-style strings for equality
        /// @param string1 First C-style string pointer
        /// @param string2 Second C-style string pointer
        /// @return `0` if equal, negative if `string1 < string2`, positive if `string1 > string2`
        /// @ingroup string
        template<typename T>
        __WSTL_CONSTEXPR14__ int Compare(const T* string1, const T* string2) {
            typedef CharacterTraits<T> Traits;

            while((!Traits::Equal(*string1, typename Traits::CharacterType(0)) && 
                !Traits::Equal(*string2, typename Traits::CharacterType(0))) && 
                Traits::Equal(*string1, *string2)) {
                ++string1;
                ++string2;
            }

            return int(Traits::ToIntegerType(*string1)) - int(Traits::ToIntegerType(*string2));
        }

        /// @brief Compares two C-style strings for equality up to `count` characters, stops at null terminator
        /// @param string1 First C-style string pointer
        /// @param string2 Second C-style string pointer
        /// @param count Number of characters to compare
        /// @return `0` if equal, negative if `string1 < string2`, positive if `string1 > string2`
        /// @ingroup string
        template<typename T>
        __WSTL_CONSTEXPR14__ int CompareInRange(const T* string1, const T* string2, size_t count) {
            typedef CharacterTraits<T> Traits;

            while(count && (!Traits::Equal(*string1, typename Traits::CharacterType(0)) && 
                !Traits::Equal(*string2, typename Traits::CharacterType(0))) && 
                Traits::Equal(*string1, *string2)) {
                ++string1;
                ++string2;
                --count;
            }

            return int(Traits::ToIntegerType(*string1)) - int(Traits::ToIntegerType(*string2));
        }

        /// @brief Copies a C-style string to a destination buffer
        /// @param destination Pointer to the destination buffer
        /// @param source Pointer to the source C-style string
        /// @return Pointer to the destination buffer
        /// @ingroup string
        template<typename T>
        __WSTL_CONSTEXPR14__ T* Copy(T* destination, const T* source) {
            typedef CharacterTraits<T> Traits;
            T* result = destination;
            
            while(!Traits::Equal(*source, typename Traits::CharacterType(0))) 
                Traits::Assign(*destination++, *source++);

            Traits::Assign(*destination, typename Traits::CharacterType(0));

            return result;
        }

        /// @brief Copies exactly `count` number of characters from source to destination buffer
        /// @param destination Pointer to the destination buffer
        /// @param source Pointer to the source buffer
        /// @param count Number of characters to copy
        /// @return Pointer to the destination buffer
        /// @ingroup string
        template<typename T>
        __WSTL_CONSTEXPR14__ T* CopyInRange(T* destination, const T* source, size_t count) {
            return CharacterTraits<T>::Copy(destination, source, count);
        }
    }
}

#endif
