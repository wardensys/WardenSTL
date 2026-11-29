// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// Licensed under the MIT License. See LICENSE file for full details.

#include <doctest.h>
#include <wstl/Checksum.hpp>


TEST_SUITE("Checksum") {
    TEST_CASE("Checksum") {
        // Default constructor
        wstl::Checksum<unsigned int> checker;

        CHECK_EQ(checker.Value(), 0);

        // Push back
        checker.PushBack('!');
        CHECK_EQ(checker.Value(), 33);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        checker.Append(chars, chars + 3);
        CHECK_EQ(checker.Value(), 231);

        // Reset
        checker.Reset();
        CHECK_EQ(checker.Value(), 0);

        // Range constructor & conversion operator
        wstl::Checksum<unsigned int> checker2(chars, chars + 3);
        CHECK_EQ((unsigned int) checker2, 198);
    }

    TEST_CASE("BSDChecksum") {
        // Default constructor
        wstl::BSDChecksum<uint16_t> checker;

        CHECK_EQ(checker.Value(), 0);

        // Push back
        checker.PushBack('!');
        CHECK_EQ(checker.Value(), 33);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        checker.Append(chars, chars + 3);
        CHECK_EQ(checker.Value(), 24696);

        // Reset
        checker.Reset();
        CHECK_EQ(checker.Value(), 0);

        // Range constructor & conversion operator
        wstl::BSDChecksum<uint16_t> checker2(chars, chars + 3);
        CHECK_EQ((uint16_t) checker2, 16500);
    }

    TEST_CASE("XORChecksum") {
        // Default constructor
        wstl::XORChecksum checker;

        CHECK_EQ(checker.Value(), 0);

        // Push back
        checker.PushBack('!');
        CHECK_EQ(checker.Value(), 33);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        checker.Append(chars, chars + 3);
        CHECK_EQ(checker.Value(), 97);

        // Reset
        checker.Reset();
        CHECK_EQ(checker.Value(), 0);

        // Range constructor & conversion operator
        wstl::XORChecksum checker2(chars, chars + 3);
        CHECK_EQ((uint32_t) checker2, 64);
    }

    TEST_CASE("XORRotateChecksum") {
        // Default constructor
        wstl::XORRotateChecksum<uint32_t> checker;

        CHECK_EQ(checker.Value(), 0);

        // Push back
        checker.PushBack('!');
        CHECK_EQ(checker.Value(), 33);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        checker.Append(chars, chars + 3);
        CHECK_EQ(checker.Value(), 203);

        // Reset
        checker.Reset();
        CHECK_EQ(checker.Value(), 0);

        // Range constructor & conversion operator
        wstl::XORRotateChecksum<uint32_t> checker2(chars, chars + 3);
        CHECK_EQ((uint32_t) checker2, 451);
    }

    TEST_CASE("ParityChecksum") {
        // Default constructor
        wstl::ParityChecksum checker;

        CHECK_EQ(checker.Value(), 0);

        // Push back
        checker.PushBack('!');
        CHECK_EQ(checker.Value(), 0);
        
        // Append
        uint8_t chars[] = {'A', 'B', 'C'};
        checker.Append(chars, chars + 3);
        CHECK_EQ(checker.Value(), 1);

        // Reset
        checker.Reset();
        CHECK_EQ(checker.Value(), 0);

        // Range constructor & conversion operator
        wstl::ParityChecksum checker2(chars, chars + 3);
        CHECK_EQ((uint32_t) checker2, 1);
    }
}