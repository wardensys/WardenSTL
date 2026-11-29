// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for details.

#include <doctest.h>
#include <wstl/hash/Murmur3.hpp>


TEST_SUITE("Hash") {
    TEST_CASE("Murmur3") {
        // Default constructor & value
        wstl::hash::Murmur3_32 hasher1;
        wstl::hash::Murmur3_32 hasher2(0x7C00);

        CHECK_EQ(hasher1.Value(), 0);
        CHECK_EQ(hasher2.Value(), 1169878732);

        // Push back & value
        hasher1.PushBack('!');
        CHECK_EQ(hasher1.Value(), 1919294708);

        hasher2.PushBack('!');
        CHECK_EQ(hasher2.Value(), 2062184717);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};

        hasher1.Append(chars, chars + 3);
        CHECK_EQ(hasher1.Value(), 3470810850);

        hasher2.Append(chars, chars + 3);
        CHECK_EQ(hasher2.Value(), 679700396);

        // Reset
        hasher1.Reset();
        CHECK_EQ(hasher1.Value(), 0);

        hasher2.Reset();
        CHECK_EQ(hasher2.Value(), 1169878732);

        // Range constructor & conversion operator
        wstl::hash::Murmur3_32 hasher3(chars, chars + 3);
        CHECK_EQ((uint32_t) hasher3, 1136772405);

        wstl::hash::Murmur3_32 hasher4(chars, chars + 3, 0x7C00);
        CHECK_EQ((uint32_t) hasher4, 1356657725);
    }
}