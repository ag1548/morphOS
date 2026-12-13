#include "catch.hpp"

/*

TEST_CASE("") {

    SECTION("") {
    }
}

*/

#include <AG/String.h>

TEST_CASE("Test each constructor") {

    SECTION("Make an empty string") {

        String str;

        SECTION("m_str is null") {
            REQUIRE(str.data() == nullptr);
        }

        SECTION("m_length is 0") {
            REQUIRE(str.size() == 0);
        }

        SECTION("m_capacity is 0") {
            REQUIRE(str.capacity() == 0);
        }

        SECTION("empty reports TRUE") {
            REQUIRE(str.empty() == true);
        }
    }

    SECTION("Construct from char*") {

        char my_ptr[5] = "asdf";

        String str(my_ptr);
        REQUIRE(str.data() != my_ptr);
        REQUIRE(str.size() == 4);
        REQUIRE(str.capacity() >= 4);
        REQUIRE(str.empty() == false);
    }
}
