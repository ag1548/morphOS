#include "catch.hpp"

/*

FIXME: Test non-primitive types...

*/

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

    const unsigned int   count = 5;
    Vector<unsigned int> test_vec(count);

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

// Covered by other tests...
// TEST_CASE("Test subscript operator") {
//     ...
// }

TEST_CASE("Test front()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        REQUIRE_THROWS(test_vec.front());
    }

    SECTION("On Nonempty Vec") {
        const unsigned int   count = 5;
        Vector<unsigned int> test_vec(count);
        for (unsigned int i = 0; i < count; i++) {
            test_vec[i] = (i + 1) * 3;
        }
        REQUIRE(test_vec.front() == 3);
        REQUIRE(&(test_vec.front()) == &(test_vec[0]));
    }
}

TEST_CASE("Test back()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        REQUIRE_THROWS(test_vec.back());
    }

    SECTION("On Nonempty Vec") {
        const unsigned int   count = 5;
        Vector<unsigned int> test_vec(count);
        for (unsigned int i = 0; i < count; i++) {
            test_vec[i] = (i + 1) * 4;
        }
        REQUIRE(test_vec.back() == 20);
        REQUIRE(&(test_vec.back()) == &(test_vec[4]));
    }
}

TEST_CASE("Test data()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        REQUIRE(test_vec.data() == nullptr);
    }

    SECTION("On Nonempty Vec") {
        const unsigned int   count = 5;
        Vector<unsigned int> test_vec(count);
        for (unsigned int i = 0; i < count; i++) {
            test_vec[i] = (i + 1) * 5;
        }
        REQUIRE(test_vec.data() == &(test_vec[0]));
    }
}

TEST_CASE("Test empty()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        REQUIRE(test_vec.empty() == true);
    }

    SECTION("On Nonempty Vec") {
        const unsigned int   count = 5;
        Vector<unsigned int> test_vec(count);
        REQUIRE(test_vec.empty() == false);
    }
}

TEST_CASE("Test size()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        REQUIRE(test_vec.size() == 0);
    }

    SECTION("On Nonempty Vec") {
        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);
        REQUIRE(test_vec.size() == 10);
    }
}

TEST_CASE("Test capacity()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        REQUIRE(test_vec.capacity() == 0);
    }

    SECTION("On Nonempty Vec") {
        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);
        REQUIRE(test_vec.capacity() >= 10);
    }
}

TEST_CASE("Test resize()") {

    SECTION("On Empty Vec - Grow") {
        Vector<unsigned int> test_vec;
        REQUIRE(test_vec.size() == 0);
        REQUIRE(test_vec.capacity() == 0);

        test_vec.resize(20);
        REQUIRE(test_vec.size() == 20);
        REQUIRE(test_vec.capacity() >= 20);
    }

    SECTION("On Nonempty Vec - Grow") {
        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);

        REQUIRE(test_vec.size() == 10);
        REQUIRE(test_vec.capacity() >= 10);

        test_vec.resize(30);
        REQUIRE(test_vec.size() == 30);
        REQUIRE(test_vec.capacity() >= 30);
    }

    SECTION("On Nonempty Vec - Shrink") {
        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);

        REQUIRE(test_vec.size() == 10);
        REQUIRE(test_vec.capacity() >= 10);

        test_vec.resize(5);
        REQUIRE(test_vec.size() == 5);
        REQUIRE(test_vec.capacity() >= 5);
    }
}

TEST_CASE("Test assign()") {

    SECTION("On Empty Vec - Grow") {

        const unsigned int count = 7;
        const unsigned int value = 8;

        Vector<unsigned int> test_vec;
        test_vec.assign(count, value);
        REQUIRE(test_vec.size() == count);
        REQUIRE(test_vec.capacity() >= count);
        for (unsigned int i = 0; i < count; i++) {
            REQUIRE(test_vec.at(i) == value);
        }
    }

    SECTION("On Nonempty Vec - Grow") {

        const unsigned int count     = 10;
        const unsigned int new_count = 30;
        const unsigned int value     = 12;

        Vector<unsigned int> test_vec(count);
        test_vec.assign(new_count, value);

        REQUIRE(test_vec.size() == new_count);
        REQUIRE(test_vec.capacity() >= new_count);
        for (unsigned int i = 0; i < new_count; i++) {
            REQUIRE(test_vec.at(i) == value);
        }
    }

    SECTION("On Nonempty Vec - Shrink") {

        const unsigned int count     = 10;
        const unsigned int new_count = 5;
        const unsigned int value     = 13;

        Vector<unsigned int> test_vec(count);
        test_vec.assign(new_count, value);

        REQUIRE(test_vec.size() == new_count);
        REQUIRE(test_vec.capacity() >= new_count);
        for (unsigned int i = 0; i < new_count; i++) {
            REQUIRE(test_vec.at(i) == value);
        }
    }
}

