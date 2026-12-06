#include "catch.hpp"

#include <iostream>
#include <iomanip>

/*

FIXME: Test non-primitive types...

*/

#include <AG/DynamicBitmap.h>

TEST_CASE("1-char DynamicBitmap") {

    DynamicBitmap single_char_bitmap(1);

    SECTION("Size matches") {
        REQUIRE(single_char_bitmap.size_chars() == 1);
    }

    SECTION("Bits matches") {
        REQUIRE(single_char_bitmap.size_bits() == 8);
    }

    SECTION("test Reset") {
        single_char_bitmap.set_bit_at(0);
        // single_char_bitmap.set_bit_at(1);
        single_char_bitmap.set_bit_at(2);
        // single_char_bitmap.set_bit_at(3);
        // single_char_bitmap.set_bit_at(4);
        single_char_bitmap.set_bit_at(5);
        // single_char_bitmap.set_bit_at(6);
        single_char_bitmap.set_bit_at(7);

        REQUIRE(single_char_bitmap.bit_at(0) == 1u);
        REQUIRE(single_char_bitmap.bit_at(1) == 0u);
        REQUIRE(single_char_bitmap.bit_at(2) == 1u);
        REQUIRE(single_char_bitmap.bit_at(3) == 0u);
        REQUIRE(single_char_bitmap.bit_at(4) == 0u);
        REQUIRE(single_char_bitmap.bit_at(5) == 1u);
        REQUIRE(single_char_bitmap.bit_at(6) == 0u);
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

    SECTION("test assertions") {
        REQUIRE_THROWS(single_char_bitmap.clear_bit_at(8));
        REQUIRE_THROWS(single_char_bitmap.set_bit_at(8));
        REQUIRE_THROWS(single_char_bitmap.bit_at(8));
    }
}

TEST_CASE("2-char DynamicBitmap") {

    DynamicBitmap double_char_bitmap(2);

    SECTION("Size matches") {
        REQUIRE(double_char_bitmap.size_chars() == 2);
    }

    SECTION("Bits matches") {
        REQUIRE(double_char_bitmap.size_bits() == 16);
    }

    SECTION("test reset") {
        double_char_bitmap.set_bit_at(0);
        double_char_bitmap.set_bit_at(1);
        double_char_bitmap.set_bit_at(2);
        double_char_bitmap.set_bit_at(3);
        double_char_bitmap.set_bit_at(4);
        double_char_bitmap.set_bit_at(5);
        double_char_bitmap.set_bit_at(6);
        double_char_bitmap.set_bit_at(7);

        REQUIRE(double_char_bitmap.bit_at(0) == 1u);
        REQUIRE(double_char_bitmap.bit_at(1) == 1u);
        REQUIRE(double_char_bitmap.bit_at(2) == 1u);
        REQUIRE(double_char_bitmap.bit_at(3) == 1u);
        REQUIRE(double_char_bitmap.bit_at(4) == 1u);
        REQUIRE(double_char_bitmap.bit_at(5) == 1u);
        REQUIRE(double_char_bitmap.bit_at(6) == 1u);
        REQUIRE(double_char_bitmap.bit_at(7) == 1u);

        double_char_bitmap.reset();

        REQUIRE(double_char_bitmap.bit_at(0) == 0);
        REQUIRE(double_char_bitmap.bit_at(1) == 0);
        REQUIRE(double_char_bitmap.bit_at(2) == 0);
        REQUIRE(double_char_bitmap.bit_at(3) == 0);
        REQUIRE(double_char_bitmap.bit_at(4) == 0);
        REQUIRE(double_char_bitmap.bit_at(5) == 0);
        REQUIRE(double_char_bitmap.bit_at(6) == 0);
        REQUIRE(double_char_bitmap.bit_at(7) == 0);
    }

    SECTION("test sets") {

        double_char_bitmap.reset();
        REQUIRE(double_char_bitmap.bit_at(0) == 0);
        REQUIRE(double_char_bitmap.bit_at(1) == 0);
        REQUIRE(double_char_bitmap.bit_at(2) == 0);
        REQUIRE(double_char_bitmap.bit_at(3) == 0);
        REQUIRE(double_char_bitmap.bit_at(4) == 0);
        REQUIRE(double_char_bitmap.bit_at(5) == 0);
        REQUIRE(double_char_bitmap.bit_at(6) == 0);
        REQUIRE(double_char_bitmap.bit_at(7) == 0);

        for (unsigned int i = 0; i < 15; i++) {
            double_char_bitmap.reset();
            double_char_bitmap.set_bit_at(i);
            for (unsigned int j = 0; j < 15; j++) {
                if (j == i) {
                    REQUIRE(double_char_bitmap.bit_at(j) == 1);
                } else {
                    REQUIRE(double_char_bitmap.bit_at(j) == 0);
                }
            }
        }
    }

    SECTION("test assertions") {
        REQUIRE_THROWS(double_char_bitmap.clear_bit_at(16));
        REQUIRE_THROWS(double_char_bitmap.set_bit_at(16));
        REQUIRE_THROWS(double_char_bitmap.bit_at(16));
    }
}

TEST_CASE("Special Member Functions") {

    DynamicBitmap double_char_bitmap(2);

    double_char_bitmap.set_bit_at(0);
    // double_char_bitmap.set_bit_at(1);
    double_char_bitmap.set_bit_at(2);
    // double_char_bitmap.set_bit_at(3);
    // double_char_bitmap.set_bit_at(4);
    double_char_bitmap.set_bit_at(5);
    // double_char_bitmap.set_bit_at(6);
    double_char_bitmap.set_bit_at(7);

    REQUIRE(double_char_bitmap.bit_at(0) == 1u);
    REQUIRE(double_char_bitmap.bit_at(1) == 0u);
    REQUIRE(double_char_bitmap.bit_at(2) == 1u);
    REQUIRE(double_char_bitmap.bit_at(3) == 0u);
    REQUIRE(double_char_bitmap.bit_at(4) == 0u);
    REQUIRE(double_char_bitmap.bit_at(5) == 1u);
    REQUIRE(double_char_bitmap.bit_at(6) == 0u);
    REQUIRE(double_char_bitmap.bit_at(7) == 1u);

    // double_char_bitmap.set_bit_at(8);
    double_char_bitmap.set_bit_at(9);
    // double_char_bitmap.set_bit_at(10);
    double_char_bitmap.set_bit_at(11);
    double_char_bitmap.set_bit_at(12);
    // double_char_bitmap.set_bit_at(13);
    double_char_bitmap.set_bit_at(14);
    // double_char_bitmap.set_bit_at(15);

    REQUIRE(double_char_bitmap.bit_at(8) == 0u);
    REQUIRE(double_char_bitmap.bit_at(9) == 1u);
    REQUIRE(double_char_bitmap.bit_at(10) == 0u);
    REQUIRE(double_char_bitmap.bit_at(11) == 1u);
    REQUIRE(double_char_bitmap.bit_at(12) == 1u);
    REQUIRE(double_char_bitmap.bit_at(13) == 0u);
    REQUIRE(double_char_bitmap.bit_at(14) == 1u);
    REQUIRE(double_char_bitmap.bit_at(15) == 0u);

    SECTION("Copy Constructor") {

        DynamicBitmap other_char_bitmap(double_char_bitmap);

        REQUIRE(other_char_bitmap.bit_at(0) == double_char_bitmap.bit_at(0));
        REQUIRE(other_char_bitmap.bit_at(1) == double_char_bitmap.bit_at(1));
        REQUIRE(other_char_bitmap.bit_at(2) == double_char_bitmap.bit_at(2));
        REQUIRE(other_char_bitmap.bit_at(3) == double_char_bitmap.bit_at(3));
        REQUIRE(other_char_bitmap.bit_at(4) == double_char_bitmap.bit_at(4));
        REQUIRE(other_char_bitmap.bit_at(5) == double_char_bitmap.bit_at(5));
        REQUIRE(other_char_bitmap.bit_at(6) == double_char_bitmap.bit_at(6));
        REQUIRE(other_char_bitmap.bit_at(7) == double_char_bitmap.bit_at(7));

        REQUIRE(other_char_bitmap.bit_at(8) == double_char_bitmap.bit_at(8));
        REQUIRE(other_char_bitmap.bit_at(9) == double_char_bitmap.bit_at(9));
        REQUIRE(other_char_bitmap.bit_at(10) == double_char_bitmap.bit_at(10));
        REQUIRE(other_char_bitmap.bit_at(11) == double_char_bitmap.bit_at(11));
        REQUIRE(other_char_bitmap.bit_at(12) == double_char_bitmap.bit_at(12));
        REQUIRE(other_char_bitmap.bit_at(13) == double_char_bitmap.bit_at(13));
        REQUIRE(other_char_bitmap.bit_at(14) == double_char_bitmap.bit_at(14));
        REQUIRE(other_char_bitmap.bit_at(15) == double_char_bitmap.bit_at(15));

        REQUIRE_THROWS(other_char_bitmap.clear_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.set_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.bit_at(16));

        REQUIRE_THROWS(double_char_bitmap.clear_bit_at(16));
        REQUIRE_THROWS(double_char_bitmap.set_bit_at(16));
        REQUIRE_THROWS(double_char_bitmap.bit_at(16));
    }

    SECTION("Copy Assignment") {
        DynamicBitmap other_char_bitmap = double_char_bitmap;

        REQUIRE(other_char_bitmap.bit_at(0) == double_char_bitmap.bit_at(0));
        REQUIRE(other_char_bitmap.bit_at(1) == double_char_bitmap.bit_at(1));
        REQUIRE(other_char_bitmap.bit_at(2) == double_char_bitmap.bit_at(2));
        REQUIRE(other_char_bitmap.bit_at(3) == double_char_bitmap.bit_at(3));
        REQUIRE(other_char_bitmap.bit_at(4) == double_char_bitmap.bit_at(4));
        REQUIRE(other_char_bitmap.bit_at(5) == double_char_bitmap.bit_at(5));
        REQUIRE(other_char_bitmap.bit_at(6) == double_char_bitmap.bit_at(6));
        REQUIRE(other_char_bitmap.bit_at(7) == double_char_bitmap.bit_at(7));

        REQUIRE(other_char_bitmap.bit_at(8) == double_char_bitmap.bit_at(8));
        REQUIRE(other_char_bitmap.bit_at(9) == double_char_bitmap.bit_at(9));
        REQUIRE(other_char_bitmap.bit_at(10) == double_char_bitmap.bit_at(10));
        REQUIRE(other_char_bitmap.bit_at(11) == double_char_bitmap.bit_at(11));
        REQUIRE(other_char_bitmap.bit_at(12) == double_char_bitmap.bit_at(12));
        REQUIRE(other_char_bitmap.bit_at(13) == double_char_bitmap.bit_at(13));
        REQUIRE(other_char_bitmap.bit_at(14) == double_char_bitmap.bit_at(14));
        REQUIRE(other_char_bitmap.bit_at(15) == double_char_bitmap.bit_at(15));

        REQUIRE_THROWS(other_char_bitmap.clear_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.set_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.bit_at(16));

        REQUIRE_THROWS(double_char_bitmap.clear_bit_at(16));
        REQUIRE_THROWS(double_char_bitmap.set_bit_at(16));
        REQUIRE_THROWS(double_char_bitmap.bit_at(16));
    }

    SECTION("Move Constructor") {
        DynamicBitmap other_char_bitmap(static_cast<DynamicBitmap &&>(double_char_bitmap));

        REQUIRE(other_char_bitmap.bit_at(0) == 1u);
        REQUIRE(other_char_bitmap.bit_at(1) == 0u);
        REQUIRE(other_char_bitmap.bit_at(2) == 1u);
        REQUIRE(other_char_bitmap.bit_at(3) == 0u);
        REQUIRE(other_char_bitmap.bit_at(4) == 0u);
        REQUIRE(other_char_bitmap.bit_at(5) == 1u);
        REQUIRE(other_char_bitmap.bit_at(6) == 0u);
        REQUIRE(other_char_bitmap.bit_at(7) == 1u);

        REQUIRE(other_char_bitmap.bit_at(8) == 0u);
        REQUIRE(other_char_bitmap.bit_at(9) == 1u);
        REQUIRE(other_char_bitmap.bit_at(10) == 0u);
        REQUIRE(other_char_bitmap.bit_at(11) == 1u);
        REQUIRE(other_char_bitmap.bit_at(12) == 1u);
        REQUIRE(other_char_bitmap.bit_at(13) == 0u);
        REQUIRE(other_char_bitmap.bit_at(14) == 1u);
        REQUIRE(other_char_bitmap.bit_at(15) == 0u);

        REQUIRE_THROWS(other_char_bitmap.clear_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.set_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.bit_at(16));

        REQUIRE(double_char_bitmap.size_chars() == 0);
        REQUIRE(double_char_bitmap.data() == nullptr);
    }

    SECTION("Move Assignment") {

        DynamicBitmap other_char_bitmap = static_cast<DynamicBitmap &&>(double_char_bitmap);

        WARN("other_char_bitmap.bit_at(0) == 1u ? " << (other_char_bitmap.bit_at(0) == 1u));
        WARN("other_char_bitmap.bit_at(0)       ? " << other_char_bitmap.bit_at(0));

        REQUIRE(other_char_bitmap.bit_at(0) == 1u);
        REQUIRE(other_char_bitmap.bit_at(1) == 0u);
        REQUIRE(other_char_bitmap.bit_at(2) == 1u);
        REQUIRE(other_char_bitmap.bit_at(3) == 0u);
        REQUIRE(other_char_bitmap.bit_at(4) == 0u);
        REQUIRE(other_char_bitmap.bit_at(5) == 1u);
        REQUIRE(other_char_bitmap.bit_at(6) == 0u);
        REQUIRE(other_char_bitmap.bit_at(7) == 1u);

        REQUIRE(other_char_bitmap.bit_at(8) == 0u);
        REQUIRE(other_char_bitmap.bit_at(9) == 1u);
        REQUIRE(other_char_bitmap.bit_at(10) == 0u);
        REQUIRE(other_char_bitmap.bit_at(11) == 1u);
        REQUIRE(other_char_bitmap.bit_at(12) == 1u);
        REQUIRE(other_char_bitmap.bit_at(13) == 0u);
        REQUIRE(other_char_bitmap.bit_at(14) == 1u);
        REQUIRE(other_char_bitmap.bit_at(15) == 0u);

        REQUIRE_THROWS(other_char_bitmap.clear_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.set_bit_at(16));
        REQUIRE_THROWS(other_char_bitmap.bit_at(16));

        REQUIRE(double_char_bitmap.size_chars() == 0);
        REQUIRE(double_char_bitmap.data() == nullptr);
    }
}
