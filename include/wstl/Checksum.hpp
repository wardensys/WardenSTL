// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for full details.

#ifndef __WSTL_CHECKSUM_HPP__
#define __WSTL_CHECKSUM_HPP__

#include "private/Platform.hpp"
#include "HasherBase.hpp"
#include "Bit.hpp"
#include <stdint.h>


/// @defgroup checksum Checksum
/// A set of checksum calculation templates
/// @ingroup maths

namespace wstl {
    // Standard checksum

    /// @brief A simple checksum class that calculates the sum of all elements
    /// @tparam T The type of the checksum value, must be unsigned integer type
    /// @ingroup checksum
    template<typename T>
    class Checksum : public HasherBase<Checksum<T>, T, uint8_t> {
    private:
        typedef HasherBase<Checksum<T>, T, uint8_t> Base;

    public:
        typedef typename Base::HashType HashType;
        typedef typename Base::ValueType ValueType;

        /// @brief Default constructor
        __WSTL_CONSTEXPR14__ Checksum() : Base() {
            Reset();
        }

        /// @brief Constructor that initializes the checksum with a range of elements
        /// @param first The beginning of the range
        /// @param last The end of the range
        template<typename Iterator>
        __WSTL_CONSTEXPR14__ Checksum(Iterator first, Iterator last) : Base(first, last) {
            Reset();
            this->Append(first, last);
        }

        /// @brief Resets the checksum to its initial state
        __WSTL_CONSTEXPR14__ void Reset() {
            this->m_Hash = 0;
        }

        /// @brief Pushes a value into the checksum
        /// @param value The value to be added to the checksum
        __WSTL_CONSTEXPR14__ void PushBack(ValueType value) {
            this->m_Hash += value;
        }

    private:
        friend class HasherBase<Checksum<T>, T, uint8_t>;

        /// @brief Finalizes the checksum calculation, does nothing
        __WSTL_CONSTEXPR14__ HashType Finalize() const {
            return this->m_Hash;
        }
    };

    // BSD checksum

    /// @brief Checksum implementation that uses BSD-style checksum calculation
    /// @tparam T The type of the checksum value, must be unsigned integer type
    /// @ingroup checksum
    template<typename T>
    class BSDChecksum : public HasherBase<BSDChecksum<T>, T, uint8_t> {
    private:
        typedef HasherBase<BSDChecksum<T>, T, uint8_t> Base;

    public:
        typedef typename Base::HashType HashType;
        typedef typename Base::ValueType ValueType;

        /// @brief Default constructor
        __WSTL_CONSTEXPR14__ BSDChecksum() : Base() {
            Reset();
        }

        /// @brief Constructor that initializes the checksum with a range of elements
        /// @param first The beginning of the range
        /// @param last The end of the range
        template<typename Iterator>
        __WSTL_CONSTEXPR14__ BSDChecksum(Iterator first, Iterator last) : Base(first, last) {
            Reset();
            this->Append(first, last);
        }

        /// @brief Resets the checksum to its initial state
        __WSTL_CONSTEXPR14__ void Reset() {
            this->m_Hash = 0;
        }

        /// @brief Pushes a value into the checksum
        /// @param value The value to be added to the checksum
        __WSTL_CONSTEXPR14__ void PushBack(ValueType value) {
            this->m_Hash = RotateRight(this->m_Hash, 1) + value;
        }

    private:
        friend class HasherBase<BSDChecksum<T>, T, uint8_t>;

        /// @brief Finalizes the checksum calculation, does nothing
        __WSTL_CONSTEXPR14__ HashType Finalize() const {
            return this->m_Hash;
        }
    };

    // XOR checksum

    /// @brief Simple XOR checksum implementation, outputs as a single byte
    /// @ingroup checksum
    class XORChecksum : public HasherBase<XORChecksum, uint8_t, uint8_t> {
    private:
        typedef HasherBase<XORChecksum, uint8_t, uint8_t> Base;

    public:
        typedef Base::HashType HashType;
        typedef Base::ValueType ValueType;

        /// @brief Default constructor
        __WSTL_CONSTEXPR14__ XORChecksum() : Base() {
            Reset();
        }

