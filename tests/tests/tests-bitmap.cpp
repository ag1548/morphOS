#include "catch.hpp"

/*

FIXME: Test non-primitive types...

*/

#include <AG/Bitmap.h>

TEST_CASE("1-char Bitmap") {

    Bitmap<1> single_char_bitmap;

    SECTION("Size matches") {
        REQUIRE(single_char_bitmap.size_chars() == 1);
    }

    SECTION("Bits matches") {
        REQUIRE(single_char_bitmap.size_bits() == 8);
    }

    SECTION("test Reset") {
        single_char_bitmap.set_bit_at(0);
        single_char_bitmap.set_bit_at(1);
        single_char_bitmap.set_bit_at(2);
        single_char_bitmap.set_bit_at(3);
        single_char_bitmap.set_bit_at(4);
        single_char_bitmap.set_bit_at(5);
        single_char_bitmap.set_bit_at(6);
        single_char_bitmap.set_bit_at(7);

        REQUIRE(single_char_bitmap.bit_at(0) == 1u);
        REQUIRE(single_char_bitmap.bit_at(1) == 1u);
        REQUIRE(single_char_bitmap.bit_at(2) == 1u);
        REQUIRE(single_char_bitmap.bit_at(3) == 1u);
        REQUIRE(single_char_bitmap.bit_at(4) == 1u);
        REQUIRE(single_char_bitmap.bit_at(5) == 1u);
        REQUIRE(single_char_bitmap.bit_at(6) == 1u);
        REQUIRE(single_char_bitmap.bit_at(7) == 1u);

        single_char_bitmap.reset();

        REQUIRE(single_char_bitmap.bit_at(0) == 0);
        REQUIRE(single_char_bitmap.bit_at(1) == 0);
        REQUIRE(single_char_bitmap.bit_at(2) == 0);
        REQUIRE(single_char_bitmap.bit_at(3) == 0);
        REQUIRE(single_char_bitmap.bit_at(4) == 0);
        REQUIRE(single_char_bitmap.bit_at(5) == 0);
        REQUIRE(single_char_bitmap.bit_at(6) == 0);
        REQUIRE(single_char_bitmap.bit_at(7) == 0);
    }
}
