#include "catch.hpp"

#include <AG/Vector.h>

TEST_CASE("Vectors can be constructed and iterated") {

    const unsigned int count = 5;
    Vector<unsigned int> test_vec(5);

    SECTION("Can iterate through the vector") {
        for (unsigned int i = 0; i < count; i++) {
            test_vec[i] = i * 3;
        }

        for (unsigned int i = 0; i < count; i++) {
            const unsigned int result = i * 3;
            REQUIRE(test_vec[i] == result);
        }
    }

    SECTION("Should crash") {
        REQUIRE_THROWS(test_vec.at(count));
    }
}
