#include "catch.hpp"

#include <AG/Vector.h>

TEST_CASE("Make an empty vector") {

    using does_not_matter = int;
    Vector<does_not_matter> vec;

    SECTION("m_data is null") {
        REQUIRE(vec.data() == nullptr);
    }

    SECTION("m_size is 0") {
        REQUIRE(vec.size() == 0);
    }

    SECTION("m_capacity is 0") {
        REQUIRE(vec.capacity() == 0);
    }

    SECTION("empty reports TRUE") {
        REQUIRE(vec.empty() == true);
    }

}

TEST_CASE("Make a vector of length") {

    using does_not_matter = int;
    Vector<does_not_matter> vec(5);

    SECTION("m_data is not null") {
        REQUIRE(vec.data() != nullptr);
    }

    SECTION("m_size is 5") {
        REQUIRE(vec.size() == 5);
    }

    SECTION("m_capacity is greater than or equal to 5") {
        REQUIRE(vec.capacity() >= 5);
    }

    SECTION("empty reports FALSE") {
        REQUIRE(vec.empty() == false);
    }

}

TEST_CASE("Vectors can be iterated") {

    const unsigned int count = 5;
    Vector<unsigned int> test_vec(5);

    for (unsigned int i = 0; i < count; i++) {
        test_vec[i] = i * 3;
    }

    SECTION("Can iterate through the vector") {
        for (unsigned int i = 0; i < count; i++) {
            const unsigned int result = i * 3;
            REQUIRE(test_vec[i] == result);
        }
    }

    SECTION("Should crash") {
        REQUIRE_THROWS(test_vec.at(count));
    }

    SECTION("Should crash for negative index") {
        REQUIRE_THROWS(test_vec.at(-1));
    }
}