TEST_CASE("Test pop_back()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        REQUIRE_THROWS(test_vec.pop_back());
    }

    SECTION("On Nonempty Vec") {
        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);
        for (unsigned int i = 0; i < count; i++) {
            test_vec[i] = (i + 1) * 3;
        }

        REQUIRE(test_vec.size() == 10);
        REQUIRE(test_vec.capacity() >= 10);

        REQUIRE(test_vec.at(0) == 3);
        REQUIRE(test_vec.at(1) == 6);
        REQUIRE(test_vec.at(2) == 9);
        REQUIRE(test_vec.at(3) == 12);
        REQUIRE(test_vec.at(4) == 15);
        REQUIRE(test_vec.at(5) == 18);
        REQUIRE(test_vec.at(6) == 21);
        REQUIRE(test_vec.at(7) == 24);
        REQUIRE(test_vec.at(8) == 27);
        REQUIRE(test_vec.at(9) == 30);

        test_vec.pop_back();

        REQUIRE(test_vec.size() == 9);
        REQUIRE(test_vec.capacity() >= 9);

        REQUIRE(test_vec.at(0) == 3);
        REQUIRE(test_vec.at(1) == 6);
        REQUIRE(test_vec.at(2) == 9);
        REQUIRE(test_vec.at(3) == 12);
        REQUIRE(test_vec.at(4) == 15);
        REQUIRE(test_vec.at(5) == 18);
        REQUIRE(test_vec.at(6) == 21);
        REQUIRE(test_vec.at(7) == 24);
        REQUIRE(test_vec.at(8) == 27);

        REQUIRE_THROWS(test_vec.at(9));

        test_vec.pop_back();

        REQUIRE(test_vec.size() == 8);
        REQUIRE(test_vec.capacity() >= 8);

        REQUIRE(test_vec.at(0) == 3);
        REQUIRE(test_vec.at(1) == 6);
        REQUIRE(test_vec.at(2) == 9);
        REQUIRE(test_vec.at(3) == 12);
        REQUIRE(test_vec.at(4) == 15);
        REQUIRE(test_vec.at(5) == 18);
        REQUIRE(test_vec.at(6) == 21);
        REQUIRE(test_vec.at(7) == 24);

        REQUIRE_THROWS(test_vec.at(8));
        REQUIRE_THROWS(test_vec.at(9));
    }
}

TEST_CASE("Test clear()") {

    SECTION("On Empty Vec - Should be all good...") {
        Vector<unsigned int> test_vec;
        test_vec.clear();
    }

    SECTION("On Nonempty Vec") {

        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);
        for (unsigned int i = 0; i < count; i++) {
            test_vec[i] = (i + 1) * 3;
        }

        REQUIRE(test_vec.size() == 10);
        REQUIRE(test_vec.capacity() >= 10);

        test_vec.clear();

        REQUIRE(test_vec.data() == nullptr);
        REQUIRE(test_vec.size() == 0);
        REQUIRE(test_vec.capacity() == 0);
    }

    SECTION("On resized Vec") {

        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);
        for (unsigned int i = 0; i < count; i++) {
            test_vec[i] = (i + 1) * 3;
        }

        test_vec.resize(15);

        REQUIRE(test_vec.size() == 15);
        REQUIRE(test_vec.capacity() >= 15);

        test_vec.clear();

        REQUIRE(test_vec.data() == nullptr);
        REQUIRE(test_vec.size() == 0);
        REQUIRE(test_vec.capacity() == 0);
    }
}
