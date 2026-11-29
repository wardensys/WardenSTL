// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for details.

#include <doctest.h>
#include <wstl/hash/Jenkins.hpp>


TEST_SUITE("Hash") {
    TEST_CASE("Jenkins") {
        // Default constructor
        uint8_t chars[] = {'!', 'A', 'B', 'C'};
        wstl::hash::Jenkins hasher;

        CHECK_EQ(hasher.Value(), 0);

        // Push back
        hasher.PushBack('!');
        CHECK_EQ(hasher.Value(), 0x5B9C372F);

        // Append
        hasher.Append(chars + 1, chars + 4);
        CHECK_EQ(hasher.Value(), 0x45EB542F);

        // Reset
        hasher.Reset();
        CHECK_EQ(hasher.Value(), 0);

        // Range constructor & conversion operator
        wstl::hash::Jenkins hasher2(chars + 1, chars + 4);
        CHECK_EQ((uint32_t) hasher2, 0xBF6856E1);
    }
}