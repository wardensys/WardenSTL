// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for full details.

#include <doctest.h>
#include <wstl/HasherBase.hpp>
#include <wstl/Array.hpp>
#include <algorithm>


template<typename T>
class TestHasher : public wstl::HasherBase<TestHasher<T>, T, uint8_t> {
private:
    typedef wstl::HasherBase<TestHasher, T, uint8_t> Base;

public:
    typedef typename Base::HashType HashType;
    typedef typename Base::ValueType ValueType;

    __WSTL_CONSTEXPR14__ TestHasher() : Base() {
        Reset();
    }

    template<typename Iterator>
    __WSTL_CONSTEXPR14__ TestHasher(Iterator first, Iterator last) : Base(first, last) {
        Reset();
        this->Append(first, last);
    }

    __WSTL_CONSTEXPR14__ void Reset() {
        this->m_Hash = 0;
    }

    __WSTL_CONSTEXPR14__ void PushBack(ValueType value) {
        this->m_Hash += value;
    }

private:
    friend class wstl::HasherBase<TestHasher, T, uint8_t>;

    __WSTL_CONSTEXPR14__ HashType Finalize() const {
        return this->m_Hash;
    }
};

TEST_SUITE("HasherBase") {
    TEST_CASE("Protected default constructor") {
        TestHasher<uint32_t> hasher;

        CHECK_EQ(hasher.Value(), 0);

        #ifdef __WSTL_CXX14__
        constexpr TestHasher<uint32_t> chasher;
        constexpr uint32_t val = chasher.Value();

        CHECK_EQ(val, 0);
        #endif

        // The following line should fail with a compilation error
        // TestHasher<int32_t> hasher2;
    }

    TEST_CASE("Protected range constructor") {
        uint8_t arr[] = {1, 2, 3, 4, 5};
        TestHasher<uint32_t> hasher(arr, arr + 5);

        CHECK_EQ(hasher.Value(), 15);

        #ifdef __WSTL_CXX14__
        constexpr uint8_t carr[] = {1, 2, 3, 4, 5};
        constexpr TestHasher<uint32_t> chasher(carr, carr + 5);
        constexpr uint32_t val = chasher.Value();

        CHECK_EQ(val, 15);
        #endif

        // The following lines should fail with a compilation error
        // int arr[] = {1, 2, 3, 4, 5};
        // TestHasher hasher(arr, arr + 5);
    }

    TEST_CASE("PushBack") {
        uint8_t arr[] = {1, 2, 3, 4, 5};
        TestHasher<uint32_t> hasher(arr, arr + 5);

        hasher.PushBack(12);
        CHECK_EQ(hasher.Value(), 27);

        wstl::HasherBase<TestHasher<uint32_t>, uint32_t, uint8_t>* ptr = &hasher;

        ptr->PushBack(10);
        CHECK_EQ(hasher.Value(), 37);
    }

    TEST_CASE("Append") {
        // With range
        uint8_t arr[] = {1, 2, 3, 4, 5};
        TestHasher<uint32_t> hasher;

        hasher.Append(arr, arr + 5);
        CHECK_EQ(hasher.Value(), 15);

        wstl::HasherBase<TestHasher<uint32_t>, uint32_t, uint8_t>* ptr = &hasher;

        ptr->Append(arr, arr + 5);
        CHECK_EQ(hasher.Value(), 30);

        // With container
        wstl::Array<uint8_t, 5> cont = {10, 20, 30, 40, 50};
        
        hasher.Append(cont);
        CHECK_EQ(hasher.Value(), 180);

        ptr->Append(cont);
        CHECK_EQ(hasher.Value(), 330);

        // The following lines should fail with a compilation error
        // uint8_t earr[] = {1, 2, 3, 4, 5};
        // hasher.Append(earr, earr + 5);
        // wstl::Array<int, 5> econt = {10, 20, 30, 40, 50};
        // hasher.Append(econt);
    }

    TEST_CASE("Reset") {
        TestHasher<uint32_t> hasher;

        hasher.PushBack(12);
        hasher.Reset();
        CHECK_EQ(hasher.Value(), 0);

        wstl::HasherBase<TestHasher<uint32_t>, uint32_t, uint8_t>* ptr = &hasher;

        ptr->PushBack(10);
        ptr->Reset();
        CHECK_EQ(hasher.Value(), 0);
    }

    TEST_CASE("Value") {
        TestHasher<uint32_t> hasher;
        CHECK_EQ(hasher.Value(), 0);

        hasher.PushBack(12);
        CHECK_EQ(hasher.Value(), 12);

        wstl::HasherBase<TestHasher<uint32_t>, uint32_t, uint8_t>* ptr = &hasher;

        ptr->PushBack(10);
        CHECK_EQ(ptr->Value(), 22);

        #ifdef __WSTL_CXX14__
        constexpr TestHasher<uint32_t> chasher;
        constexpr uint32_t val1 = chasher.Value();

        CHECK_EQ(val1, 0);
        #endif
    }

    TEST_CASE("Conversion operator") {
        TestHasher<uint32_t> hasher;
        CHECK_EQ((uint32_t) hasher, 0);

        hasher.PushBack(12);
        CHECK_EQ((uint32_t) hasher, 12);

        wstl::HasherBase<TestHasher<uint32_t>, uint32_t, uint8_t>* ptr = &hasher;

        ptr->PushBack(10);
        CHECK_EQ((uint32_t) *ptr, 22);

        #ifdef __WSTL_CXX14__
        constexpr TestHasher<uint32_t> chasher;
        constexpr uint32_t val1 = chasher;

        CHECK_EQ(val1, 0);
        #endif
    }

    TEST_CASE("Inserter") {
        uint8_t arr[] = {1, 2, 3, 4, 5};
        TestHasher<uint32_t> hasher;

        std::copy(arr, arr + 5, hasher.Inserter());
        CHECK_EQ(hasher.Value(), 15);

        wstl::HasherBase<TestHasher<uint32_t>, uint32_t, uint8_t>* ptr = &hasher;

        std::copy(arr, arr + 5, ptr->Inserter());
        CHECK_EQ(hasher.Value(), 30);
    }
}