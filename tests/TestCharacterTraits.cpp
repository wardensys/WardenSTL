// Part of WardenSTL - https://github.com/WardenHD/WardenSTL
// Copyright (c) 2026 Artem Bezruchko (WardenHD)
//
// This file is inspired by the Embedded Template Library (ETL)'s test_char_traits.cpp implementation,
// but it has been re-implemented with custom logic for WardenSTL.
//
// Licensed under the MIT License. See LICENSE file for details.

#include <doctest.h>
#include <wstl/CharacterTraits.hpp>
#include <algorithm>
#include <cwchar>


namespace {
    template<typename T>
    size_t TestLength(const T* text) {
        size_t count = 0;

        while(*text != 0U) {
            ++text;
            ++count;
        }

        return count;
    }
}

TEST_SUITE("CharacterTraits") {
    TEST_CASE("char") {
        typedef wstl::CharacterTraits<char> Template;
        typedef Template::IntegerType IntegerType;
        typedef Template::CharacterType CharacterType;

        // Typedefs
        CHECK((wstl::IsSame<Template::CharacterType, char>::Value));
        CHECK((wstl::IsSame<Template::IntegerType, int>::Value));
        CHECK((wstl::IsSame<Template::OffsetType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<Template::PositionType, size_t>::Value));
        CHECK((wstl::IsSame<Template::StateType, char>::Value));

        CharacterType a = 'A';
        CharacterType b = 'B';

        // Equal
        CHECK(Template::Equal(a, a));
        CHECK_FALSE(Template::Equal(a, b));
        CHECK_FALSE(Template::Equal(b, a));

        // Less than
        CHECK_FALSE(Template::LessThan(a, a));
        CHECK(Template::LessThan(a, b));
        CHECK_FALSE(Template::LessThan(b, a));

        // Length
        const CharacterType str1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CHECK_EQ(Template::Length(str1), TestLength<CharacterType>(str1));

        // Assign
        Template::Assign(a, b);
        CHECK_EQ(a, 'B');

        CharacterType dest1[6];
        CharacterType expected1[6] = {1, 1, 1, 1, 1, 1};

        Template::Assign(dest1, 6, 1);
        CHECK(std::equal(dest1, dest1 + 6, expected1));

        // Move
        CharacterType source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

        CHECK_EQ(Template::Move(source2, source2, 6), source2); // destination == source
        CHECK(std::equal(source2, source2 + 6, expected2));

        CharacterType source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected3[6] = {'A', 'C', 'D', 'E', 'E', 'F'};

        CHECK_EQ(Template::Move(source3 + 1, source3 + 2, 3), source3 + 1); // destination < source
        CHECK(std::equal(source3, source3 + 6, expected3));

        CharacterType source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected4[6] = {'A', 'B', 'B', 'C', 'D', 'F'};

        CHECK_EQ(Template::Move(source4 + 2, source4 + 1, 3), source4 + 2); // destination < source
        CHECK(std::equal(source4, source4 + 6, expected4));

        // Copy
        CharacterType source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType dest5[6];

        CHECK_EQ(Template::Copy(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));

        // Compare
        const CharacterType str2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str3[6] = {'A', 'B', 'C', 'D', 'F', 'F'};
        const CharacterType str4[6] = {'B', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str5[4] = {'A', 'B', 'C', '\0'};
        CHECK_EQ(Template::Compare(str2, str2, 6), 0);
        CHECK_EQ(Template::Compare(str2, str3, 6), -1);
        CHECK_EQ(Template::Compare(str4, str2, 6), 1);
        CHECK_EQ(Template::Compare(str2, str5, 6), 68);

        // Find
        CHECK_EQ(Template::Find(source5, 6, 'D'), source5 + 3);
        CHECK_EQ(Template::Find(source5, 6, 'A'), source5);
        CHECK_EQ(Template::Find(source5, 6, 'F'), source5 + 5);
        CHECK_EQ(Template::Find(source5, 5, 'F'), wstl::NullPointer);

        // To character type
        CHECK_EQ(Template::ToCharacterType(IntegerType(67)), CharacterType(67));

        // To integer type
        CHECK_EQ(Template::ToIntegerType(CharacterType(67)), IntegerType(67));

        // Equals integer type
        CHECK(Template::EqualsIntegerType(1, 1));
        CHECK_FALSE(Template::EqualsIntegerType(0, 1));
        CHECK_FALSE(Template::EqualsIntegerType(1, 0));

        // End of file
        CHECK_NE(Template::EOFValue(), Template::NotEOFValue(Template::EOFValue()));
        CHECK_EQ(Template::EOFValue() + 1, Template::NotEOFValue(Template::EOFValue() + 1));
    }

    TEST_CASE("signed char") {
        typedef wstl::CharacterTraits<signed char> Template;
        typedef Template::IntegerType IntegerType;
        typedef Template::CharacterType CharacterType;

        // Typedefs
        CHECK((wstl::IsSame<Template::CharacterType, signed char>::Value));
        CHECK((wstl::IsSame<Template::IntegerType, int>::Value));
        CHECK((wstl::IsSame<Template::OffsetType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<Template::PositionType, size_t>::Value));
        CHECK((wstl::IsSame<Template::StateType, signed char>::Value));

        CharacterType a = 'A';
        CharacterType b = 'B';

        // Equal
        CHECK(Template::Equal(a, a));
        CHECK_FALSE(Template::Equal(a, b));
        CHECK_FALSE(Template::Equal(b, a));

        // Less than
        CHECK_FALSE(Template::LessThan(a, a));
        CHECK(Template::LessThan(a, b));
        CHECK_FALSE(Template::LessThan(b, a));

        // Length
        const CharacterType str1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CHECK_EQ(Template::Length(str1), TestLength<CharacterType>(str1));

        // Assign
        Template::Assign(a, b);
        CHECK_EQ(a, 'B');

        CharacterType dest1[6];
        CharacterType expected1[6] = {1, 1, 1, 1, 1, 1};

        Template::Assign(dest1, 6, 1);
        CHECK(std::equal(dest1, dest1 + 6, expected1));

        // Move
        CharacterType source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

        CHECK_EQ(Template::Move(source2, source2, 6), source2); // destination == source
        CHECK(std::equal(source2, source2 + 6, expected2));

        CharacterType source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected3[6] = {'A', 'C', 'D', 'E', 'E', 'F'};

        CHECK_EQ(Template::Move(source3 + 1, source3 + 2, 3), source3 + 1); // destination < source
        CHECK(std::equal(source3, source3 + 6, expected3));

        CharacterType source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected4[6] = {'A', 'B', 'B', 'C', 'D', 'F'};

        CHECK_EQ(Template::Move(source4 + 2, source4 + 1, 3), source4 + 2); // destination < source
        CHECK(std::equal(source4, source4 + 6, expected4));

        // Copy
        CharacterType source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType dest5[6];

        CHECK_EQ(Template::Copy(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));

        // Compare
        const CharacterType str2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str3[6] = {'A', 'B', 'C', 'D', 'F', 'F'};
        const CharacterType str4[6] = {'B', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str5[4] = {'A', 'B', 'C', '\0'};
        CHECK_EQ(Template::Compare(str2, str2, 6), 0);
        CHECK_EQ(Template::Compare(str2, str3, 6), -1);
        CHECK_EQ(Template::Compare(str4, str2, 6), 1);
        CHECK_EQ(Template::Compare(str2, str5, 6), 68);

        // Find
        CHECK_EQ(Template::Find(source5, 6, 'D'), source5 + 3);
        CHECK_EQ(Template::Find(source5, 6, 'A'), source5);
        CHECK_EQ(Template::Find(source5, 6, 'F'), source5 + 5);
        CHECK_EQ(Template::Find(source5, 5, 'F'), wstl::NullPointer);

        // To character type
        CHECK_EQ(Template::ToCharacterType(IntegerType(67)), CharacterType(67));

        // To integer type
        CHECK_EQ(Template::ToIntegerType(CharacterType(67)), IntegerType(67));

        // Equals integer type
        CHECK(Template::EqualsIntegerType(1, 1));
        CHECK_FALSE(Template::EqualsIntegerType(0, 1));
        CHECK_FALSE(Template::EqualsIntegerType(1, 0));

        // End of file
        CHECK_NE(Template::EOFValue(), Template::NotEOFValue(Template::EOFValue()));
        CHECK_EQ(Template::EOFValue() + 1, Template::NotEOFValue(Template::EOFValue() + 1));
    }

    TEST_CASE("unsigned char") {
        typedef wstl::CharacterTraits<unsigned char> Template;
        typedef Template::IntegerType IntegerType;
        typedef Template::CharacterType CharacterType;

        // Typedefs
        CHECK((wstl::IsSame<Template::CharacterType, unsigned char>::Value));
        CHECK((wstl::IsSame<Template::IntegerType, int>::Value));
        CHECK((wstl::IsSame<Template::OffsetType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<Template::PositionType, size_t>::Value));
        CHECK((wstl::IsSame<Template::StateType, unsigned char>::Value));

        CharacterType a = 'A';
        CharacterType b = 'B';

        // Equal
        CHECK(Template::Equal(a, a));
        CHECK_FALSE(Template::Equal(a, b));
        CHECK_FALSE(Template::Equal(b, a));

        // Less than
        CHECK_FALSE(Template::LessThan(a, a));
        CHECK(Template::LessThan(a, b));
        CHECK_FALSE(Template::LessThan(b, a));

        // Length
        const CharacterType str1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CHECK_EQ(Template::Length(str1), TestLength<CharacterType>(str1));

        // Assign
        Template::Assign(a, b);
        CHECK_EQ(a, 'B');

        CharacterType dest1[6];
        CharacterType expected1[6] = {1, 1, 1, 1, 1, 1};

        Template::Assign(dest1, 6, 1);
        CHECK(std::equal(dest1, dest1 + 6, expected1));

        // Move
        CharacterType source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

        CHECK_EQ(Template::Move(source2, source2, 6), source2); // destination == source
        CHECK(std::equal(source2, source2 + 6, expected2));

        CharacterType source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected3[6] = {'A', 'C', 'D', 'E', 'E', 'F'};

        CHECK_EQ(Template::Move(source3 + 1, source3 + 2, 3), source3 + 1); // destination < source
        CHECK(std::equal(source3, source3 + 6, expected3));

        CharacterType source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected4[6] = {'A', 'B', 'B', 'C', 'D', 'F'};

        CHECK_EQ(Template::Move(source4 + 2, source4 + 1, 3), source4 + 2); // destination < source
        CHECK(std::equal(source4, source4 + 6, expected4));

        // Copy
        CharacterType source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType dest5[6];

        CHECK_EQ(Template::Copy(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));

        // Compare
        const CharacterType str2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str3[6] = {'A', 'B', 'C', 'D', 'F', 'F'};
        const CharacterType str4[6] = {'B', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str5[4] = {'A', 'B', 'C', '\0'};
        CHECK_EQ(Template::Compare(str2, str2, 6), 0);
        CHECK_EQ(Template::Compare(str2, str3, 6), -1);
        CHECK_EQ(Template::Compare(str4, str2, 6), 1);
        CHECK_EQ(Template::Compare(str2, str5, 6), 68);

        // Find
        CHECK_EQ(Template::Find(source5, 6, 'D'), source5 + 3);
        CHECK_EQ(Template::Find(source5, 6, 'A'), source5);
        CHECK_EQ(Template::Find(source5, 6, 'F'), source5 + 5);
        CHECK_EQ(Template::Find(source5, 5, 'F'), wstl::NullPointer);

        // To character type
        CHECK_EQ(Template::ToCharacterType(IntegerType(67)), CharacterType(67));

        // To integer type
        CHECK_EQ(Template::ToIntegerType(CharacterType(67)), IntegerType(67));

        // Equals integer type
        CHECK(Template::EqualsIntegerType(1, 1));
        CHECK_FALSE(Template::EqualsIntegerType(0, 1));
        CHECK_FALSE(Template::EqualsIntegerType(1, 0));

        // End of file
        CHECK_NE(Template::EOFValue(), Template::NotEOFValue(Template::EOFValue()));
        CHECK_EQ(Template::EOFValue() + 1, Template::NotEOFValue(Template::EOFValue() + 1));
    }

    TEST_CASE("wchar_t") {
        typedef wstl::CharacterTraits<wchar_t> Template;
        typedef Template::IntegerType IntegerType;
        typedef Template::CharacterType CharacterType;

        // Typedefs
        CHECK((wstl::IsSame<Template::CharacterType, wchar_t>::Value));
        CHECK_EQ(sizeof(Template::IntegerType), sizeof(std::wint_t));
        CHECK((wstl::IsSame<Template::OffsetType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<Template::PositionType, size_t>::Value));
        CHECK((wstl::IsSame<Template::StateType, char>::Value));

        CharacterType a = 'A';
        CharacterType b = 'B';

        // Equal
        CHECK(Template::Equal(a, a));
        CHECK_FALSE(Template::Equal(a, b));
        CHECK_FALSE(Template::Equal(b, a));

        // Less than
        CHECK_FALSE(Template::LessThan(a, a));
        CHECK(Template::LessThan(a, b));
        CHECK_FALSE(Template::LessThan(b, a));

        // Length
        const CharacterType str1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CHECK_EQ(Template::Length(str1), TestLength<CharacterType>(str1));

        // Assign
        Template::Assign(a, b);
        CHECK_EQ(a, 'B');

        CharacterType dest1[6];
        CharacterType expected1[6] = {1, 1, 1, 1, 1, 1};

        Template::Assign(dest1, 6, 1);
        CHECK(std::equal(dest1, dest1 + 6, expected1));

        // Move
        CharacterType source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

        CHECK_EQ(Template::Move(source2, source2, 6), source2); // destination == source
        CHECK(std::equal(source2, source2 + 6, expected2));

        CharacterType source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected3[6] = {'A', 'C', 'D', 'E', 'E', 'F'};

        CHECK_EQ(Template::Move(source3 + 1, source3 + 2, 3), source3 + 1); // destination < source
        CHECK(std::equal(source3, source3 + 6, expected3));

        CharacterType source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected4[6] = {'A', 'B', 'B', 'C', 'D', 'F'};

        CHECK_EQ(Template::Move(source4 + 2, source4 + 1, 3), source4 + 2); // destination < source
        CHECK(std::equal(source4, source4 + 6, expected4));

        // Copy
        CharacterType source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType dest5[6];

        CHECK_EQ(Template::Copy(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));

        // Compare
        const CharacterType str2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str3[6] = {'A', 'B', 'C', 'D', 'F', 'F'};
        const CharacterType str4[6] = {'B', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str5[4] = {'A', 'B', 'C', '\0'};
        CHECK_EQ(Template::Compare(str2, str2, 6), 0);
        CHECK_EQ(Template::Compare(str2, str3, 6), -1);
        CHECK_EQ(Template::Compare(str4, str2, 6), 1);
        CHECK_EQ(Template::Compare(str2, str5, 6), 68);

        // Find
        CHECK_EQ(Template::Find(source5, 6, 'D'), source5 + 3);
        CHECK_EQ(Template::Find(source5, 6, 'A'), source5);
        CHECK_EQ(Template::Find(source5, 6, 'F'), source5 + 5);
        CHECK_EQ(Template::Find(source5, 5, 'F'), wstl::NullPointer);

        // To character type
        CHECK_EQ(Template::ToCharacterType(IntegerType(67)), CharacterType(67));

        // To integer type
        CHECK_EQ(Template::ToIntegerType(CharacterType(67)), IntegerType(67));

        // Equals integer type
        CHECK(Template::EqualsIntegerType(1, 1));
        CHECK_FALSE(Template::EqualsIntegerType(0, 1));
        CHECK_FALSE(Template::EqualsIntegerType(1, 0));

        // End of file
        CHECK_NE(Template::EOFValue(), Template::NotEOFValue(Template::EOFValue()));
        CHECK_EQ(Template::EOFValue() + 1, Template::NotEOFValue(Template::EOFValue() + 1));
    }

    #ifdef __WSTL_CXX20__
    TEST_CASE("char8_t") {
        typedef wstl::CharacterTraits<char8_t> Template;
        typedef Template::IntegerType IntegerType;
        typedef Template::CharacterType CharacterType;

        // Typedefs
        CHECK((wstl::IsSame<Template::CharacterType, char8_t>::Value));
        CHECK((wstl::IsSame<Template::IntegerType, unsigned int>::Value));
        CHECK((wstl::IsSame<Template::OffsetType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<Template::PositionType, size_t>::Value));
        CHECK((wstl::IsSame<Template::StateType, char>::Value));

        CharacterType a = 'A';
        CharacterType b = 'B';

        // Equal
        CHECK(Template::Equal(a, a));
        CHECK_FALSE(Template::Equal(a, b));
        CHECK_FALSE(Template::Equal(b, a));

        // Less than
        CHECK_FALSE(Template::LessThan(a, a));
        CHECK(Template::LessThan(a, b));
        CHECK_FALSE(Template::LessThan(b, a));

        // Length
        const CharacterType str1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CHECK_EQ(Template::Length(str1), TestLength<CharacterType>(str1));

        // Assign
        Template::Assign(a, b);
        CHECK_EQ(a, 'B');

        CharacterType dest1[6];
        CharacterType expected1[6] = {1, 1, 1, 1, 1, 1};

        Template::Assign(dest1, 6, 1);
        CHECK(std::equal(dest1, dest1 + 6, expected1));

        // Move
        CharacterType source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

        CHECK_EQ(Template::Move(source2, source2, 6), source2); // destination == source
        CHECK(std::equal(source2, source2 + 6, expected2));

        CharacterType source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected3[6] = {'A', 'C', 'D', 'E', 'E', 'F'};

        CHECK_EQ(Template::Move(source3 + 1, source3 + 2, 3), source3 + 1); // destination < source
        CHECK(std::equal(source3, source3 + 6, expected3));

        CharacterType source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected4[6] = {'A', 'B', 'B', 'C', 'D', 'F'};

        CHECK_EQ(Template::Move(source4 + 2, source4 + 1, 3), source4 + 2); // destination < source
        CHECK(std::equal(source4, source4 + 6, expected4));

        // Copy
        CharacterType source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType dest5[6];

        CHECK_EQ(Template::Copy(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));

        // Compare
        const CharacterType str2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str3[6] = {'A', 'B', 'C', 'D', 'F', 'F'};
        const CharacterType str4[6] = {'B', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str5[4] = {'A', 'B', 'C', '\0'};
        CHECK_EQ(Template::Compare(str2, str2, 6), 0);
        CHECK_EQ(Template::Compare(str2, str3, 6), -1);
        CHECK_EQ(Template::Compare(str4, str2, 6), 1);
        CHECK_EQ(Template::Compare(str2, str5, 6), 68);

        // Find
        CHECK_EQ(Template::Find(source5, 6, 'D'), source5 + 3);
        CHECK_EQ(Template::Find(source5, 6, 'A'), source5);
        CHECK_EQ(Template::Find(source5, 6, 'F'), source5 + 5);
        CHECK_EQ(Template::Find(source5, 5, 'F'), wstl::NullPointer);

        // To character type
        CHECK_EQ(Template::ToCharacterType(IntegerType(67)), CharacterType(67));

        // To integer type
        CHECK_EQ(Template::ToIntegerType(CharacterType(67)), IntegerType(67));

        // Equals integer type
        CHECK(Template::EqualsIntegerType(1, 1));
        CHECK_FALSE(Template::EqualsIntegerType(0, 1));
        CHECK_FALSE(Template::EqualsIntegerType(1, 0));

        // End of file
        CHECK_NE(Template::EOFValue(), Template::NotEOFValue(Template::EOFValue()));
        CHECK_EQ(Template::EOFValue() + 1, Template::NotEOFValue(Template::EOFValue() + 1));
    }
    #endif

    #ifdef __WSTL_CXX11__
    TEST_CASE("char16_t") {
        typedef wstl::CharacterTraits<char16_t> Template;
        typedef Template::IntegerType IntegerType;
        typedef Template::CharacterType CharacterType;

        // Typedefs
        CHECK((wstl::IsSame<Template::CharacterType, char16_t>::Value));
        CHECK((wstl::IsSame<Template::IntegerType, uint_least16_t>::Value));
        CHECK((wstl::IsSame<Template::OffsetType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<Template::PositionType, size_t>::Value));
        CHECK((wstl::IsSame<Template::StateType, char>::Value));

        CharacterType a = 'A';
        CharacterType b = 'B';

        // Equal
        CHECK(Template::Equal(a, a));
        CHECK_FALSE(Template::Equal(a, b));
        CHECK_FALSE(Template::Equal(b, a));

        // Less than
        CHECK_FALSE(Template::LessThan(a, a));
        CHECK(Template::LessThan(a, b));
        CHECK_FALSE(Template::LessThan(b, a));

        // Length
        const CharacterType str1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CHECK_EQ(Template::Length(str1), TestLength<CharacterType>(str1));

        // Assign
        Template::Assign(a, b);
        CHECK_EQ(a, 'B');

        CharacterType dest1[6];
        CharacterType expected1[6] = {1, 1, 1, 1, 1, 1};

        Template::Assign(dest1, 6, 1);
        CHECK(std::equal(dest1, dest1 + 6, expected1));

        // Move
        CharacterType source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

        CHECK_EQ(Template::Move(source2, source2, 6), source2); // destination == source
        CHECK(std::equal(source2, source2 + 6, expected2));

        CharacterType source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected3[6] = {'A', 'C', 'D', 'E', 'E', 'F'};

        CHECK_EQ(Template::Move(source3 + 1, source3 + 2, 3), source3 + 1); // destination < source
        CHECK(std::equal(source3, source3 + 6, expected3));

        CharacterType source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected4[6] = {'A', 'B', 'B', 'C', 'D', 'F'};

        CHECK_EQ(Template::Move(source4 + 2, source4 + 1, 3), source4 + 2); // destination < source
        CHECK(std::equal(source4, source4 + 6, expected4));

        // Copy
        CharacterType source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType dest5[6];

        CHECK_EQ(Template::Copy(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));

        // Compare
        const CharacterType str2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str3[6] = {'A', 'B', 'C', 'D', 'F', 'F'};
        const CharacterType str4[6] = {'B', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str5[4] = {'A', 'B', 'C', '\0'};
        CHECK_EQ(Template::Compare(str2, str2, 6), 0);
        CHECK_EQ(Template::Compare(str2, str3, 6), -1);
        CHECK_EQ(Template::Compare(str4, str2, 6), 1);
        CHECK_EQ(Template::Compare(str2, str5, 6), 68);

        // Find
        CHECK_EQ(Template::Find(source5, 6, 'D'), source5 + 3);
        CHECK_EQ(Template::Find(source5, 6, 'A'), source5);
        CHECK_EQ(Template::Find(source5, 6, 'F'), source5 + 5);
        CHECK_EQ(Template::Find(source5, 5, 'F'), wstl::NullPointer);

        // To character type
        CHECK_EQ(Template::ToCharacterType(IntegerType(67)), CharacterType(67));

        // To integer type
        CHECK_EQ(Template::ToIntegerType(CharacterType(67)), IntegerType(67));

        // Equals integer type
        CHECK(Template::EqualsIntegerType(1, 1));
        CHECK_FALSE(Template::EqualsIntegerType(0, 1));
        CHECK_FALSE(Template::EqualsIntegerType(1, 0));

        // End of file
        CHECK_NE(Template::EOFValue(), Template::NotEOFValue(Template::EOFValue()));
        // CHECK_EQ(Template::EOFValue() + 1, Template::NotEOFValue(Template::EOFValue() + 1));
    }

    TEST_CASE("char32_t") {
        typedef wstl::CharacterTraits<char32_t> Template;
        typedef Template::IntegerType IntegerType;
        typedef Template::CharacterType CharacterType;

        // Typedefs
        CHECK((wstl::IsSame<Template::CharacterType, char32_t>::Value));
        CHECK((wstl::IsSame<Template::IntegerType, uint_least32_t>::Value));
        CHECK((wstl::IsSame<Template::OffsetType, ptrdiff_t>::Value));
        CHECK((wstl::IsSame<Template::PositionType, size_t>::Value));
        CHECK((wstl::IsSame<Template::StateType, char>::Value));

        CharacterType a = 'A';
        CharacterType b = 'B';

        // Equal
        CHECK(Template::Equal(a, a));
        CHECK_FALSE(Template::Equal(a, b));
        CHECK_FALSE(Template::Equal(b, a));

        // Less than
        CHECK_FALSE(Template::LessThan(a, a));
        CHECK(Template::LessThan(a, b));
        CHECK_FALSE(Template::LessThan(b, a));

        // Length
        const CharacterType str1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CHECK_EQ(Template::Length(str1), TestLength<CharacterType>(str1));

        // Assign
        Template::Assign(a, b);
        CHECK_EQ(a, 'B');

        CharacterType dest1[6];
        CharacterType expected1[6] = {1, 1, 1, 1, 1, 1};

        Template::Assign(dest1, 6, 1);
        CHECK(std::equal(dest1, dest1 + 6, expected1));

        // Move
        CharacterType source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};

        CHECK_EQ(Template::Move(source2, source2, 6), source2); // destination == source
        CHECK(std::equal(source2, source2 + 6, expected2));

        CharacterType source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected3[6] = {'A', 'C', 'D', 'E', 'E', 'F'};

        CHECK_EQ(Template::Move(source3 + 1, source3 + 2, 3), source3 + 1); // destination < source
        CHECK(std::equal(source3, source3 + 6, expected3));

        CharacterType source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType expected4[6] = {'A', 'B', 'B', 'C', 'D', 'F'};

        CHECK_EQ(Template::Move(source4 + 2, source4 + 1, 3), source4 + 2); // destination < source
        CHECK(std::equal(source4, source4 + 6, expected4));

        // Copy
        CharacterType source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        CharacterType dest5[6];

        CHECK_EQ(Template::Copy(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));

        // Compare
        const CharacterType str2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str3[6] = {'A', 'B', 'C', 'D', 'F', 'F'};
        const CharacterType str4[6] = {'B', 'B', 'C', 'D', 'E', 'F'};
        const CharacterType str5[4] = {'A', 'B', 'C', '\0'};
        CHECK_EQ(Template::Compare(str2, str2, 6), 0);
        CHECK_EQ(Template::Compare(str2, str3, 6), -1);
        CHECK_EQ(Template::Compare(str4, str2, 6), 1);
        CHECK_EQ(Template::Compare(str2, str5, 6), 68);

        // Find
        CHECK_EQ(Template::Find(source5, 6, 'D'), source5 + 3);
        CHECK_EQ(Template::Find(source5, 6, 'A'), source5);
        CHECK_EQ(Template::Find(source5, 6, 'F'), source5 + 5);
        CHECK_EQ(Template::Find(source5, 5, 'F'), wstl::NullPointer);

        // To character type
        CHECK_EQ(Template::ToCharacterType(IntegerType(67)), CharacterType(67));

        // To integer type
        CHECK_EQ(Template::ToIntegerType(CharacterType(67)), IntegerType(67));

        // Equals integer type
        CHECK(Template::EqualsIntegerType(1, 1));
        CHECK_FALSE(Template::EqualsIntegerType(0, 1));
        CHECK_FALSE(Template::EqualsIntegerType(1, 0));

        // End of file
        CHECK_NE(Template::EOFValue(), Template::NotEOFValue(Template::EOFValue()));
        CHECK_EQ(Template::EOFValue() + 1, Template::NotEOFValue(Template::EOFValue() + 1));
    }
    #endif

    TEST_CASE("string Length") {
        // char
        CHECK_EQ(wstl::string::Length("ABCD"), 4);

        // unsigned char
        const unsigned char str1[] = {'A', 'B', 'C', 'D', '\0'};
        CHECK_EQ(wstl::string::Length(str1), 4);

        // signed char
        const signed char str2[] = {'A', 'B', 'C', 'D', '\0'};
        CHECK_EQ(wstl::string::Length(str2), 4);

        // wchar_t
        const wchar_t str3[] = {'A', 'B', 'C', 'D', '\0'};
        CHECK_EQ(wstl::string::Length(str3), 4);

        #ifdef __WSTL_CXX20__
        // unsigned char
        const unsigned char str4[] = {'A', 'B', 'C', 'D', '\0'};
        CHECK_EQ(wstl::string::Length(str4), 4);
        #endif

        #ifdef __WSTL_CXX11__
        // char16_t
        const char16_t str5[] = {'A', 'B', 'C', 'D', '\0'};
        CHECK_EQ(wstl::string::Length(str5), 4);

        // char32_t
        const char32_t str6[] = {'A', 'B', 'C', 'D', '\0'};
        CHECK_EQ(wstl::string::Length(str6), 4);
        #endif
    }

    TEST_CASE("string Compare") {
        // char
        const char cstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const char cstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const char cstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const char cstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::Compare(cstr1, cstr1), 0);
        CHECK_EQ(wstl::string::Compare(cstr1, cstr2), -1);
        CHECK_EQ(wstl::string::Compare(cstr1, cstr3), 1);
        CHECK_EQ(wstl::string::Compare(cstr1, cstr4), 68);

        // unsigned char
        const unsigned char ucstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const unsigned char ucstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const unsigned char ucstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const unsigned char ucstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::Compare(ucstr1, ucstr1), 0);
        CHECK_EQ(wstl::string::Compare(ucstr1, ucstr2), -1);
        CHECK_EQ(wstl::string::Compare(ucstr1, ucstr3), 1);
        CHECK_EQ(wstl::string::Compare(ucstr1, ucstr4), 68);

        // signed char
        const signed char scstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const signed char scstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const signed char scstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const signed char scstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::Compare(scstr1, scstr1), 0);
        CHECK_EQ(wstl::string::Compare(scstr1, scstr2), -1);
        CHECK_EQ(wstl::string::Compare(scstr1, scstr3), 1);
        CHECK_EQ(wstl::string::Compare(scstr1, scstr4), 68);

        // wchar_t
        const wchar_t wstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const wchar_t wstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const wchar_t wstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const wchar_t wstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::Compare(wstr1, wstr1), 0);
        CHECK_EQ(wstl::string::Compare(wstr1, wstr2), -1);
        CHECK_EQ(wstl::string::Compare(wstr1, wstr3), 1);
        CHECK_EQ(wstl::string::Compare(wstr1, wstr4), 68);

        #ifdef __WSTL_CXX20__
        // char8_t
        const char8_t c8str1[] = {'A', 'B', 'C', 'D', '\0'};
        const char8_t c8str2[] = {'A', 'B', 'D', 'D', '\0'};
        const char8_t c8str3[] = {'A', 'B', 'B', 'D', '\0'};
        const char8_t c8str4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::Compare(c8str1, c8str1), 0);
        CHECK_EQ(wstl::string::Compare(c8str1, c8str2), -1);
        CHECK_EQ(wstl::string::Compare(c8str1, c8str3), 1);
        CHECK_EQ(wstl::string::Compare(c8str1, c8str4), 68);
        #endif

        #ifdef __WSTL_CXX11__
        // char16_t
        const char16_t c16str1[] = {'A', 'B', 'C', 'D', '\0'};
        const char16_t c16str2[] = {'A', 'B', 'D', 'D', '\0'};
        const char16_t c16str3[] = {'A', 'B', 'B', 'D', '\0'};
        const char16_t c16str4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::Compare(c16str1, c16str1), 0);
        CHECK_EQ(wstl::string::Compare(c16str1, c16str2), -1);
        CHECK_EQ(wstl::string::Compare(c16str1, c16str3), 1);
        CHECK_EQ(wstl::string::Compare(c16str1, c16str4), 68);

        // char32_t
        const char32_t c32str1[] = {'A', 'B', 'C', 'D', '\0'};
        const char32_t c32str2[] = {'A', 'B', 'D', 'D', '\0'};
        const char32_t c32str3[] = {'A', 'B', 'B', 'D', '\0'};
        const char32_t c32str4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::Compare(c32str1, c32str1), 0);
        CHECK_EQ(wstl::string::Compare(c32str1, c32str2), -1);
        CHECK_EQ(wstl::string::Compare(c32str1, c32str3), 1);
        CHECK_EQ(wstl::string::Compare(c32str1, c32str4), 68);
        #endif
    }

    TEST_CASE("string CompareInRange") {
        // char
        const char cstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const char cstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const char cstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const char cstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::CompareInRange(cstr1, cstr1, 5), 0);
        CHECK_EQ(wstl::string::CompareInRange(cstr1, cstr2, 5), -1);
        CHECK_EQ(wstl::string::CompareInRange(cstr1, cstr3, 5), 1);
        CHECK_EQ(wstl::string::CompareInRange(cstr1, cstr4, 5), 68);

        // unsigned char
        const unsigned char ucstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const unsigned char ucstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const unsigned char ucstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const unsigned char ucstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::CompareInRange(ucstr1, ucstr1, 5), 0);
        CHECK_EQ(wstl::string::CompareInRange(ucstr1, ucstr2, 5), -1);
        CHECK_EQ(wstl::string::CompareInRange(ucstr1, ucstr3, 5), 1);
        CHECK_EQ(wstl::string::CompareInRange(ucstr1, ucstr4, 5), 68);

        // signed char
        const signed char scstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const signed char scstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const signed char scstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const signed char scstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::CompareInRange(scstr1, scstr1, 5), 0);
        CHECK_EQ(wstl::string::CompareInRange(scstr1, scstr2, 5), -1);
        CHECK_EQ(wstl::string::CompareInRange(scstr1, scstr3, 5), 1);
        CHECK_EQ(wstl::string::CompareInRange(scstr1, scstr4, 5), 68);

        // wchar_t
        const wchar_t wstr1[] = {'A', 'B', 'C', 'D', '\0'};
        const wchar_t wstr2[] = {'A', 'B', 'D', 'D', '\0'};
        const wchar_t wstr3[] = {'A', 'B', 'B', 'D', '\0'};
        const wchar_t wstr4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::CompareInRange(wstr1, wstr1, 5), 0);
        CHECK_EQ(wstl::string::CompareInRange(wstr1, wstr2, 5), -1);
        CHECK_EQ(wstl::string::CompareInRange(wstr1, wstr3, 5), 1);
        CHECK_EQ(wstl::string::CompareInRange(wstr1, wstr4, 5), 68);

        #ifdef __WSTL_CXX20__
        // char8_t
        const char8_t c8str1[] = {'A', 'B', 'C', 'D', '\0'};
        const char8_t c8str2[] = {'A', 'B', 'D', 'D', '\0'};
        const char8_t c8str3[] = {'A', 'B', 'B', 'D', '\0'};
        const char8_t c8str4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::CompareInRange(c8str1, c8str1, 5), 0);
        CHECK_EQ(wstl::string::CompareInRange(c8str1, c8str2, 5), -1);
        CHECK_EQ(wstl::string::CompareInRange(c8str1, c8str3, 5), 1);
        CHECK_EQ(wstl::string::CompareInRange(c8str1, c8str4, 5), 68);
        #endif

        #ifdef __WSTL_CXX11__
        // char16_t
        const char16_t c16str1[] = {'A', 'B', 'C', 'D', '\0'};
        const char16_t c16str2[] = {'A', 'B', 'D', 'D', '\0'};
        const char16_t c16str3[] = {'A', 'B', 'B', 'D', '\0'};
        const char16_t c16str4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::CompareInRange(c16str1, c16str1, 5), 0);
        CHECK_EQ(wstl::string::CompareInRange(c16str1, c16str2, 5), -1);
        CHECK_EQ(wstl::string::CompareInRange(c16str1, c16str3, 5), 1);
        CHECK_EQ(wstl::string::CompareInRange(c16str1, c16str4, 5), 68);

        // char32_t
        const char32_t c32str1[] = {'A', 'B', 'C', 'D', '\0'};
        const char32_t c32str2[] = {'A', 'B', 'D', 'D', '\0'};
        const char32_t c32str3[] = {'A', 'B', 'B', 'D', '\0'};
        const char32_t c32str4[] = {'A', 'B', 'C', '\0'};

        CHECK_EQ(wstl::string::CompareInRange(c32str1, c32str1, 5), 0);
        CHECK_EQ(wstl::string::CompareInRange(c32str1, c32str2, 5), -1);
        CHECK_EQ(wstl::string::CompareInRange(c32str1, c32str3, 5), 1);
        CHECK_EQ(wstl::string::CompareInRange(c32str1, c32str4, 5), 68);
        #endif
    }

    TEST_CASE("string Copy") {
        // char
        const char source1[7] = {'A', 'B', 'C', 'D', 'E', 'F', '\0'};
        char dest1[7];

        CHECK_EQ(wstl::string::Copy(dest1, source1), dest1);
        CHECK(std::equal(source1, source1 + 7, dest1));

        // signed char
        const signed char source2[7] = {'A', 'B', 'C', 'D', 'E', 'F', '\0'};
        signed char dest2[7];

        CHECK_EQ(wstl::string::Copy(dest2, source2), dest2);
        CHECK(std::equal(source2, source2 + 7, dest2));

        // unsigned char
        const unsigned char source3[7] = {'A', 'B', 'C', 'D', 'E', 'F', '\0'};
        unsigned char dest3[7];

        CHECK_EQ(wstl::string::Copy(dest3, source3), dest3);
        CHECK(std::equal(source3, source3 + 7, dest3));

        // wchar_t
        const wchar_t source4[7] = {'A', 'B', 'C', 'D', 'E', 'F', '\0'};
        wchar_t dest4[7];

        CHECK_EQ(wstl::string::Copy(dest4, source4), dest4);
        CHECK(std::equal(source4, source4 + 7, dest4));

        #ifdef __WSTL_CXX20__
        // char8_t
        const char8_t source5[7] = {'A', 'B', 'C', 'D', 'E', 'F', '\0'};
        char8_t dest5[7];

        CHECK_EQ(wstl::string::Copy(dest5, source5), dest5);
        CHECK(std::equal(source5, source5 + 7, dest5));
        #endif

        #ifdef __WSTL_CXX11__
        // char16_t
        const char16_t source6[7] = {'A', 'B', 'C', 'D', 'E', 'F', '\0'};
        char16_t dest6[7];

        CHECK_EQ(wstl::string::Copy(dest6, source6), dest6);
        CHECK(std::equal(source6, source6 + 7, dest6));

        // char32_t
        const char32_t source7[7] = {'A', 'B', 'C', 'D', 'E', 'F', '\0'};
        char32_t dest7[7];

        CHECK_EQ(wstl::string::Copy(dest7, source7), dest7);
        CHECK(std::equal(source7, source7 + 7, dest7));
        #endif
    }

    TEST_CASE("string CopyInRange") {
        // char
        const char source1[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        char dest1[6];

        CHECK_EQ(wstl::string::CopyInRange(dest1, source1, 6), dest1);
        CHECK(std::equal(source1, source1 + 6, dest1));

        // signed char
        const signed char source2[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        signed char dest2[6];

        CHECK_EQ(wstl::string::CopyInRange(dest2, source2, 6), dest2);
        CHECK(std::equal(source2, source2 + 6, dest2));

        // unsigned char
        const unsigned char source3[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        unsigned char dest3[6];

        CHECK_EQ(wstl::string::CopyInRange(dest3, source3, 6), dest3);
        CHECK(std::equal(source3, source3 + 6, dest3));

        // wchar_t
        const wchar_t source4[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        wchar_t dest4[6];

        CHECK_EQ(wstl::string::CopyInRange(dest4, source4, 6), dest4);
        CHECK(std::equal(source4, source4 + 6, dest4));

        #ifdef __WSTL_CXX20__
        // char8_t
        const char8_t source5[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        char8_t dest5[6];

        CHECK_EQ(wstl::string::CopyInRange(dest5, source5, 6), dest5);
        CHECK(std::equal(source5, source5 + 6, dest5));
        #endif

        #ifdef __WSTL_CXX11__
        // char16_t
        const char16_t source6[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        char16_t dest6[6];

        CHECK_EQ(wstl::string::CopyInRange(dest6, source6, 6), dest6);
        CHECK(std::equal(source6, source6 + 6, dest6));

        // char32_t
        const char32_t source7[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
        char32_t dest7[6];

        CHECK_EQ(wstl::string::CopyInRange(dest7, source7, 6), dest7);
        CHECK(std::equal(source7, source7 + 6, dest7));
        #endif
    }
}