        /// @brief Constructor that initializes the checksum with a range of elements
        /// @param first The beginning of the range
        /// @param last The end of the range
        template<typename Iterator>
        __WSTL_CONSTEXPR14__ XORChecksum(Iterator first, Iterator last) : Base(first, last) {
            Reset();
            this->Append(first, last);
        }

        /// @brief Resets the checksum to its initial state
        __WSTL_CONSTEXPR14__ void Reset() {
            this->m_Hash = 0;
        }

        /// @brief Pushes a value into the checksum
        /// @param value The value to be added to the checksum
        __WSTL_CONSTEXPR14__ void PushBack(ValueType value) {
            this->m_Hash ^= value;
        }

    private:
        friend class HasherBase<XORChecksum, uint8_t, uint8_t>;

        /// @brief Finalizes the checksum calculation, does nothing
        __WSTL_CONSTEXPR14__ HashType Finalize() const {
            return this->m_Hash;
        }
    };

    // XOR rotate checksum

    /// @brief Simple XOR checksum implementation with bit rotation, outputs as a single byte
    /// @tparam T The type of the checksum value, must be unsigned integer type
    /// @ingroup checksum
    template<typename T>
    class XORRotateChecksum : public HasherBase<XORRotateChecksum<T>, T, uint8_t> {
    private:
        typedef HasherBase<XORRotateChecksum<T>, T, uint8_t> Base;

    public:
        typedef typename Base::HashType HashType;
        typedef typename Base::ValueType ValueType;

        /// @brief Default constructor
        __WSTL_CONSTEXPR14__ XORRotateChecksum() : Base() {
            Reset();
        }

        /// @brief Constructor that initializes the checksum with a range of elements
        /// @param first The beginning of the range
        /// @param last The end of the range
        template<typename Iterator>
        __WSTL_CONSTEXPR14__ XORRotateChecksum(Iterator first, Iterator last) : Base(first, last) {
            Reset();
            this->Append(first, last);
        }

        /// @brief Resets the checksum to its initial state
        __WSTL_CONSTEXPR14__ void Reset() {
            this->m_Hash = 0;
        }

        /// @brief Pushes a value into the checksum
        /// @param value The value to be added to the checksum
        __WSTL_CONSTEXPR14__ void PushBack(ValueType value) {
            this->m_Hash = RotateLeft(this->m_Hash, 1) ^ value;
        }

    private:
        friend class HasherBase<XORRotateChecksum<T>, T, uint8_t>;

        /// @brief Finalizes the checksum calculation, does nothing
        __WSTL_CONSTEXPR14__ HashType Finalize() const {
            return this->m_Hash;
        }
    };

    // Parity checksum

    /// @brief Simple parity checksum implementation that calculates the parity of all elements, outputs as a single byte
    /// @ingroup checksum
    class ParityChecksum : public HasherBase<ParityChecksum, uint8_t, uint8_t> {
    private:
        typedef HasherBase<ParityChecksum, uint8_t, uint8_t> Base;

    public:
        typedef Base::HashType HashType;
        typedef Base::ValueType ValueType;

        /// @brief Default constructor
        __WSTL_CONSTEXPR14__ ParityChecksum() : Base() {
            Reset();
        }

        /// @brief Constructor that initializes the checksum with a range of elements
        /// @param first The beginning of the range
        /// @param last The end of the range
        template<typename Iterator>
        __WSTL_CONSTEXPR14__ ParityChecksum(Iterator first, Iterator last) : Base(first, last) {
            Reset();
            this->Append(first, last);
        }

        /// @brief Resets the checksum to its initial state
        __WSTL_CONSTEXPR14__ void Reset() {
            this->m_Hash = 0;
        }

        /// @brief Pushes a value into the checksum
        /// @param value The value to be added to the checksum
        __WSTL_CONSTEXPR14__ void PushBack(ValueType value) {
            this->m_Hash ^= Parity(value);
        }

    private:
        friend class HasherBase<ParityChecksum, uint8_t, uint8_t>;

        /// @brief Finalizes the checksum calculation, does nothing
        __WSTL_CONSTEXPR14__ HashType Finalize() const {
            return this->m_Hash;
        }
    };
}

#endif
