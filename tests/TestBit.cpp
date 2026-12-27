// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for details.

#include <doctest.h>
#include <wstl/Bit.hpp>


struct BitStructTo {
    uint16_t A;
    uint16_t B;
};

struct BitStructFrom {
    uint32_t A;
};

enum TestFlags {
    FLAG_BIT1 = (1 << 0),
    FLAG_BIT2 = (1 << 1),
    FLAG_BIT3 = (1 << 2),
    FLAG_BIT4 = (1 << 3),
    FLAG_BIT5 = (1 << 4),
    FLAG_BIT6 = (1 << 5),
    FLAG_BIT7 = (1 << 6),
    FLAG_BIT8 = (1 << 7)
};

TEST_SUITE("Bit") {
    TEST_CASE("BitCast") {
        // Integral
        int32_t i1 = 0x12123434;
        uint32_t ui1 = wstl::BitCast<uint32_t>(i1);
        CHECK_EQ(ui1, i1);

        i1 = -1212343456;
        ui1 = wstl::BitCast<uint32_t>(i1);
        CHECK_EQ(static_cast<int32_t>(ui1), i1);

        // Different types
        BitStructFrom s1 = {0x12345678};
        BitStructTo s2;

        s2 = wstl::BitCast<BitStructTo>(s1);

        #if __WSTL_NATIVE_ENDIAN__ == __WSTL_LITTLE_ENDIAN__
        CHECK_EQ(s2.A, 0x5678);
        CHECK_EQ(s2.B, 0x1234);
        #else
        CHECK_EQ(s2.A, 0x1234);
        CHECK_EQ(s2.B, 0x5678);
        #endif
    }

    TEST_CASE("ByteSwap") {
        // 1-byte
        CHECK_EQ(wstl::ByteSwap(uint8_t(0x12)), uint8_t(0x12));

        CHECK_EQ((wstl::compile::ByteSwap<uint8_t, 0x12>::Value), uint8_t(0x12));

        #ifdef __WSTL_CXX14__
        constexpr uint8_t v1 = wstl::ByteSwap(uint8_t(0x67));
        CHECK_EQ(v1, uint8_t(0x67));
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::ByteSwap(uint16_t(0x1234)), uint16_t(0x3412));

        CHECK_EQ((wstl::compile::ByteSwap<uint16_t, 0x1234>::Value), uint16_t(0x3412));

        #ifdef __WSTL_CXX14__
        constexpr uint16_t v2 = wstl::ByteSwap(uint16_t(0x6769));
        CHECK_EQ(v2, uint16_t(0x6967));
        #endif

        // 4-byte
        CHECK_EQ(wstl::ByteSwap(uint32_t(0x12345678)), uint32_t(0x78563412));

        CHECK_EQ((wstl::compile::ByteSwap<uint32_t, 0x12345678>::Value), uint32_t(0x78563412));

        #ifdef __WSTL_CXX14__
        constexpr uint32_t v4 = wstl::ByteSwap(uint32_t(0x12123434));
        CHECK_EQ(v4, uint32_t(0x34341212));
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::ByteSwap(uint64_t(0x1234567812345678)), uint64_t(0x7856341278563412));

        CHECK_EQ((wstl::compile::ByteSwap<uint64_t, 0x1234567812345678>::Value), uint64_t(0x7856341278563412));

        #ifdef __WSTL_CXX14__
        constexpr uint64_t v8 = wstl::ByteSwap(uint64_t(0x1234123456785678));
        CHECK_EQ(v8, uint64_t(0x7856785634123412));
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::ByteSwap((int8_t) 1);
        // wstl::ByteSwap((int16_t) 1);
        // wstl::ByteSwap((int32_t) 1);
        // wstl::ByteSwap((int64_t) 1);
        // wstl::compile::ByteSwap<int8_t, 1>::Value;
        // wstl::compile::ByteSwap<int16_t, 1>::Value;
        // wstl::compile::ByteSwap<int32_t, 1>::Value;
        // wstl::compile::ByteSwap<int64_t, 1>::Value;
    }

    TEST_CASE("ToEndian") {
        CHECK_EQ(wstl::ToEndian<wstl::Endian::LITTLE>((uint8_t) 0x55U), (uint8_t) 0x55U);
        CHECK_EQ(wstl::ToEndian<wstl::Endian::BIG>((uint8_t) 0x55U), (uint8_t) 0x55U);

        if __WSTL_IF_CONSTEXPR__(wstl::Endian::NATIVE == wstl::Endian::LITTLE) {
            CHECK_EQ(wstl::ToEndian<wstl::Endian::LITTLE>((uint16_t) 0x55AAU), (uint16_t) 0x55AAU);
            CHECK_EQ(wstl::ToEndian<wstl::Endian::BIG>((uint16_t) 0x55AAU), (uint16_t) 0xAA55U);

            CHECK_EQ(wstl::ToEndian<wstl::Endian::LITTLE>((uint32_t) 0x000055AAU), (uint32_t) 0x000055AAU);
            CHECK_EQ(wstl::ToEndian<wstl::Endian::BIG>((uint32_t) 0x000055AAU), (uint32_t) 0xAA550000U);

            #ifndef __WSTL_NO_64BIT_TYPES__
            CHECK_EQ(wstl::ToEndian<wstl::Endian::LITTLE>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0x0000000055AA55AAU);
            CHECK_EQ(wstl::ToEndian<wstl::Endian::BIG>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0xAA55AA5500000000U);
            #endif
        }
        else {
            CHECK_EQ(wstl::ToEndian<wstl::Endian::LITTLE>((uint16_t) 0x55AAU), (uint16_t) 0xAA55U);
            CHECK_EQ(wstl::ToEndian<wstl::Endian::BIG>((uint16_t) 0x55AAU), (uint16_t) 0x55AAU);

            CHECK_EQ(wstl::ToEndian<wstl::Endian::LITTLE>((uint32_t) 0x000055AAU), (uint32_t) 0xAA550000U);
            CHECK_EQ(wstl::ToEndian<wstl::Endian::BIG>((uint32_t) 0x000055AAU), (uint32_t) 0x000055AAU);

            #ifndef __WSTL_NO_64BIT_TYPES__
            CHECK_EQ(wstl::ToEndian<wstl::Endian::LITTLE>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0xAA55AA5500000000U);
            CHECK_EQ(wstl::ToEndian<wstl::Endian::BIG>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0x0000000055AA55AAU);
            #endif
        }
    }

    TEST_CASE("FromEndian") {
        CHECK_EQ(wstl::FromEndian<wstl::Endian::LITTLE>((uint8_t) 0x55U), (uint8_t) 0x55U);
        CHECK_EQ(wstl::FromEndian<wstl::Endian::BIG>((uint8_t) 0x55U), (uint8_t) 0x55U);

        if __WSTL_IF_CONSTEXPR__(wstl::Endian::NATIVE == wstl::Endian::LITTLE) {
            CHECK_EQ(wstl::FromEndian<wstl::Endian::LITTLE>((uint16_t) 0x55AAU), (uint16_t) 0x55AAU);
            CHECK_EQ(wstl::FromEndian<wstl::Endian::BIG>((uint16_t) 0x55AAU), (uint16_t) 0xAA55U);

            CHECK_EQ(wstl::FromEndian<wstl::Endian::LITTLE>((uint32_t) 0x000055AAU), (uint32_t) 0x000055AAU);
            CHECK_EQ(wstl::FromEndian<wstl::Endian::BIG>((uint32_t) 0x000055AAU), (uint32_t) 0xAA550000U);

            #ifndef __WSTL_NO_64BIT_TYPES__
            CHECK_EQ(wstl::FromEndian<wstl::Endian::LITTLE>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0x0000000055AA55AAU);
            CHECK_EQ(wstl::FromEndian<wstl::Endian::BIG>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0xAA55AA5500000000U);
            #endif
        }
        else {
            CHECK_EQ(wstl::FromEndian<wstl::Endian::LITTLE>((uint16_t) 0x55AAU), (uint16_t) 0xAA55U);
            CHECK_EQ(wstl::FromEndian<wstl::Endian::BIG>((uint16_t) 0x55AAU), (uint16_t) 0x55AAU);

            CHECK_EQ(wstl::FromEndian<wstl::Endian::LITTLE>((uint32_t) 0x000055AAU), (uint32_t) 0xAA550000U);
            CHECK_EQ(wstl::FromEndian<wstl::Endian::BIG>((uint32_t) 0x000055AAU), (uint32_t) 0x000055AAU);

            #ifndef __WSTL_NO_64BIT_TYPES__
            CHECK_EQ(wstl::FromEndian<wstl::Endian::LITTLE>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0xAA55AA5500000000U);
            CHECK_EQ(wstl::FromEndian<wstl::Endian::BIG>((uint64_t) 0x0000000055AA55AAU), (uint64_t) 0x0000000055AA55AAU);
            #endif
        }
    }

    TEST_CASE("HasSingleBit") {
        // 1-byte
        CHECK(wstl::HasSingleBit((uint8_t) 0x80));
        CHECK_FALSE(wstl::HasSingleBit((uint8_t) 0));
        CHECK_FALSE(wstl::HasSingleBit((uint8_t) 67));

        CHECK((wstl::compile::HasSingleBit<uint8_t, 0x80>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint8_t, 0>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint8_t, 67>::Value));

        #ifdef __WSTL_CXX11__
        constexpr bool h1 = wstl::HasSingleBit((uint8_t) 67);
        CHECK_FALSE(h1);
        #endif

        // 2-byte
        CHECK(wstl::HasSingleBit((uint16_t) 0x8000));
        CHECK_FALSE(wstl::HasSingleBit((uint16_t) 0));
        CHECK_FALSE(wstl::HasSingleBit((uint16_t) 10434));

        CHECK((wstl::compile::HasSingleBit<uint16_t, 0x8000>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint16_t, 0>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint16_t, 10434>::Value));

        #ifdef __WSTL_CXX11__
        constexpr bool h2 = wstl::HasSingleBit((uint16_t) 10434);
        CHECK_FALSE(h2);
        #endif

        // 4-byte
        CHECK(wstl::HasSingleBit((uint32_t) 0x80000000));
        CHECK_FALSE(wstl::HasSingleBit((uint32_t) 0));
        CHECK_FALSE(wstl::HasSingleBit((uint32_t) 17834222));

        CHECK((wstl::compile::HasSingleBit<uint32_t, 0x80000000>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint32_t, 0>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint32_t, 17834222>::Value));

        #ifdef __WSTL_CXX11__
        constexpr bool h4 = wstl::HasSingleBit((uint32_t) 17834222);
        CHECK_FALSE(h4);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK(wstl::HasSingleBit((uint64_t) 0x8000000000000000));
        CHECK_FALSE(wstl::HasSingleBit((uint64_t) 0));
        CHECK_FALSE(wstl::HasSingleBit((uint64_t) 100000000001));

        CHECK((wstl::compile::HasSingleBit<uint64_t, 0x8000000000000000>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint64_t, 0>::Value));
        CHECK_FALSE((wstl::compile::HasSingleBit<uint64_t, 100000000001>::Value));

        #ifdef __WSTL_CXX11__
        constexpr bool h8 = wstl::HasSingleBit((uint64_t) 100000000001);
        CHECK_FALSE(h8);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::HasSingleBit((int8_t) 1);
        // wstl::HasSingleBit((int16_t) 1);
        // wstl::HasSingleBit((int32_t) 1);
        // wstl::HasSingleBit((int64_t) 1);
        // wstl::compile::HasSingleBit<int8_t, 1>::Value;
        // wstl::compile::HasSingleBit<int16_t, 1>::Value;
        // wstl::compile::HasSingleBit<int32_t, 1>::Value;
        // wstl::compile::HasSingleBit<int64_t, 1>::Value;
    }

    TEST_CASE("CountLeftZero") {
        // 1-byte
        CHECK_EQ(wstl::CountLeftZero((uint8_t) 0x00), 8);
        CHECK_EQ(wstl::CountLeftZero((uint8_t) 0x80), 0);
        CHECK_EQ(wstl::CountLeftZero((uint8_t) 0xFF), 0);
        CHECK_EQ(wstl::CountLeftZero((uint8_t) 0x40), 1);
        CHECK_EQ(wstl::CountLeftZero((uint8_t) 0x0F), 4);
        CHECK_EQ(wstl::CountLeftZero((uint8_t) 0x01), 7);
        CHECK_EQ(wstl::CountLeftZero((uint8_t) 0x0B), 4);

        CHECK_EQ((wstl::compile::CountLeftZero<uint8_t, 0x00>::Value), 8);
        CHECK_EQ((wstl::compile::CountLeftZero<uint8_t, 0x80>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint8_t, 0xFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint8_t, 0x40>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftZero<uint8_t, 0x0F>::Value), 4);
        CHECK_EQ((wstl::compile::CountLeftZero<uint8_t, 0x01>::Value), 7);
        CHECK_EQ((wstl::compile::CountLeftZero<uint8_t, 0x0B>::Value), 4);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v1 = wstl::CountLeftZero(uint8_t(0x0B));
        CHECK_EQ(v1, 4);
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::CountLeftZero((uint16_t) 0x0000), 16);
        CHECK_EQ(wstl::CountLeftZero((uint16_t) 0x8000), 0);
        CHECK_EQ(wstl::CountLeftZero((uint16_t) 0xFFFF), 0);
        CHECK_EQ(wstl::CountLeftZero((uint16_t) 0x4000), 1);
        CHECK_EQ(wstl::CountLeftZero((uint16_t) 0x00FF), 8);
        CHECK_EQ(wstl::CountLeftZero((uint16_t) 0x0001), 15);
        CHECK_EQ(wstl::CountLeftZero((uint16_t) 0x05B7), 5);

        CHECK_EQ((wstl::compile::CountLeftZero<uint16_t, 0x0000>::Value), 16);
        CHECK_EQ((wstl::compile::CountLeftZero<uint16_t, 0x8000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint16_t, 0xFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint16_t, 0x4000>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftZero<uint16_t, 0x00FF>::Value), 8);
        CHECK_EQ((wstl::compile::CountLeftZero<uint16_t, 0x0001>::Value), 15);
        CHECK_EQ((wstl::compile::CountLeftZero<uint16_t, 0x05B7>::Value), 5);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v2 = wstl::CountLeftZero(uint16_t(0x05B7));
        CHECK_EQ(v2, 5);
        #endif

        // 4-byte
        CHECK_EQ((wstl::compile::CountLeftZero<uint32_t, 0x00000000>::Value), 32);
        CHECK_EQ((wstl::compile::CountLeftZero<uint32_t, 0x80000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint32_t, 0xFFFFFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint32_t, 0x40000000>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftZero<uint32_t, 0x0000FFFF>::Value), 16);
        CHECK_EQ((wstl::compile::CountLeftZero<uint32_t, 0x00000001>::Value), 31);
        CHECK_EQ((wstl::compile::CountLeftZero<uint32_t, 0x05B71234>::Value), 5);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v4 = wstl::CountLeftZero(uint32_t(0x05B71234));
        CHECK_EQ(v4, 5);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::CountLeftZero((uint64_t) 0x0000000000000000), 64);
        CHECK_EQ(wstl::CountLeftZero((uint64_t) 0x8000000000000000), 0);
        CHECK_EQ(wstl::CountLeftZero((uint64_t) 0xFFFFFFFFFFFFFFFF), 0);
        CHECK_EQ(wstl::CountLeftZero((uint64_t) 0x4000000000000000), 1);
        CHECK_EQ(wstl::CountLeftZero((uint64_t) 0x00000000FFFFFFFF), 32);
        CHECK_EQ(wstl::CountLeftZero((uint64_t) 0x0000000000000001), 63);
        CHECK_EQ(wstl::CountLeftZero((uint64_t) 0x05B7123405B71234), 5);

        CHECK_EQ((wstl::compile::CountLeftZero<uint64_t, 0x0000000000000000>::Value), 64);
        CHECK_EQ((wstl::compile::CountLeftZero<uint64_t, 0x8000000000000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftZero<uint64_t, 0x4000000000000000>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftZero<uint64_t, 0x00000000FFFFFFFF>::Value), 32);
        CHECK_EQ((wstl::compile::CountLeftZero<uint64_t, 0x0000000000000001>::Value), 63);
        CHECK_EQ((wstl::compile::CountLeftZero<uint64_t, 0x05B7123405B71234>::Value), 5);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v8 = wstl::CountLeftZero(uint64_t(0x05B7123405B71234));
        CHECK_EQ(v8, 5);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::CountLeftZero((int8_t) 1);
        // wstl::CountLeftZero((int16_t) 1);
        // wstl::CountLeftZero((int32_t) 1);
        // wstl::CountLeftZero((int64_t) 1);
        // wstl::compile::CountLeftZero<int8_t, 1>::Value;
        // wstl::compile::CountLeftZero<int16_t, 1>::Value;
        // wstl::compile::CountLeftZero<int32_t, 1>::Value;
        // wstl::compile::CountLeftZero<int64_t, 1>::Value;
    }

    TEST_CASE("CountRightZero") {
        // 1-byte
        CHECK_EQ(wstl::CountRightZero((uint8_t) 0x00), 8);
        CHECK_EQ(wstl::CountRightZero((uint8_t) 0x01), 0);
        CHECK_EQ(wstl::CountRightZero((uint8_t) 0xFF), 0);
        CHECK_EQ(wstl::CountRightZero((uint8_t) 0x02), 1);
        CHECK_EQ(wstl::CountRightZero((uint8_t) 0xF0), 4);
        CHECK_EQ(wstl::CountRightZero((uint8_t) 0x80), 7);
        CHECK_EQ(wstl::CountRightZero((uint8_t) 0xD0), 4);

        CHECK_EQ((wstl::compile::CountRightZero<uint8_t, 0x00>::Value), 8);
        CHECK_EQ((wstl::compile::CountRightZero<uint8_t, 0x01>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint8_t, 0xFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint8_t, 0x02>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightZero<uint8_t, 0xF0>::Value), 4);
        CHECK_EQ((wstl::compile::CountRightZero<uint8_t, 0x80>::Value), 7);
        CHECK_EQ((wstl::compile::CountRightZero<uint8_t, 0xD0>::Value), 4);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v1 = wstl::CountRightZero(uint8_t(0xD0));
        CHECK_EQ(v1, 4);
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::CountRightZero((uint16_t) 0x0000), 16);
        CHECK_EQ(wstl::CountRightZero((uint16_t) 0x0001), 0);
        CHECK_EQ(wstl::CountRightZero((uint16_t) 0xFFFF), 0);
        CHECK_EQ(wstl::CountRightZero((uint16_t) 0x0002), 1);
        CHECK_EQ(wstl::CountRightZero((uint16_t) 0xFF00), 8);
        CHECK_EQ(wstl::CountRightZero((uint16_t) 0x8000), 15);
        CHECK_EQ(wstl::CountRightZero((uint16_t) 0x7A5C), 2);

        CHECK_EQ((wstl::compile::CountRightZero<uint16_t, 0x0000>::Value), 16);
        CHECK_EQ((wstl::compile::CountRightZero<uint16_t, 0x0001>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint16_t, 0xFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint16_t, 0x0002>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightZero<uint16_t, 0xFF00>::Value), 8);
        CHECK_EQ((wstl::compile::CountRightZero<uint16_t, 0x8000>::Value), 15);
        CHECK_EQ((wstl::compile::CountRightZero<uint16_t, 0x7A5C>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v2 = wstl::CountRightZero(uint16_t(0x7A5C));
        CHECK_EQ(v2, 2);
        #endif

        // 4-byte
        CHECK_EQ(wstl::CountRightZero((uint32_t) 0x00000000), 32);
        CHECK_EQ(wstl::CountRightZero((uint32_t) 0x00000001), 0);
        CHECK_EQ(wstl::CountRightZero((uint32_t) 0xFFFFFFFF), 0);
        CHECK_EQ(wstl::CountRightZero((uint32_t) 0x00000002), 1);
        CHECK_EQ(wstl::CountRightZero((uint32_t) 0xFFFF0000), 16);
        CHECK_EQ(wstl::CountRightZero((uint32_t) 0x80000000), 31);
        CHECK_EQ(wstl::CountRightZero((uint32_t) 0x7A5D1234), 2);

        CHECK_EQ((wstl::compile::CountRightZero<uint32_t, 0x00000000>::Value), 32);
        CHECK_EQ((wstl::compile::CountRightZero<uint32_t, 0x00000001>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint32_t, 0xFFFFFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint32_t, 0x00000002>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightZero<uint32_t, 0xFFFF0000>::Value), 16);
        CHECK_EQ((wstl::compile::CountRightZero<uint32_t, 0x80000000>::Value), 31);
        CHECK_EQ((wstl::compile::CountRightZero<uint32_t, 0x7A5D1234>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v4 = wstl::CountRightZero(uint32_t(0x7A5D1234));
        CHECK_EQ(v4, 2);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::CountRightZero((uint64_t) 0x0000000000000000), 64);
        CHECK_EQ(wstl::CountRightZero((uint64_t) 0x0000000000000001), 0);
        CHECK_EQ(wstl::CountRightZero((uint64_t) 0xFFFFFFFFFFFFFFFF), 0);
        CHECK_EQ(wstl::CountRightZero((uint64_t) 0x0000000000000002), 1);
        CHECK_EQ(wstl::CountRightZero((uint64_t) 0xFFFFFFFF00000000), 32);
        CHECK_EQ(wstl::CountRightZero((uint64_t) 0x8000000000000000), 63);
        CHECK_EQ(wstl::CountRightZero((uint64_t) 0x7A5D12347A5D1234), 2);

        CHECK_EQ((wstl::compile::CountRightZero<uint64_t, 0x0000000000000000>::Value), 64);
        CHECK_EQ((wstl::compile::CountRightZero<uint64_t, 0x0000000000000001>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightZero<uint64_t, 0x0000000000000002>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightZero<uint64_t, 0xFFFFFFFF00000000>::Value), 32);
        CHECK_EQ((wstl::compile::CountRightZero<uint64_t, 0x8000000000000000>::Value), 63);
        CHECK_EQ((wstl::compile::CountRightZero<uint64_t, 0x7A5D12347A5D1234>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v8 = wstl::CountRightZero(uint64_t(0x7A5D12347A5D1234));
        CHECK_EQ(v8, 2);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::CountRightZero((int8_t) 1);
        // wstl::CountRightZero((int16_t) 1);
        // wstl::CountRightZero((int32_t) 1);
        // wstl::CountRightZero((int64_t) 1);
        // wstl::compile::CountRightZero<int8_t, 1>::Value;
        // wstl::compile::CountRightZero<int16_t, 1>::Value;
        // wstl::compile::CountRightZero<int32_t, 1>::Value;
        // wstl::compile::CountRightZero<int64_t, 1>::Value;
    }

    TEST_CASE("CountLeftOne") {
        // 1-byte
        CHECK_EQ(wstl::CountLeftOne((uint8_t) 0x00), 0);
        CHECK_EQ(wstl::CountLeftOne((uint8_t) 0xFF), 8);
        CHECK_EQ(wstl::CountLeftOne((uint8_t) 0x40), 0);
        CHECK_EQ(wstl::CountLeftOne((uint8_t) 0xBF), 1);
        CHECK_EQ(wstl::CountLeftOne((uint8_t) 0xF0), 4);
        CHECK_EQ(wstl::CountLeftOne((uint8_t) 0xFE), 7);
        CHECK_EQ(wstl::CountLeftOne((uint8_t) 0xD7), 2);

        CHECK_EQ((wstl::compile::CountLeftOne<uint8_t, 0x00>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint8_t, 0xFF>::Value), 8);
        CHECK_EQ((wstl::compile::CountLeftOne<uint8_t, 0x40>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint8_t, 0xBF>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftOne<uint8_t, 0xF0>::Value), 4);
        CHECK_EQ((wstl::compile::CountLeftOne<uint8_t, 0xFE>::Value), 7);
        CHECK_EQ((wstl::compile::CountLeftOne<uint8_t, 0xD7>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v1 = wstl::CountLeftOne(uint8_t(0xD7));
        CHECK_EQ(v1, 2);
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::CountLeftOne((uint16_t) 0x0000), 0);
        CHECK_EQ(wstl::CountLeftOne((uint16_t) 0xFFFF), 16);
        CHECK_EQ(wstl::CountLeftOne((uint16_t) 0x4000), 0);
        CHECK_EQ(wstl::CountLeftOne((uint16_t) 0xBFFF), 1);
        CHECK_EQ(wstl::CountLeftOne((uint16_t) 0xFF00), 8);
        CHECK_EQ(wstl::CountLeftOne((uint16_t) 0xFFFE), 15);
        CHECK_EQ(wstl::CountLeftOne((uint16_t) 0xD7B4), 2);

        CHECK_EQ((wstl::compile::CountLeftOne<uint16_t, 0x0000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint16_t, 0xFFFF>::Value), 16);
        CHECK_EQ((wstl::compile::CountLeftOne<uint16_t, 0x4000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint16_t, 0xBFFF>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftOne<uint16_t, 0xFF00>::Value), 8);
        CHECK_EQ((wstl::compile::CountLeftOne<uint16_t, 0xFFFE>::Value), 15);
        CHECK_EQ((wstl::compile::CountLeftOne<uint16_t, 0xD7B4>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v2 = wstl::CountLeftOne(uint16_t(0xD7B4));
        CHECK_EQ(v2, 2);
        #endif

        // 4-byte
        CHECK_EQ(wstl::CountLeftOne((uint32_t) 0x00000000), 0);
        CHECK_EQ(wstl::CountLeftOne((uint32_t) 0xFFFFFFFF), 32);
        CHECK_EQ(wstl::CountLeftOne((uint32_t) 0x40000000), 0);
        CHECK_EQ(wstl::CountLeftOne((uint32_t) 0xBFFFFFFF), 1);
        CHECK_EQ(wstl::CountLeftOne((uint32_t) 0xFFFF0000), 16);
        CHECK_EQ(wstl::CountLeftOne((uint32_t) 0xFFFFFFFE), 31);
        CHECK_EQ(wstl::CountLeftOne((uint32_t) 0xD7B41234), 2);

        CHECK_EQ((wstl::compile::CountLeftOne<uint32_t, 0x00000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint32_t, 0xFFFFFFFF>::Value), 32);
        CHECK_EQ((wstl::compile::CountLeftOne<uint32_t, 0x40000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint32_t, 0xBFFFFFFF>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftOne<uint32_t, 0xFFFF0000>::Value), 16);
        CHECK_EQ((wstl::compile::CountLeftOne<uint32_t, 0xFFFFFFFE>::Value), 31);
        CHECK_EQ((wstl::compile::CountLeftOne<uint32_t, 0xD7B41234>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v4 = wstl::CountLeftOne(uint32_t(0xD7B41234));
        CHECK_EQ(v4, 2);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::CountLeftOne((uint64_t) 0x0000000000000000), 0);
        CHECK_EQ(wstl::CountLeftOne((uint64_t) 0xFFFFFFFFFFFFFFFF), 64);
        CHECK_EQ(wstl::CountLeftOne((uint64_t) 0x4000000000000000), 0);
        CHECK_EQ(wstl::CountLeftOne((uint64_t) 0xBFFFFFFFFFFFFFFF), 1);
        CHECK_EQ(wstl::CountLeftOne((uint64_t) 0xFFFFFFFF00000000), 32);
        CHECK_EQ(wstl::CountLeftOne((uint64_t) 0xFFFFFFFFFFFFFFFE), 63);
        CHECK_EQ(wstl::CountLeftOne((uint64_t) 0xD7B41234D7B41234), 2);

        CHECK_EQ((wstl::compile::CountLeftOne<uint64_t, 0x0000000000000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 64);
        CHECK_EQ((wstl::compile::CountLeftOne<uint64_t, 0x4000000000000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountLeftOne<uint64_t, 0xBFFFFFFFFFFFFFFF>::Value), 1);
        CHECK_EQ((wstl::compile::CountLeftOne<uint64_t, 0xFFFFFFFF00000000>::Value), 32);
        CHECK_EQ((wstl::compile::CountLeftOne<uint64_t, 0xFFFFFFFFFFFFFFFE>::Value), 63);
        CHECK_EQ((wstl::compile::CountLeftOne<uint64_t, 0xD7B41234D7B41234>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v8 = wstl::CountLeftOne(uint64_t(0xD7B41234D7B41234));
        CHECK_EQ(v8, 2);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::CountLeftOne((int8_t) 1);
        // wstl::CountLeftOne((int16_t) 1);
        // wstl::CountLeftOne((int32_t) 1);
        // wstl::CountLeftOne((int64_t) 1);
        // wstl::compile::CountLeftOne<int8_t, 1>::Value;
        // wstl::compile::CountLeftOne<int16_t, 1>::Value;
        // wstl::compile::CountLeftOne<int32_t, 1>::Value;
        // wstl::compile::CountLeftOne<int64_t, 1>::Value;
    }

    TEST_CASE("CountRightOne") {
        // 1-byte
        CHECK_EQ(wstl::CountRightOne((uint8_t) 0x00), 0);
        CHECK_EQ(wstl::CountRightOne((uint8_t) 0xFF), 8);
        CHECK_EQ(wstl::CountRightOne((uint8_t) 0xFE), 0);
        CHECK_EQ(wstl::CountRightOne((uint8_t) 0xFD), 1);
        CHECK_EQ(wstl::CountRightOne((uint8_t) 0x0F), 4);
        CHECK_EQ(wstl::CountRightOne((uint8_t) 0x7F), 7);
        CHECK_EQ(wstl::CountRightOne((uint8_t) 0x27), 3);

        CHECK_EQ((wstl::compile::CountRightOne<uint8_t, 0x00>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint8_t, 0xFF>::Value), 8);
        CHECK_EQ((wstl::compile::CountRightOne<uint8_t, 0xFE>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint8_t, 0xFD>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightOne<uint8_t, 0x0F>::Value), 4);
        CHECK_EQ((wstl::compile::CountRightOne<uint8_t, 0x7F>::Value), 7);
        CHECK_EQ((wstl::compile::CountRightOne<uint8_t, 0x27>::Value), 3);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v1 = wstl::CountRightOne(uint8_t(0x27));
        CHECK_EQ(v1, 3);
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::CountRightOne((uint16_t) 0x0000), 0);
        CHECK_EQ(wstl::CountRightOne((uint16_t) 0xFFFF), 16);
        CHECK_EQ(wstl::CountRightOne((uint16_t) 0xFFFE), 0);
        CHECK_EQ(wstl::CountRightOne((uint16_t) 0xFFFD), 1);
        CHECK_EQ(wstl::CountRightOne((uint16_t) 0x000F), 4);
        CHECK_EQ(wstl::CountRightOne((uint16_t) 0x7FFF), 15);
        CHECK_EQ(wstl::CountRightOne((uint16_t) 0x7A5B), 2);

        CHECK_EQ((wstl::compile::CountRightOne<uint16_t, 0x0000>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint16_t, 0xFFFF>::Value), 16);
        CHECK_EQ((wstl::compile::CountRightOne<uint16_t, 0xFFFE>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint16_t, 0xFFFD>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightOne<uint16_t, 0x000F>::Value), 4);
        CHECK_EQ((wstl::compile::CountRightOne<uint16_t, 0x7FFF>::Value), 15);
        CHECK_EQ((wstl::compile::CountRightOne<uint16_t, 0x7A5B>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v2 = wstl::CountRightOne(uint16_t(0x7A5B));
        CHECK_EQ(v2, 2);
        #endif

        // 4-byte
        CHECK_EQ(wstl::CountRightOne((uint32_t) 0x00000000), 0);
        CHECK_EQ(wstl::CountRightOne((uint32_t) 0xFFFFFFFF), 32);
        CHECK_EQ(wstl::CountRightOne((uint32_t) 0xFFFFFFFE), 0);
        CHECK_EQ(wstl::CountRightOne((uint32_t) 0xFFFFFFFD), 1);
        CHECK_EQ(wstl::CountRightOne((uint32_t) 0x0000000F), 4);
        CHECK_EQ(wstl::CountRightOne((uint32_t) 0x7FFFFFFF), 31);
        CHECK_EQ(wstl::CountRightOne((uint32_t) 0x7A5B123B), 2);

        CHECK_EQ((wstl::compile::CountRightOne<uint32_t, 0x00000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint32_t, 0xFFFFFFFF>::Value), 32);
        CHECK_EQ((wstl::compile::CountRightOne<uint32_t, 0xFFFFFFFE>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint32_t, 0xFFFFFFFD>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightOne<uint32_t, 0x0000000F>::Value), 4);
        CHECK_EQ((wstl::compile::CountRightOne<uint32_t, 0x7FFFFFFF>::Value), 31);
        CHECK_EQ((wstl::compile::CountRightOne<uint32_t, 0x7A5B123B>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v4 = wstl::CountRightOne(uint32_t(0x7A5B123B));
        CHECK_EQ(v4, 2);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::CountRightOne((uint64_t) 0x0000000000000000), 0);
        CHECK_EQ(wstl::CountRightOne((uint64_t) 0xFFFFFFFFFFFFFFFF), 64);
        CHECK_EQ(wstl::CountRightOne((uint64_t) 0xFFFFFFFFFFFFFFFE), 0);
        CHECK_EQ(wstl::CountRightOne((uint64_t) 0xFFFFFFFFFFFFFFFD), 1);
        CHECK_EQ(wstl::CountRightOne((uint64_t) 0x000000000000000F), 4);
        CHECK_EQ(wstl::CountRightOne((uint64_t) 0x7FFFFFFFFFFFFFFF), 63);
        CHECK_EQ(wstl::CountRightOne((uint64_t) 0x7A5B123B7A5B123B), 2);

        CHECK_EQ((wstl::compile::CountRightOne<uint64_t, 0x0000000000000000>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 64);
        CHECK_EQ((wstl::compile::CountRightOne<uint64_t, 0xFFFFFFFFFFFFFFFE>::Value), 0);
        CHECK_EQ((wstl::compile::CountRightOne<uint64_t, 0xFFFFFFFFFFFFFFFD>::Value), 1);
        CHECK_EQ((wstl::compile::CountRightOne<uint64_t, 0x000000000000000F>::Value), 4);
        CHECK_EQ((wstl::compile::CountRightOne<uint64_t, 0x7FFFFFFFFFFFFFFF>::Value), 63);
        CHECK_EQ((wstl::compile::CountRightOne<uint64_t, 0x7A5B123B7A5B123B>::Value), 2);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v8 = wstl::CountRightOne(uint64_t(0x7A5B123B7A5B123B));
        CHECK_EQ(v8, 2);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::CountRightOne((int8_t) 1);
        // wstl::CountRightOne((int16_t) 1);
        // wstl::CountRightOne((int32_t) 1);
        // wstl::CountRightOne((int64_t) 1);
        // wstl::compile::CountRightOne<int8_t, 1>::Value;
        // wstl::compile::CountRightOne<int16_t, 1>::Value;
        // wstl::compile::CountRightOne<int32_t, 1>::Value;
        // wstl::compile::CountRightOne<int64_t, 1>::Value;
    }

    TEST_CASE("BitWidth") {
        // 1-byte
        CHECK_EQ(wstl::BitWidth((uint8_t) 0x00), 0);
        CHECK_EQ(wstl::BitWidth((uint8_t) 0x01), 1);
        CHECK_EQ(wstl::BitWidth((uint8_t) 0x0F), 4);
        CHECK_EQ(wstl::BitWidth((uint8_t) 0x7F), 7);
        CHECK_EQ(wstl::BitWidth((uint8_t) 0xFF), 8);
        CHECK_EQ(wstl::BitWidth((uint8_t) 0xD7), 8);

        CHECK_EQ((wstl::compile::BitWidth<uint8_t, 0x00>::Value), 0);
        CHECK_EQ((wstl::compile::BitWidth<uint8_t, 0x01>::Value), 1);
        CHECK_EQ((wstl::compile::BitWidth<uint8_t, 0x0F>::Value), 4);
        CHECK_EQ((wstl::compile::BitWidth<uint8_t, 0x7F>::Value), 7);
        CHECK_EQ((wstl::compile::BitWidth<uint8_t, 0xFF>::Value), 8);
        CHECK_EQ((wstl::compile::BitWidth<uint8_t, 0xD7>::Value), 8);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v1 = wstl::BitWidth(uint8_t(0xD7));
        CHECK_EQ(v1, 8);
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::BitWidth((uint16_t) 0x0000), 0);
        CHECK_EQ(wstl::BitWidth((uint16_t) 0x0001), 1);
        CHECK_EQ(wstl::BitWidth((uint16_t) 0x00FF), 8);
        CHECK_EQ(wstl::BitWidth((uint16_t) 0x7FFF), 15);
        CHECK_EQ(wstl::BitWidth((uint16_t) 0xFFFF), 16);
        CHECK_EQ(wstl::BitWidth((uint16_t) 0xD7B4), 16);

        CHECK_EQ((wstl::compile::BitWidth<uint16_t, 0x0000>::Value), 0);
        CHECK_EQ((wstl::compile::BitWidth<uint16_t, 0x0001>::Value), 1);
        CHECK_EQ((wstl::compile::BitWidth<uint16_t, 0x00FF>::Value), 8);
        CHECK_EQ((wstl::compile::BitWidth<uint16_t, 0x7FFF>::Value), 15);
        CHECK_EQ((wstl::compile::BitWidth<uint16_t, 0xFFFF>::Value), 16);
        CHECK_EQ((wstl::compile::BitWidth<uint16_t, 0xD7B4>::Value), 16);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v2 = wstl::BitWidth(uint16_t(0xD7B4));
        CHECK_EQ(v2, 16);
        #endif

        // 4-byte
        CHECK_EQ(wstl::BitWidth((uint32_t) 0x00000000), 0);
        CHECK_EQ(wstl::BitWidth((uint32_t) 0x00000001), 1);
        CHECK_EQ(wstl::BitWidth((uint32_t) 0x0000FFFF), 16);
        CHECK_EQ(wstl::BitWidth((uint32_t) 0x7FFFFFFF), 31);
        CHECK_EQ(wstl::BitWidth((uint32_t) 0xFFFFFFFF), 32);
        CHECK_EQ(wstl::BitWidth((uint32_t) 0xD7B41234), 32);

        CHECK_EQ((wstl::compile::BitWidth<uint32_t, 0x00000000>::Value), 0);
        CHECK_EQ((wstl::compile::BitWidth<uint32_t, 0x00000001>::Value), 1);
        CHECK_EQ((wstl::compile::BitWidth<uint32_t, 0x0000FFFF>::Value), 16);
        CHECK_EQ((wstl::compile::BitWidth<uint32_t, 0x7FFFFFFF>::Value), 31);
        CHECK_EQ((wstl::compile::BitWidth<uint32_t, 0xFFFFFFFF>::Value), 32);
        CHECK_EQ((wstl::compile::BitWidth<uint32_t, 0xD7B41234>::Value), 32);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v4 = wstl::BitWidth(uint32_t(0xD7B41234));
        CHECK_EQ(v4, 32);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::BitWidth((uint64_t) 0x0000000000000000), 0);
        CHECK_EQ(wstl::BitWidth((uint64_t) 0x0000000000000001), 1);
        CHECK_EQ(wstl::BitWidth((uint64_t) 0x00000000FFFFFFFF), 32);
        CHECK_EQ(wstl::BitWidth((uint64_t) 0x7FFFFFFFFFFFFFFF), 63);
        CHECK_EQ(wstl::BitWidth((uint64_t) 0xFFFFFFFFFFFFFFFF), 64);
        CHECK_EQ(wstl::BitWidth((uint64_t) 0xD7B41234D7B41234), 64);

        CHECK_EQ((wstl::compile::BitWidth<uint64_t, 0x0000000000000000>::Value), 0);
        CHECK_EQ((wstl::compile::BitWidth<uint64_t, 0x0000000000000001>::Value), 1);
        CHECK_EQ((wstl::compile::BitWidth<uint64_t, 0x00000000FFFFFFFF>::Value), 32);
        CHECK_EQ((wstl::compile::BitWidth<uint64_t, 0x7FFFFFFFFFFFFFFF>::Value), 63);
        CHECK_EQ((wstl::compile::BitWidth<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 64);
        CHECK_EQ((wstl::compile::BitWidth<uint64_t, 0xD7B41234D7B41234>::Value), 64);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v8 = wstl::BitWidth(uint64_t(0xD7B41234D7B41234));
        CHECK_EQ(v8, 64);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::BitWidth((int8_t) 1);
        // wstl::BitWidth((int16_t) 1);
        // wstl::BitWidth((int32_t) 1);
        // wstl::BitWidth((int64_t) 1);
        // wstl::compile::BitWidth<int8_t, 1>::Value;
        // wstl::compile::BitWidth<int16_t, 1>::Value;
        // wstl::compile::BitWidth<int32_t, 1>::Value;
        // wstl::compile::BitWidth<int64_t, 1>::Value;
    }

    TEST_CASE("BitFloor") {
        // 1-byte
        CHECK_EQ(wstl::BitFloor((uint8_t) 0x00), 0x00);
        CHECK_EQ(wstl::BitFloor((uint8_t) 0x01), 0x01);
        CHECK_EQ(wstl::BitFloor((uint8_t) 0x0F), 0x08);
        CHECK_EQ(wstl::BitFloor((uint8_t) 0x7F), 0x40);
        CHECK_EQ(wstl::BitFloor((uint8_t) 0xFF), 0x80);
        CHECK_EQ(wstl::BitFloor((uint8_t) 0x5A), 0x40);

        CHECK_EQ((wstl::compile::BitFloor<uint8_t, 0x00>::Value), 0x00);
        CHECK_EQ((wstl::compile::BitFloor<uint8_t, 0x01>::Value), 0x01);
        CHECK_EQ((wstl::compile::BitFloor<uint8_t, 0x0F>::Value), 0x08);
        CHECK_EQ((wstl::compile::BitFloor<uint8_t, 0x7F>::Value), 0x40);
        CHECK_EQ((wstl::compile::BitFloor<uint8_t, 0xFF>::Value), 0x80);
        CHECK_EQ((wstl::compile::BitFloor<uint8_t, 0x5A>::Value), 0x40);

        #ifdef __WSTL_CXX14__
        constexpr uint8_t v1 = wstl::BitFloor(uint8_t(0x5A));
        CHECK_EQ(v1, 0x40);
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::BitFloor((uint16_t) 0x0000), 0x0000);
        CHECK_EQ(wstl::BitFloor((uint16_t) 0x0001), 0x0001);
        CHECK_EQ(wstl::BitFloor((uint16_t) 0x00FF), 0x0080);
        CHECK_EQ(wstl::BitFloor((uint16_t) 0x7FFF), 0x4000);
        CHECK_EQ(wstl::BitFloor((uint16_t) 0xFFFF), 0x8000);
        CHECK_EQ(wstl::BitFloor((uint16_t) 0x5A5A), 0x4000);

        CHECK_EQ((wstl::compile::BitFloor<uint16_t, 0x0000>::Value), 0x0000);
        CHECK_EQ((wstl::compile::BitFloor<uint16_t, 0x0001>::Value), 0x0001);
        CHECK_EQ((wstl::compile::BitFloor<uint16_t, 0x00FF>::Value), 0x0080);
        CHECK_EQ((wstl::compile::BitFloor<uint16_t, 0x7FFF>::Value), 0x4000);
        CHECK_EQ((wstl::compile::BitFloor<uint16_t, 0xFFFF>::Value), 0x8000);
        CHECK_EQ((wstl::compile::BitFloor<uint16_t, 0x5A5A>::Value), 0x4000);

        #ifdef __WSTL_CXX14__
        constexpr uint16_t v2 = wstl::BitFloor(uint16_t(0x5A5A));
        CHECK_EQ(v2, 0x4000);
        #endif

        // 4-byte
        CHECK_EQ(wstl::BitFloor((uint32_t) 0x00000000), 0x00000000);
        CHECK_EQ(wstl::BitFloor((uint32_t) 0x00000001), 0x00000001);
        CHECK_EQ(wstl::BitFloor((uint32_t) 0x0000FFFF), 0x00008000);
        CHECK_EQ(wstl::BitFloor((uint32_t) 0x7FFFFFFF), 0x40000000);
        CHECK_EQ(wstl::BitFloor((uint32_t) 0xFFFFFFFF), 0x80000000);
        CHECK_EQ(wstl::BitFloor((uint32_t) 0x5A5A1234), 0x40000000);

        CHECK_EQ((wstl::compile::BitFloor<uint32_t, 0x00000000>::Value), 0x00000000);
        CHECK_EQ((wstl::compile::BitFloor<uint32_t, 0x00000001>::Value), 0x00000001);
        CHECK_EQ((wstl::compile::BitFloor<uint32_t, 0x0000FFFF>::Value), 0x00008000);
        CHECK_EQ((wstl::compile::BitFloor<uint32_t, 0x7FFFFFFF>::Value), 0x40000000);
        CHECK_EQ((wstl::compile::BitFloor<uint32_t, 0xFFFFFFFF>::Value), 0x80000000);
        CHECK_EQ((wstl::compile::BitFloor<uint32_t, 0x5A5A1234>::Value), 0x40000000);

        #ifdef __WSTL_CXX14__
        constexpr uint32_t v4 = wstl::BitFloor(uint32_t(0x5A5A1234));
        CHECK_EQ(v4, 0x40000000);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::BitFloor((uint64_t) 0x0000000000000000), 0x0000000000000000);
        CHECK_EQ(wstl::BitFloor((uint64_t) 0x0000000000000001), 0x0000000000000001);
        CHECK_EQ(wstl::BitFloor((uint64_t) 0x00000000FFFFFFFF), 0x0000000080000000);
        CHECK_EQ(wstl::BitFloor((uint64_t) 0x7FFFFFFFFFFFFFFF), 0x4000000000000000);
        CHECK_EQ(wstl::BitFloor((uint64_t) 0xFFFFFFFFFFFFFFFF), 0x8000000000000000);
        CHECK_EQ(wstl::BitFloor((uint64_t) 0x5A5A12345A5A1234), 0x4000000000000000);

        CHECK_EQ((wstl::compile::BitFloor<uint64_t, 0x0000000000000000>::Value), 0x0000000000000000);
        CHECK_EQ((wstl::compile::BitFloor<uint64_t, 0x0000000000000001>::Value), 0x0000000000000001);
        CHECK_EQ((wstl::compile::BitFloor<uint64_t, 0x00000000FFFFFFFF>::Value), 0x0000000080000000);
        CHECK_EQ((wstl::compile::BitFloor<uint64_t, 0x7FFFFFFFFFFFFFFF>::Value), 0x4000000000000000);
        CHECK_EQ((wstl::compile::BitFloor<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 0x8000000000000000);
        CHECK_EQ((wstl::compile::BitFloor<uint64_t, 0x5A5A12345A5A1234>::Value), 0x4000000000000000);

        #ifdef __WSTL_CXX14__
        constexpr uint64_t v8 = wstl::BitFloor(uint64_t(0x5A5A12345A5A1234));
        CHECK_EQ(v8, 0x4000000000000000);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::BitFloor((int8_t) 1);
        // wstl::BitFloor((int16_t) 1);
        // wstl::BitFloor((int32_t) 1);
        // wstl::BitFloor((int64_t) 1);
        // wstl::compile::BitFloor<int8_t, 1>::Value;
        // wstl::compile::BitFloor<int16_t, 1>::Value;
        // wstl::compile::BitFloor<int32_t, 1>::Value;
        // wstl::compile::BitFloor<int64_t, 1>::Value;
    }

    TEST_CASE("BitCeil") {
        // 1-byte
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x00), 0x01);
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x01), 0x01);
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x02), 0x02);
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x03), 0x04);
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x0F), 0x10);
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x40), 0x40);
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x41), 0x80);
        CHECK_EQ(wstl::BitCeil((uint8_t) 0x5A), 0x80);

        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x00>::Value), 0x01);
        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x01>::Value), 0x01);
        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x02>::Value), 0x02);
        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x03>::Value), 0x04);
        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x0F>::Value), 0x10);
        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x40>::Value), 0x40);
        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x41>::Value), 0x80);
        CHECK_EQ((wstl::compile::BitCeil<uint8_t, 0x5A>::Value), 0x80);

        #ifdef __WSTL_CXX14__
        constexpr uint8_t v1 = wstl::BitCeil(uint8_t(0x5A));
        CHECK_EQ(v1, 0x80);
        #endif
        
        // 2-byte
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x0000), 0x0001);
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x0001), 0x0001);
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x0002), 0x0002);
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x0003), 0x0004);
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x00FF), 0x0100);
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x4000), 0x4000);
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x4001), 0x8000);
        CHECK_EQ(wstl::BitCeil((uint16_t) 0x5A5A), 0x8000);

        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x0000>::Value), 0x0001);
        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x0001>::Value), 0x0001);
        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x0002>::Value), 0x0002);
        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x0003>::Value), 0x0004);
        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x00FF>::Value), 0x0100);
        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x4000>::Value), 0x4000);
        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x4001>::Value), 0x8000);
        CHECK_EQ((wstl::compile::BitCeil<uint16_t, 0x5A5A>::Value), 0x8000);

        #ifdef __WSTL_CXX14__
        constexpr uint16_t v2 = wstl::BitCeil(uint16_t(0x5A5A));
        CHECK_EQ(v2, 0x8000);
        #endif

        // 4-byte
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x00000000), 0x00000001);
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x00000001), 0x00000001);
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x00000002), 0x00000002);
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x00000003), 0x00000004);
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x0000FFFF), 0x00010000);
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x40000000), 0x40000000);
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x40000001), 0x80000000);
        CHECK_EQ(wstl::BitCeil((uint32_t) 0x5A5A1234), 0x80000000);

        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x00000000>::Value), 0x00000001);
        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x00000001>::Value), 0x00000001);
        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x00000002>::Value), 0x00000002);
        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x00000003>::Value), 0x00000004);
        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x0000FFFF>::Value), 0x00010000);
        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x40000000>::Value), 0x40000000);
        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x40000001>::Value), 0x80000000);
        CHECK_EQ((wstl::compile::BitCeil<uint32_t, 0x5A5A1234>::Value), 0x80000000);

        #ifdef __WSTL_CXX14__
        constexpr uint32_t v4 = wstl::BitCeil(uint32_t(0x5A5A1234));
        CHECK_EQ(v4, 0x80000000);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x0000000000000000), 0x0000000000000001);
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x0000000000000001), 0x0000000000000001);
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x0000000000000002), 0x0000000000000002);
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x0000000000000003), 0x0000000000000004);
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x00000000FFFFFFFF), 0x0000000100000000);
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x4000000000000000), 0x4000000000000000);
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x4000000000000001), 0x8000000000000000);
        CHECK_EQ(wstl::BitCeil((uint64_t) 0x5A5A12345A5A1234), 0x8000000000000000);

        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x0000000000000000>::Value), 0x0000000000000001);
        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x0000000000000001>::Value), 0x0000000000000001);
        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x0000000000000002>::Value), 0x0000000000000002);
        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x0000000000000003>::Value), 0x0000000000000004);
        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x00000000FFFFFFFF>::Value), 0x0000000100000000);
        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x4000000000000000>::Value), 0x4000000000000000);
        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x4000000000000001>::Value), 0x8000000000000000);
        CHECK_EQ((wstl::compile::BitCeil<uint64_t, 0x5A5A12345A5A1234>::Value), 0x8000000000000000);

        #ifdef __WSTL_CXX14__
        constexpr uint64_t v8 = wstl::BitCeil(uint64_t(0x5A5A12345A5A1234));
        CHECK_EQ(v8, 0x8000000000000000);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::BitCeil((int8_t) 1);
        // wstl::BitCeil((int16_t) 1);
        // wstl::BitCeil((int32_t) 1);
        // wstl::BitCeil((int64_t) 1);
        // wstl::compile::BitCeil<int8_t, 1>::Value;
        // wstl::compile::BitCeil<int16_t, 1>::Value;
        // wstl::compile::BitCeil<int32_t, 1>::Value;
        // wstl::compile::BitCeil<int64_t, 1>::Value;
    }

    TEST_CASE("RotateLeft") {
        // 1-byte
        CHECK_EQ(wstl::RotateLeft((uint8_t) 0xD7, 0), 0xD7);
        CHECK_EQ(wstl::RotateLeft((uint8_t) 0xD7, 1), 0xAF);
        CHECK_EQ(wstl::RotateLeft((uint8_t) 0xD7, 4), 0x7D);
        CHECK_EQ(wstl::RotateLeft((uint8_t) 0xD7, 7), 0xEB);
        CHECK_EQ(wstl::RotateLeft((uint8_t) 0xD7, 8), 0xD7);
        CHECK_EQ(wstl::RotateLeft((uint8_t) 0xD7, -1), 0xEB);
        CHECK_EQ(wstl::RotateLeft((uint8_t) 0xD7, -7), 0xAF);

        #ifdef __WSTL_CXX14__
        constexpr uint8_t v1 = wstl::RotateLeft(uint8_t(0xD7), 4);
        CHECK_EQ(v1, 0x7D);
        #endif

        // 2-byte
        CHECK_EQ(wstl::RotateLeft((uint16_t) 0xD7B4, 0), 0xD7B4);
        CHECK_EQ(wstl::RotateLeft((uint16_t) 0xD7B4, 1), 0xAF69);
        CHECK_EQ(wstl::RotateLeft((uint16_t) 0xD7B4, 8), 0xB4D7);
        CHECK_EQ(wstl::RotateLeft((uint16_t) 0xD7B4, 15), 0x6BDA);
        CHECK_EQ(wstl::RotateLeft((uint16_t) 0xD7B4, 16), 0xD7B4);
        CHECK_EQ(wstl::RotateLeft((uint16_t) 0xD7B4, -1), 0x6BDA);
        CHECK_EQ(wstl::RotateLeft((uint16_t) 0xD7B4, -15), 0xAF69);

        #ifdef __WSTL_CXX14__
        constexpr uint16_t v2 = wstl::RotateLeft(uint16_t(0xD7B4), 8);
        CHECK_EQ(v2, 0xB4D7);
        #endif

        // 4-byte
        CHECK_EQ(wstl::RotateLeft((uint32_t) 0xD7B41234, 0), 0xD7B41234);
        CHECK_EQ(wstl::RotateLeft((uint32_t) 0xD7B41234, 1), 0xAF682469);
        CHECK_EQ(wstl::RotateLeft((uint32_t) 0xD7B41234, 16), 0x1234D7B4);
        CHECK_EQ(wstl::RotateLeft((uint32_t) 0xD7B41234, 31), 0x6BDA091A);
        CHECK_EQ(wstl::RotateLeft((uint32_t) 0xD7B41234, 32), 0xD7B41234);
        CHECK_EQ(wstl::RotateLeft((uint32_t) 0xD7B41234, -1), 0x6BDA091A);
        CHECK_EQ(wstl::RotateLeft((uint32_t) 0xD7B41234, -31), 0xAF682469);

        #ifdef __WSTL_CXX14__
        constexpr uint32_t v4 = wstl::RotateLeft(uint32_t(0xD7B41234), 16);
        CHECK_EQ(v4, 0x1234D7B4);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::RotateLeft((uint64_t) 0xD7B41234D7B41234, 0), 0xD7B41234D7B41234);
        CHECK_EQ(wstl::RotateLeft((uint64_t) 0xD7B41234D7B41234, 1), 0xAF682469AF682469);
        CHECK_EQ(wstl::RotateLeft((uint64_t) 0xD7B41234D7B41234, 32), 0xD7B41234D7B41234);
        CHECK_EQ(wstl::RotateLeft((uint64_t) 0xD7B41234D7B41234, 63), 0x6BDA091A6BDA091A);
        CHECK_EQ(wstl::RotateLeft((uint64_t) 0xD7B41234D7B41234, 64), 0xD7B41234D7B41234);
        CHECK_EQ(wstl::RotateLeft((uint64_t) 0xD7B41234D7B41234, -1), 0x6BDA091A6BDA091A);
        CHECK_EQ(wstl::RotateLeft((uint64_t) 0xD7B41234D7B41234, -63), 0xAF682469AF682469);

        #ifdef __WSTL_CXX14__
        constexpr uint64_t v8 = wstl::RotateLeft(uint64_t(0xD7B41234D7B41234), 32);
        CHECK_EQ(v8, 0xD7B41234D7B41234);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::RotateLeft((int8_t) 1, 1);
        // wstl::RotateLeft((int16_t) 1, 1);
        // wstl::RotateLeft((int32_t) 1, 1);
        // wstl::RotateLeft((int64_t) 1, 1);
    }

    TEST_CASE("RotateRight") {
        // 1-byte
        CHECK_EQ(wstl::RotateRight((uint8_t) 0xD7, 0), 0xD7);
        CHECK_EQ(wstl::RotateRight((uint8_t) 0xD7, 1), 0xEB);
        CHECK_EQ(wstl::RotateRight((uint8_t) 0xD7, 4), 0x7D);
        CHECK_EQ(wstl::RotateRight((uint8_t) 0xD7, 7), 0xAF);
        CHECK_EQ(wstl::RotateRight((uint8_t) 0xD7, 8), 0xD7);
        CHECK_EQ(wstl::RotateRight((uint8_t) 0xD7, -1), 0xAF);
        CHECK_EQ(wstl::RotateRight((uint8_t) 0xD7, -7), 0xEB);

        #ifdef __WSTL_CXX14__
        constexpr uint8_t v1 = wstl::RotateRight(uint8_t(0xD7), 4);
        CHECK_EQ(v1, 0x7D);
        #endif

        // 2-byte
        CHECK_EQ(wstl::RotateRight((uint16_t) 0xD7B4, 0), 0xD7B4);
        CHECK_EQ(wstl::RotateRight((uint16_t) 0xD7B4, 1), 0x6BDA);
        CHECK_EQ(wstl::RotateRight((uint16_t) 0xD7B4, 8), 0xB4D7);
        CHECK_EQ(wstl::RotateRight((uint16_t) 0xD7B4, 15), 0xAF69);
        CHECK_EQ(wstl::RotateRight((uint16_t) 0xD7B4, 16), 0xD7B4);
        CHECK_EQ(wstl::RotateRight((uint16_t) 0xD7B4, -1), 0xAF69);
        CHECK_EQ(wstl::RotateRight((uint16_t) 0xD7B4, -15), 0x6BDA);

        #ifdef __WSTL_CXX14__
        constexpr uint16_t v2 = wstl::RotateRight(uint16_t(0xD7B4), 8);
        CHECK_EQ(v2, 0xB4D7);
        #endif

        // 4-byte
        CHECK_EQ(wstl::RotateRight((uint32_t) 0xD7B41234, 0), 0xD7B41234);
        CHECK_EQ(wstl::RotateRight((uint32_t) 0xD7B41234, 1), 0x6BDA091A);
        CHECK_EQ(wstl::RotateRight((uint32_t) 0xD7B41234, 16), 0x1234D7B4);
        CHECK_EQ(wstl::RotateRight((uint32_t) 0xD7B41234, 31), 0xAF682469);
        CHECK_EQ(wstl::RotateRight((uint32_t) 0xD7B41234, 32), 0xD7B41234);
        CHECK_EQ(wstl::RotateRight((uint32_t) 0xD7B41234, -1), 0xAF682469);
        CHECK_EQ(wstl::RotateRight((uint32_t) 0xD7B41234, -31), 0x6BDA091A);

        #ifdef __WSTL_CXX14__
        constexpr uint32_t v4 = wstl::RotateRight(uint32_t(0xD7B41234), 16);
        CHECK_EQ(v4, 0x1234D7B4);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::RotateRight((uint64_t) 0xD7B41234D7B41234, 0), 0xD7B41234D7B41234);
        CHECK_EQ(wstl::RotateRight((uint64_t) 0xD7B41234D7B41234, 1), 0x6BDA091A6BDA091A);
        CHECK_EQ(wstl::RotateRight((uint64_t) 0xD7B41234D7B41234, 32), 0xD7B41234D7B41234);
        CHECK_EQ(wstl::RotateRight((uint64_t) 0xD7B41234D7B41234, 63), 0xAF682469AF682469);
        CHECK_EQ(wstl::RotateRight((uint64_t) 0xD7B41234D7B41234, 64), 0xD7B41234D7B41234);
        CHECK_EQ(wstl::RotateRight((uint64_t) 0xD7B41234D7B41234, -1), 0xAF682469AF682469);
        CHECK_EQ(wstl::RotateRight((uint64_t) 0xD7B41234D7B41234, -63), 0x6BDA091A6BDA091A);

        #ifdef __WSTL_CXX14__
        constexpr uint64_t v8 = wstl::RotateRight(uint64_t(0xD7B41234D7B41234), 32);
        CHECK_EQ(v8, 0xD7B41234D7B41234);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::RotateRight((int8_t) 1, 1);
        // wstl::RotateRight((int16_t) 1, 1);
        // wstl::RotateRight((int32_t) 1, 1);
        // wstl::RotateRight((int64_t) 1, 1);
    }

    TEST_CASE("PopulationCount") {
        // 1-byte
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0x00), 0);
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0xFF), 8);
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0x01), 1);
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0x80), 1);
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0x0F), 4);
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0x55), 4);
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0xAA), 4);
        CHECK_EQ(wstl::PopulationCount((uint8_t) 0xD7), 6);

        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0x00>::Value), 0);
        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0xFF>::Value), 8);
        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0x01>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0x80>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0x0F>::Value), 4);
        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0x55>::Value), 4);
        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0xAA>::Value), 4);
        CHECK_EQ((wstl::compile::PopulationCount<uint8_t, 0xD7>::Value), 6);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v1 = wstl::PopulationCount(uint8_t(0xD7));
        CHECK_EQ(v1, 6);
        #endif

        // 2-byte
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0x0000), 0);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0xFFFF), 16);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0x0001), 1);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0x8000), 1);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0x00FF), 8);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0x0F0F), 8);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0x5555), 8);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0xAAAA), 8);
        CHECK_EQ(wstl::PopulationCount((uint16_t) 0xD7B4), 10);

        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0x0000>::Value), 0);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0xFFFF>::Value), 16);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0x0001>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0x8000>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0x00FF>::Value), 8);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0x0F0F>::Value), 8);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0x5555>::Value), 8);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0xAAAA>::Value), 8);
        CHECK_EQ((wstl::compile::PopulationCount<uint16_t, 0xD7B4>::Value), 10);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v2 = wstl::PopulationCount(uint16_t(0xD7B4));
        CHECK_EQ(v2, 10);
        #endif

        // 4-byte
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0x00000000), 0);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0xFFFFFFFF), 32);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0x00000001), 1);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0x80000000), 1);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0x0000FFFF), 16);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0x0F0F0F0F), 16);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0x55555555), 16);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0xAAAAAAAA), 16);
        CHECK_EQ(wstl::PopulationCount((uint32_t) 0xD7B41234), 15);

        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0x00000000>::Value), 0);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0xFFFFFFFF>::Value), 32);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0x00000001>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0x80000000>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0x0000FFFF>::Value), 16);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0x0F0F0F0F>::Value), 16);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0x55555555>::Value), 16);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0xAAAAAAAA>::Value), 16);
        CHECK_EQ((wstl::compile::PopulationCount<uint32_t, 0xD7B41234>::Value), 15);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v4 = wstl::PopulationCount(uint32_t(0xD7B41234));
        CHECK_EQ(v4, 15);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0x0000000000000000), 0);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0xFFFFFFFFFFFFFFFF), 64);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0x0000000000000001), 1);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0x8000000000000000), 1);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0x00000000FFFFFFFF), 32);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0x0F0F0F0F0F0F0F0F), 32);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0x5555555555555555), 32);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0xAAAAAAAAAAAAAAAA), 32);
        CHECK_EQ(wstl::PopulationCount((uint64_t) 0xD7B41234D7B41234), 30);

        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0x0000000000000000>::Value), 0);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 64);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0x0000000000000001>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0x8000000000000000>::Value), 1);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0x00000000FFFFFFFF>::Value), 32);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0x0F0F0F0F0F0F0F0F>::Value), 32);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0x5555555555555555>::Value), 32);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0xAAAAAAAAAAAAAAAA>::Value), 32);
        CHECK_EQ((wstl::compile::PopulationCount<uint64_t, 0xD7B41234D7B41234>::Value), 30);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v8 = wstl::PopulationCount(uint64_t(0xD7B41234D7B41234));
        CHECK_EQ(v8, 30);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::PopulationCount((int8_t) 1);
        // wstl::PopulationCount((int16_t) 1);
        // wstl::PopulationCount((int32_t) 1);
        // wstl::PopulationCount((int64_t) 1);
        // wstl::compile::PopulationCount<int8_t, 1>::Value;
        // wstl::compile::PopulationCount<int16_t, 1>::Value;
        // wstl::compile::PopulationCount<int32_t, 1>::Value;
        // wstl::compile::PopulationCount<int64_t, 1>::Value;
    }

    TEST_CASE("Parity") {
        // 1-byte
        CHECK_EQ(wstl::Parity((uint8_t) 0x00), 0);
        CHECK_EQ(wstl::Parity((uint8_t) 0xFF), 0);
        CHECK_EQ(wstl::Parity((uint8_t) 0x01), 1);
        CHECK_EQ(wstl::Parity((uint8_t) 0x80), 1);
        CHECK_EQ(wstl::Parity((uint8_t) 0x07), 1);
        CHECK_EQ(wstl::Parity((uint8_t) 0xF1), 1);
        CHECK_EQ(wstl::Parity((uint8_t) 0x45), 1);
        CHECK_EQ(wstl::Parity((uint8_t) 0xAA), 0);
        CHECK_EQ(wstl::Parity((uint8_t) 0xD7), 0);

        CHECK_EQ((wstl::compile::Parity<uint8_t, 0x00>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0xFF>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0x01>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0x80>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0x07>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0xF1>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0x45>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0xAA>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint8_t, 0xD7>::Value), 0);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v1 = wstl::Parity(uint8_t(0xD7));
        CHECK_EQ(v1, 0);
        #endif

        // 2-byte
        CHECK_EQ(wstl::Parity((uint16_t) 0x0000), 0);
        CHECK_EQ(wstl::Parity((uint16_t) 0xFFFF), 0);
        CHECK_EQ(wstl::Parity((uint16_t) 0x0001), 1);
        CHECK_EQ(wstl::Parity((uint16_t) 0x8000), 1);
        CHECK_EQ(wstl::Parity((uint16_t) 0x0007), 1);
        CHECK_EQ(wstl::Parity((uint16_t) 0x0FF1), 1);
        CHECK_EQ(wstl::Parity((uint16_t) 0x0F0F), 0);
        CHECK_EQ(wstl::Parity((uint16_t) 0x5554), 1);
        CHECK_EQ(wstl::Parity((uint16_t) 0xAAAA), 0);
        CHECK_EQ(wstl::Parity((uint16_t) 0xD7B4), 0);

        CHECK_EQ((wstl::compile::Parity<uint16_t, 0x0000>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0xFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0x0001>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0x8000>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0x0007>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0x0FF1>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0x0F0F>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0x5554>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0xAAAA>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint16_t, 0xD7B4>::Value), 0);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v2 = wstl::Parity(uint16_t(0xD7B4));
        CHECK_EQ(v2, 0);
        #endif

        // 4-byte
        CHECK_EQ(wstl::Parity((uint32_t) 0x00000000), 0);
        CHECK_EQ(wstl::Parity((uint32_t) 0xFFFFFFFF), 0);
        CHECK_EQ(wstl::Parity((uint32_t) 0x00000001), 1);
        CHECK_EQ(wstl::Parity((uint32_t) 0x80000000), 1);
        CHECK_EQ(wstl::Parity((uint32_t) 0x00000007), 1);
        CHECK_EQ(wstl::Parity((uint32_t) 0x000FFFF1), 1);
        CHECK_EQ(wstl::Parity((uint32_t) 0x0F0F0F0F), 0);
        CHECK_EQ(wstl::Parity((uint32_t) 0x55555455), 1);
        CHECK_EQ(wstl::Parity((uint32_t) 0xAAAAAAAA), 0);
        CHECK_EQ(wstl::Parity((uint32_t) 0xD7B41234), 1);

        CHECK_EQ((wstl::compile::Parity<uint32_t, 0x00000000>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0xFFFFFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0x00000001>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0x80000000>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0x00000007>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0x000FFFF1>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0x0F0F0F0F>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0x55555455>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0xAAAAAAAA>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint32_t, 0xD7B41234>::Value), 1);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v4 = wstl::Parity(uint32_t(0xD7B41234));
        CHECK_EQ(v4, 1);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::Parity((uint64_t) 0x0000000000000000), 0);
        CHECK_EQ(wstl::Parity((uint64_t) 0xFFFFFFFFFFFFFFFF), 0);
        CHECK_EQ(wstl::Parity((uint64_t) 0x0000000000000001), 1);
        CHECK_EQ(wstl::Parity((uint64_t) 0x8000000000000000), 1);
        CHECK_EQ(wstl::Parity((uint64_t) 0x0000000000000007), 1);
        CHECK_EQ(wstl::Parity((uint64_t) 0x0000000FFFFFFFF1), 1);
        CHECK_EQ(wstl::Parity((uint64_t) 0x0F0F0F0F0F0F0F0F), 0);
        CHECK_EQ(wstl::Parity((uint64_t) 0x5555545555555555), 1);
        CHECK_EQ(wstl::Parity((uint64_t) 0xAAAAAAAAAAAAAAAA), 0);
        CHECK_EQ(wstl::Parity((uint64_t) 0xD7B41234D7B41234), 0);
        CHECK_EQ(wstl::Parity((uint64_t) 0xD7B41234D7B41235), 1);

        CHECK_EQ((wstl::compile::Parity<uint64_t, 0x0000000000000000>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0x0000000000000001>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0x8000000000000000>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0x0000000000000007>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0x0000000FFFFFFFF1>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0x0F0F0F0F0F0F0F0F>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0x5555545555555555>::Value), 1);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0xAAAAAAAAAAAAAAAA>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0xD7B41234D7B41234>::Value), 0);
        CHECK_EQ((wstl::compile::Parity<uint64_t, 0xD7B41234D7B41235>::Value), 1);

        #ifdef __WSTL_CXX14__
        constexpr uint_least8_t v8 = wstl::Parity(uint64_t(0xD7B41234D7B41234));
        CHECK_EQ(v8, 0);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::Parity((int8_t) 1);
        // wstl::Parity((int16_t) 1);
        // wstl::Parity((int32_t) 1);
        // wstl::Parity((int64_t) 1);
        // wstl::compile::Parity<int8_t, 1>::Value;
        // wstl::compile::Parity<int16_t, 1>::Value;
        // wstl::compile::Parity<int32_t, 1>::Value;
        // wstl::compile::Parity<int64_t, 1>::Value;
    }

    TEST_CASE("ReverseBits") {
        // 1-byte
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0x00), 0x00);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0xFF), 0xFF);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0x01), 0x80);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0x80), 0x01);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0x0F), 0xF0);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0xF0), 0x0F);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0x55), 0xAA);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0xAA), 0x55);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0x12), 0x48);
        CHECK_EQ(wstl::ReverseBits((uint8_t) 0xD7), 0xEB);

        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0x00>::Value), 0x00);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0xFF>::Value), 0xFF);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0x01>::Value), 0x80);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0x80>::Value), 0x01);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0x0F>::Value), 0xF0);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0xF0>::Value), 0x0F);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0x55>::Value), 0xAA);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0xAA>::Value), 0x55);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0x12>::Value), 0x48);
        CHECK_EQ((wstl::compile::ReverseBits<uint8_t, 0xD7>::Value), 0xEB);

        #ifdef __WSTL_CXX14__
        constexpr uint8_t v1 = wstl::ReverseBits(uint8_t(0xD7));
        CHECK_EQ(v1, 0xEB);
        #endif

        // 2-byte
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0x0000), 0x0000);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0xFFFF), 0xFFFF);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0x0001), 0x8000);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0x8000), 0x0001);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0x00FF), 0xFF00);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0x0F0F), 0xF0F0);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0x5555), 0xAAAA);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0xAAAA), 0x5555);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0x1234), 0x2C48);
        CHECK_EQ(wstl::ReverseBits((uint16_t) 0xD7B4), 0x2DEB);

        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0x0000>::Value), 0x0000);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0xFFFF>::Value), 0xFFFF);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0x0001>::Value), 0x8000);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0x8000>::Value), 0x0001);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0x00FF>::Value), 0xFF00);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0x0F0F>::Value), 0xF0F0);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0x5555>::Value), 0xAAAA);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0xAAAA>::Value), 0x5555);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0x1234>::Value), 0x2C48);
        CHECK_EQ((wstl::compile::ReverseBits<uint16_t, 0xD7B4>::Value), 0x2DEB);

        #ifdef __WSTL_CXX14__
        constexpr uint16_t v2 = wstl::ReverseBits(uint16_t(0xD7B4));
        CHECK_EQ(v2, 0x2DEB);
        #endif

        // 4-byte
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0x00000000), 0x00000000);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0xFFFFFFFF), 0xFFFFFFFF);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0x00000001), 0x80000000);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0x80000000), 0x00000001);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0x0000FFFF), 0xFFFF0000);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0x0F0F0F0F), 0xF0F0F0F0);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0x55555555), 0xAAAAAAAA);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0xAAAAAAAA), 0x55555555);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0x12345678), 0x1E6A2C48);
        CHECK_EQ(wstl::ReverseBits((uint32_t) 0xD7B41234), 0x2C482DEB);

        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0x00000000>::Value), 0x00000000);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0xFFFFFFFF>::Value), 0xFFFFFFFF);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0x00000001>::Value), 0x80000000);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0x80000000>::Value), 0x00000001);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0x0000FFFF>::Value), 0xFFFF0000);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0x0F0F0F0F>::Value), 0xF0F0F0F0);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0x55555555>::Value), 0xAAAAAAAA);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0xAAAAAAAA>::Value), 0x55555555);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0x12345678>::Value), 0x1E6A2C48);
        CHECK_EQ((wstl::compile::ReverseBits<uint32_t, 0xD7B41234>::Value), 0x2C482DEB);

        #ifdef __WSTL_CXX14__
        constexpr uint32_t v4 = wstl::ReverseBits(uint32_t(0xD7B41234));
        CHECK_EQ(v4, 0x2C482DEB);
        #endif

        // 8-byte
        #ifndef __WSTL_NO_64BIT_TYPES__
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0x0000000000000000), 0x0000000000000000);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0xFFFFFFFFFFFFFFFF), 0xFFFFFFFFFFFFFFFF);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0x0000000000000001), 0x8000000000000000);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0x8000000000000000), 0x0000000000000001);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0x00000000FFFFFFFF), 0xFFFFFFFF00000000);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0x0F0F0F0F0F0F0F0F), 0xF0F0F0F0F0F0F0F0);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0x5555555555555555), 0xAAAAAAAAAAAAAAAA);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0xAAAAAAAAAAAAAAAA), 0x5555555555555555);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0x0123456789ABCDEF), 0xF7B3D591E6A2C480);
        CHECK_EQ(wstl::ReverseBits((uint64_t) 0xD7B41234D7B41234), 0x2C482DEB2C482DEB);

        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0x0000000000000000>::Value), 0x0000000000000000);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0xFFFFFFFFFFFFFFFF>::Value), 0xFFFFFFFFFFFFFFFF);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0x0000000000000001>::Value), 0x8000000000000000);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0x8000000000000000>::Value), 0x0000000000000001);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0x00000000FFFFFFFF>::Value), 0xFFFFFFFF00000000);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0x0F0F0F0F0F0F0F0F>::Value), 0xF0F0F0F0F0F0F0F0);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0x5555555555555555>::Value), 0xAAAAAAAAAAAAAAAA);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0xAAAAAAAAAAAAAAAA>::Value), 0x5555555555555555);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0x0123456789ABCDEF>::Value), 0xF7B3D591E6A2C480);
        CHECK_EQ((wstl::compile::ReverseBits<uint64_t, 0xD7B41234D7B41234>::Value), 0x2C482DEB2C482DEB);

        #ifdef __WSTL_CXX14__
        constexpr uint64_t v8 = wstl::ReverseBits(uint64_t(0xD7B41234D7B41234));
        CHECK_EQ(v8, 0x2C482DEB2C482DEB);
        #endif
        #endif

        // The following lines should fail with a compilation error
        // wstl::ReverseBits((int8_t) 1);
        // wstl::ReverseBits((int16_t) 1);
        // wstl::ReverseBits((int32_t) 1);
        // wstl::ReverseBits((int64_t) 1);
        // wstl::compile::ReverseBits<int8_t, 1>::Value;
        // wstl::compile::ReverseBits<int16_t, 1>::Value;
        // wstl::compile::ReverseBits<int32_t, 1>::Value;
        // wstl::compile::ReverseBits<int64_t, 1>::Value;
    }

    TEST_CASE("SetFlag") {
        uint8_t flags = 0x00;

        wstl::SetFlag(flags, (uint8_t) FLAG_BIT3);
        CHECK_EQ(flags, 0x04);

        wstl::SetFlag(flags, (uint8_t) FLAG_BIT5);
        CHECK_EQ(flags, 0x14);

        wstl::SetFlag(flags, (uint8_t) FLAG_BIT7);
        CHECK_EQ(flags, 0x54);

        wstl::SetFlag(flags, (uint8_t) FLAG_BIT8);
        CHECK_EQ(flags, 0xD4);

        wstl::SetFlag(flags, (uint8_t) FLAG_BIT8);
        CHECK_EQ(flags, 0xD4);
    }

    TEST_CASE("UnsetFlag") {
        uint8_t flags = 0xFF;

        wstl::UnsetFlag(flags, (uint8_t) FLAG_BIT2);
        CHECK_EQ(flags, 0xFD);

        wstl::UnsetFlag(flags, (uint8_t) FLAG_BIT4);
        CHECK_EQ(flags, 0xF5);

        wstl::UnsetFlag(flags, (uint8_t) FLAG_BIT6);
        CHECK_EQ(flags, 0xD5);

        wstl::UnsetFlag(flags, (uint8_t) FLAG_BIT7);
        CHECK_EQ(flags, 0x95);

        wstl::UnsetFlag(flags, (uint8_t) FLAG_BIT7);
        CHECK_EQ(flags, 0x95);
    }

    TEST_CASE("TestFlag") {
        uint8_t flags = 0x95;

        CHECK(wstl::TestFlag(flags, (uint8_t) FLAG_BIT1));
        CHECK_FALSE(wstl::TestFlag(flags, (uint8_t) FLAG_BIT2));
        CHECK(wstl::TestFlag(flags, (uint8_t) FLAG_BIT3));
        CHECK_FALSE(wstl::TestFlag(flags, (uint8_t) FLAG_BIT4));
        CHECK(wstl::TestFlag(flags, (uint8_t) FLAG_BIT5));
        CHECK_FALSE(wstl::TestFlag(flags, (uint8_t) FLAG_BIT6));
        CHECK_FALSE(wstl::TestFlag(flags, (uint8_t) FLAG_BIT7));
        CHECK(wstl::TestFlag(flags, (uint8_t) FLAG_BIT8));
    }
}
