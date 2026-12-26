// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for details.

#ifndef __WSTL_JENKINS_HPP__
#define __WSTL_JENKINS_HPP__

#include "../private/Platform.hpp"
#include "../private/ns/hash.hpp"
#include "../HasherBase.hpp"
#include "../private/Error.hpp"
#include "../StandardExceptions.hpp"
#include <stdint.h>


namespace wstl {
    namespace hash {
        /// @brief Jenkins hash function implementation
        /// @ingroup hash
        class Jenkins : public HasherBase<Jenkins, uint32_t, uint8_t> {
        private:
            typedef HasherBase<Jenkins, uint32_t, uint8_t> Base;

        public:
            typedef Base::HashType HashType;
            typedef Base::ValueType ValueType;

            /// @brief Default constructor
            __WSTL_CONSTEXPR14__ Jenkins() : Base() {
                Reset();
            }

            /// @brief Constructor that initializes the hasher with a range of values
            /// @param first The beginning of the range
            /// @param last The end of the range
            template<typename Iterator>
            __WSTL_CONSTEXPR14__ Jenkins(Iterator first, Iterator last) : Base(first, last) {
                Reset();
                this->Append(first, last);
            }

            /// @brief Resets the hasher to its initial state
            __WSTL_CONSTEXPR14__ void Reset() {
                this->m_Hash = 0;
            }

            /// @brief Pushes a value into the hasher
            /// @param value The value to be hashed
            /// @throws `LogicError` if the hasher is already finalized
            __WSTL_CONSTEXPR14__ void PushBack(ValueType value) {
                this->m_Hash += value;
                this->m_Hash += (this->m_Hash << 10U);
                this->m_Hash ^= (this->m_Hash >> 6U);
            }

        private:
            friend class HasherBase<Jenkins, uint32_t, uint8_t>;

            /// @brief Finalizes the hash value
            __WSTL_CONSTEXPR14__ HashType Finalize() const {
                HashType result = this->m_Hash;
                result += (result << 3U);
                result ^= (result >> 11U);
                result += (result << 15U);

                return result;
            }
        };
    }
}

#endif
