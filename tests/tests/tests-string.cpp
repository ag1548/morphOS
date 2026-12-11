#include "catch.hpp"

/*

FIXME: Test non-primitive types...

*/

#include <AG/String.h>

TEST_CASE("Make an empty string") {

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
