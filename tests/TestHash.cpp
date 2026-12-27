// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// This file is based on the Embedded Template Library (ETL)'s test_hash.cpp
// from https://github.com/ETLCPP/etl, licensed under the MIT License.
//
// Some tests have been adapted and extended by Artem Bezruchko (WardenHD)
// to improve coverage and match WardenSTL's implementation.
//
// Licensed under the MIT License. See LICENSE file for details.

#include <doctest.h>
#include <wstl/Hash.hpp>


enum TestEnum {
    TESTENUM_VALUE = 0x67
};

#if defined(__WSTL_CXX11__) && !defined(__WSTL_NO_64BIT_TYPES__)
enum class TestEnumClass : uint64_t {
    VALUE = 0x5A5A5A5A12345678U
};
#endif

TEST_SUITE("Hash") {
    TEST_CASE("Hash 1- to 4-byte trivial types") {
        // bool
        size_t result = wstl::Hash<bool>()(false);
        CHECK_EQ(result, 0);

        result = wstl::Hash<bool>()(true);
        CHECK_EQ(result, 1);

        // char
        result = wstl::Hash<char>()(0x30);
        CHECK_EQ(result, 0x30);

        // signed char
        result = wstl::Hash<signed char>()(0x30);
        CHECK_EQ(result, 0x30);

        // unsigned char
        result = wstl::Hash<unsigned char>()(0x30U);
        CHECK_EQ(result, 0x30U);

        // short
        result = wstl::Hash<short>()(0x7C00);
        CHECK_EQ(result, 0x7C00);

        // unsigned short
        result = wstl::Hash<unsigned short>()(0x7C00U);
        CHECK_EQ(result, 0x7C00U);

        // int
        result = wstl::Hash<int>()(0x7C007C00);
        CHECK_EQ(result, 0x7C007C00);

        // unsigned int
        result = wstl::Hash<unsigned int>()(0x7C007C00U);
        CHECK_EQ(result, 0x7C007C00U);

        // long
        result = wstl::Hash<long>()(0x7C007C00);
        CHECK_EQ(result, 0x7C007C00);

        // unsigned long
        result = wstl::Hash<unsigned long>()(0x7C007C00U);
        CHECK_EQ(result, 0x7C007C00U);
    }

    #ifndef __WSTL_NO_64BIT_TYPES__
    TEST_CASE("Hash 8-byte trivial types") {
        // long long
        long long value1 = 0x7C007C0012345678;
        size_t result1 = wstl::Hash<long long>()(value1);

        // unsigned long long
        unsigned long long value2 = 0x7C007C0012345678U;
        size_t result2 = wstl::Hash<unsigned long long>()(value2);

        if __WSTL_IF_CONSTEXPR__(sizeof(size_t) == sizeof(long long)) {
            CHECK_EQ(result1, 0x7C007C0012345678);
            CHECK_EQ(result2, 0x7C007C0012345678U);
        }
        else {
            wstl::hash::FNV1a_32 hasher1(reinterpret_cast<uint8_t*>(&value1), 
                reinterpret_cast<uint8_t*>(&value1) + sizeof(long long));

            wstl::hash::FNV1a_32 hasher2(reinterpret_cast<uint8_t*>(&value2), 
                reinterpret_cast<uint8_t*>(&value2) + sizeof(unsigned long long));

            CHECK_EQ((uint32_t) result1, hasher1.Value());
            CHECK_EQ((uint32_t) result1, hasher2.Value());
        }
    }
    #endif

    TEST_CASE("Hash float") {
        float value = 1.2345F;
        size_t result = wstl::Hash<float>()(value);
    
        if __WSTL_IF_CONSTEXPR__(sizeof(size_t) == sizeof(float)) {
            CHECK_EQ(result, 0x3F9E0419);
        }
        else {
            #ifndef __WSTL_NO_64BIT_TYPES__
            wstl::hash::FNV1a_64 hasher(reinterpret_cast<uint8_t*>(&value), 
                reinterpret_cast<uint8_t*>(&value) + sizeof(float));

            CHECK_EQ((uint64_t) result, hasher.Value());
            #else
            wstl::hash::FNV1a_32 hasher(reinterpret_cast<uint8_t*>(&value), 
                reinterpret_cast<uint8_t*>(&value) + sizeof(float));

            CHECK_EQ((uint32_t) result, hasher.Value());
            #endif
        }
    }

    TEST_CASE("Hash double") {
        double value = 1.2345;
        size_t result = wstl::Hash<double>()(value);

        // double is typically 8 bytes
        if __WSTL_IF_CONSTEXPR__(sizeof(size_t) == sizeof(double)) {
            CHECK_EQ(result, 0x3FF3C083126E978D);
        }
        else {
            wstl::hash::FNV1a_32 hasher(reinterpret_cast<uint8_t*>(&value), 
                reinterpret_cast<uint8_t*>(&value) + sizeof(double));

            CHECK_EQ((uint32_t) result, hasher.Value());
        }
    }

    TEST_CASE("Hash floating-point negative zero"){
        if(sizeof(float) == sizeof(size_t)) {
            wstl::Hash<float> hasher;
            CHECK_EQ(hasher(0.0F), hasher(-0.0F));
        }

        if(sizeof(double) == sizeof(size_t)) {
            wstl::Hash<double> hasher;
            CHECK_EQ(hasher(0.0), hasher(-0.0));
        }

        if (sizeof(long double) == sizeof(size_t)) {
            wstl::Hash<long double> hasher;
            CHECK_EQ(hasher(0.0L), hasher(-0.0L));
        }
    }

    TEST_CASE("Hash pointer") {
        int i = 0;

        CHECK_EQ(wstl::Hash<int*>()(&i), size_t(&i));
        CHECK_EQ(wstl::Hash<const int*>()(&i), size_t(&i));
    }
    
    TEST_CASE("Hash enum") {
        size_t result = wstl::Hash<TestEnum>()(TESTENUM_VALUE);
        CHECK_EQ(result, static_cast<size_t>(TESTENUM_VALUE));

        
        #if defined(__WSTL_CXX11__) && !defined(__WSTL_NO_64BIT_TYPES__)
        result = wstl::Hash<TestEnumClass>()(TestEnumClass::VALUE);
        CHECK_EQ(result, wstl::Hash<uint64_t>()(static_cast<uint64_t>(TestEnumClass::VALUE)));
        #endif
    }
}