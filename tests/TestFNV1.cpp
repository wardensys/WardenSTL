// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for details.

#include <doctest.h>
#include <wstl/hash/FNV1.hpp>


TEST_SUITE("Hash") {
    TEST_CASE("FNV1 4-byte") {
        // Default constructor
        wstl::hash::FNV1_32 hasher;

        CHECK_EQ(hasher.Value(), 0x811C9DC5);

        // Push back
        hasher.PushBack('!');
        CHECK_EQ(hasher.Value(), 0x050C5D3E);

        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        hasher.Append(chars, chars + 3);
        CHECK_EQ(hasher.Value(), 0x52265E7A);

        // Reset
        hasher.Reset();
        CHECK_EQ(hasher.Value(), 0x811C9DC5);

        // Range constructor & conversion operator
        wstl::hash::FNV1_32 hasher2(chars, chars + 3);
        CHECK_EQ((uint32_t) hasher2, 0x634CAFEB);
    }

    #ifndef __WSTL_NO_64BIT_TYPES__
    TEST_CASE("FNV1 8-byte") {
        // Default constructor
        wstl::hash::FNV1_64 hasher;

        CHECK_EQ(hasher.Value(), 0xCBF29CE484222325);

        // Push back
        hasher.PushBack('!');
        CHECK_EQ(hasher.Value(), 0xAF63BD4C8601B7FE);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        hasher.Append(chars, chars + 3);
        CHECK_EQ(hasher.Value(), 0x5A88838036A2087A);

        // Reset
        hasher.Reset();
        CHECK_EQ(hasher.Value(), 0xCBF29CE484222325);

        // Range constructor & conversion operator
        wstl::hash::FNV1_64 hasher2(chars, chars + 3);
        CHECK_EQ((uint64_t) hasher2, 0xD86FEA186B53126B);
    }
    #endif

    TEST_CASE("FNV1a 4-byte") {
        // Default constructor
        wstl::hash::FNV1a_32 hasher;

        CHECK_EQ(hasher.Value(), 0x811C9DC5);

        // Push back
        hasher.PushBack('!');
        CHECK_EQ(hasher.Value(), 0x240C8DEC);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        hasher.Append(chars, chars + 3);
        CHECK_EQ(hasher.Value(), 0xF68849A4);

        // Reset
        hasher.Reset();
        CHECK_EQ(hasher.Value(), 0x811C9DC5);

        // Range constructor & conversion operator
        wstl::hash::FNV1a_32 hasher2(chars, chars + 3);
        CHECK_EQ((uint32_t) hasher2, 0x5C842F6B);
    }

    #ifndef __WSTL_NO_64BIT_TYPES__
    TEST_CASE("FNV1a 8-byte") {
        // Default constructor
        wstl::hash::FNV1a_64 hasher;

        CHECK_EQ(hasher.Value(), 0xCBF29CE484222325);

        // Push back
        hasher.PushBack('!');
        CHECK_EQ(hasher.Value(), 0xAF639C4C86017FCC);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        hasher.Append(chars, chars + 3);
        CHECK_EQ(hasher.Value(), 0x8CF2756B4C7BAB44);

        // Reset
        hasher.Reset();
        CHECK_EQ(hasher.Value(), 0xCBF29CE484222325);

        // Range constructor & conversion operator
        wstl::hash::FNV1a_64 hasher2(chars, chars + 3);
        CHECK_EQ((uint64_t) hasher2, 0xFA2FE219A07442EB);
    }
    #endif
}
