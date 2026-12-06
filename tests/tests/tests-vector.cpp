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

    SECTION("front(const)") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Copy Construct
        const Vector<unsigned int> test_vec_2(test_vec_1);

        REQUIRE(test_vec_2.front() == 11);
        REQUIRE(&(test_vec_2.front()) == &(test_vec_2[0]));
        REQUIRE(&(test_vec_2.front()) == &(test_vec_2.at(0)));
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

    SECTION("back(const)") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Copy Construct
        const Vector<unsigned int> test_vec_2(test_vec_1);

        REQUIRE(test_vec_2.back() == 11);
        REQUIRE(&(test_vec_2.back()) == &(test_vec_2[9]));
        REQUIRE(&(test_vec_2.back()) == &(test_vec_2.at(9)));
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

    SECTION("(const)") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Copy Construct
        const Vector<unsigned int> test_vec_2(test_vec_1);

        REQUIRE(test_vec_2.data() == &(test_vec_2[0]));
        REQUIRE(test_vec_2.data() == &(test_vec_2.at(0)));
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

TEST_CASE("Test resize(count)") {

    SECTION("On Empty Vec - Grow") {
        Vector<unsigned int> test_vec;
        REQUIRE(test_vec.size() == 0);
        REQUIRE(test_vec.capacity() == 0);

        test_vec.resize(20);
        REQUIRE(test_vec.size() == 20);
        REQUIRE(test_vec.capacity() >= 20);
        for (unsigned int i = 0; i < 20; i++) {
            REQUIRE(test_vec.at(i) == 0);
        }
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

TEST_CASE("Test reserve()") {

    SECTION("On Empty Vec") {
        Vector<unsigned int> test_vec;
        test_vec.reserve(10);

        REQUIRE(test_vec.size() == 0);
        REQUIRE(test_vec.capacity() == 10);
    }

    SECTION("On Nonempty Vec - Reserve more") {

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

        unsigned int *initial_memory_addr = test_vec.data();
        test_vec.reserve(20);
        unsigned int *new_memory_addr = test_vec.data();
        REQUIRE(initial_memory_addr != new_memory_addr);

        REQUIRE(test_vec.size() == 10); // This is the important bit
        REQUIRE(test_vec.capacity() >= 20);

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
    }

    SECTION("On Nonempty Vec - Reserve less (Nothing changes)") {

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

        test_vec.reserve(5);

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
    }
}

TEST_CASE("Test resize(count, value)") {

    SECTION("On Empty Vec - Grow") {
        Vector<unsigned int> test_vec;
        REQUIRE(test_vec.size() == 0);
        REQUIRE(test_vec.capacity() == 0);

        test_vec.resize(20, 7);
        REQUIRE(test_vec.size() == 20);
        REQUIRE(test_vec.capacity() >= 20);
        for (unsigned int i = 0; i < 20; i++) {
            REQUIRE(test_vec.at(i) == 7);
        }
    }

    SECTION("On Nonempty Vec - Grow") {
        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);

        REQUIRE(test_vec.size() == 10);
        REQUIRE(test_vec.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec.at(i) == 0);
        }

        test_vec.resize(30, 8);

        REQUIRE(test_vec.size() == 30);
        REQUIRE(test_vec.capacity() >= 30);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec.at(i) == 0);
        }
        for (unsigned int i = 10; i < 30; i++) {
            REQUIRE(test_vec.at(i) == 8);
        }
    }

    SECTION("On Nonempty Vec - Shrink") {
        const unsigned int   count = 10;
        Vector<unsigned int> test_vec(count);

        REQUIRE(test_vec.size() == 10);
        REQUIRE(test_vec.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec.at(i) == 0);
        }

        test_vec.resize(5, 40);

        REQUIRE(test_vec.size() == 5);
        REQUIRE(test_vec.capacity() >= 5);
        for (unsigned int i = 0; i < 5; i++) {
            REQUIRE(test_vec.at(i) == 0);
        }
    }
}

TEST_CASE("Test swap") {

    SECTION("On Empty Vecs") {
        Vector<unsigned int> test_vec_1;
        REQUIRE(test_vec_1.size() == 0);
        REQUIRE(test_vec_1.capacity() == 0);

        Vector<unsigned int> test_vec_2;
        REQUIRE(test_vec_2.size() == 0);
        REQUIRE(test_vec_2.capacity() == 0);

        unsigned int *old_test_vec_1_data = test_vec_1.data();
        unsigned int *old_test_vec_2_data = test_vec_2.data();

        test_vec_1.swap(test_vec_2);

        REQUIRE(test_vec_1.data() == old_test_vec_2_data);
        REQUIRE(test_vec_1.size() == 0);
        REQUIRE(test_vec_1.capacity() == 0);

        REQUIRE(test_vec_2.data() == old_test_vec_1_data);
        REQUIRE(test_vec_2.size() == 0);
        REQUIRE(test_vec_2.capacity() == 0);
    }

    SECTION("On Empty Vec + Nonempty Vec") {
        Vector<unsigned int> test_vec_1;
        REQUIRE(test_vec_1.size() == 0);
        REQUIRE(test_vec_1.capacity() == 0);
        REQUIRE_THROWS(test_vec_1.at(0));

        Vector<unsigned int> test_vec_2(10, 5);
        REQUIRE(test_vec_2.size() == 10);
        REQUIRE(test_vec_2.capacity() >= 10);
        for (int i = 0; i < 10; i++) {
            REQUIRE(test_vec_2.at(i) == 5);
        }

        unsigned int *old_test_vec_1_data = test_vec_1.data();
        unsigned int *old_test_vec_2_data = test_vec_2.data();

        test_vec_1.swap(test_vec_2);

        REQUIRE(test_vec_1.data() == old_test_vec_2_data);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() == 10);
        for (int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 5);
        }

        REQUIRE(test_vec_2.data() == old_test_vec_1_data);
        REQUIRE(test_vec_2.size() == 0);
        REQUIRE(test_vec_2.capacity() == 0);
        REQUIRE_THROWS(test_vec_2.at(0));
    }

    SECTION("On Nonempty Vec + Nonempty Vec") {
        Vector<unsigned int> test_vec_1(20, 26);
        REQUIRE(test_vec_1.size() == 20);
        REQUIRE(test_vec_1.capacity() >= 20);
        for (int i = 0; i < 20; i++) {
            REQUIRE(test_vec_1.at(i) == 26);
        }

        Vector<unsigned int> test_vec_2(10, 7);
        REQUIRE(test_vec_2.size() == 10);
        REQUIRE(test_vec_2.capacity() >= 10);
        for (int i = 0; i < 10; i++) {
            REQUIRE(test_vec_2.at(i) == 7);
        }

        unsigned int *old_test_vec_1_data = test_vec_1.data();
        unsigned int *old_test_vec_2_data = test_vec_2.data();

        test_vec_1.swap(test_vec_2);

        REQUIRE(test_vec_1.data() == old_test_vec_2_data);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() == 10);
        for (int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 7);
        }

        REQUIRE(test_vec_2.data() == old_test_vec_1_data);
        REQUIRE(test_vec_2.size() == 20);
        REQUIRE(test_vec_2.capacity() == 20);
        for (int i = 0; i < 20; i++) {
            REQUIRE(test_vec_2.at(i) == 26);
        }
    }
}

TEST_CASE("Test copy assignment") {

    SECTION("Data should be copied") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Setup 2
        Vector<unsigned int> test_vec_2(20, 22);
        REQUIRE(test_vec_2.size() == 20);
        REQUIRE(test_vec_2.capacity() >= 20);
        for (unsigned int i = 0; i < 20; i++) {
            REQUIRE(test_vec_2.at(i) == 22);
        }

        // Ensure they don't point to the same place
        REQUIRE(test_vec_1.data() != test_vec_2.data());

        // Copy Assign
        test_vec_2 = test_vec_1;

        // Vec1 should still be the same
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Vec2 should now equal in value to Vec1
        REQUIRE(test_vec_2.size() == 10);
        REQUIRE(test_vec_2.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_2.at(i) == 11);
        }

        // Ensure they don't point to the same place
        REQUIRE(test_vec_1.data() != test_vec_2.data());
    }
}

TEST_CASE("Test copy constructor") {

    SECTION("Data should be copied") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Copy Construct
        Vector<unsigned int> test_vec_2(test_vec_1);

        // Ensure they don't point to the same place
        REQUIRE(test_vec_1.data() != test_vec_2.data());

        // Vec1 should still be the same
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Vec2 should now equal in value to Vec1
        REQUIRE(test_vec_2.size() == 10);
        REQUIRE(test_vec_2.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_2.at(i) == 11);
        }
    }

    SECTION("Data should be copied (const)") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Copy Construct
        const Vector<unsigned int> test_vec_2(test_vec_1);

        // Ensure they don't point to the same place
        REQUIRE(test_vec_1.data() != test_vec_2.data());

        // Vec1 should still be the same
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Vec2 should now equal in value to Vec1
        REQUIRE(test_vec_2.size() == 10);
        REQUIRE(test_vec_2.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_2.at(i) == 11);
        }
    }
}

TEST_CASE("Test move assignment") {

    SECTION("Data should be free'd and stolen") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Setup 2
        Vector<unsigned int> test_vec_2(20, 22);
        REQUIRE(test_vec_2.size() == 20);
        REQUIRE(test_vec_2.capacity() >= 20);
        for (unsigned int i = 0; i < 20; i++) {
            REQUIRE(test_vec_2.at(i) == 22);
        }

        // Ensure they don't point to the same place
        REQUIRE(test_vec_1.data() != test_vec_2.data());

        // Move assign
        test_vec_2 = static_cast<Vector<unsigned int> &&>(test_vec_1);

        // Vec1 should now be nulled
        REQUIRE(test_vec_1.size() == 0);
        REQUIRE(test_vec_1.capacity() == 0);
        REQUIRE(test_vec_1.data() == nullptr);

        // Vec2 should now equal in value to Vec1
        REQUIRE(test_vec_2.size() == 10);
        REQUIRE(test_vec_2.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_2.at(i) == 11);
        }
    }
}

TEST_CASE("Test move constructor") {

    SECTION("Data should be stolen") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        // Setup 2
        Vector<unsigned int> test_vec_2(static_cast<Vector<unsigned int> &&>(test_vec_1));

        // Vec1 should now be nulled
        REQUIRE(test_vec_1.size() == 0);
        REQUIRE(test_vec_1.capacity() == 0);
        REQUIRE(test_vec_1.data() == nullptr);

        // Vec2 should now equal in value to Vec1
        REQUIRE(test_vec_2.size() == 10);
        REQUIRE(test_vec_2.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_2.at(i) == 11);
        }
    }
}

TEST_CASE("Test push back") {

    SECTION("Data should be appended") {

        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        unsigned int x = 13;
        test_vec_1.push_back(x);

        REQUIRE(test_vec_1.size() == 11);
        REQUIRE(test_vec_1.capacity() >= 11);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }
        REQUIRE(test_vec_1.at(10) == 13);
    }

    SECTION("Data should be appended (rvalue ref)") {

        // Setup 1
        Vector<unsigned int> test_vec_1(10, 11);
        REQUIRE(test_vec_1.size() == 10);
        REQUIRE(test_vec_1.capacity() >= 10);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }

        test_vec_1.push_back(13);

        REQUIRE(test_vec_1.size() == 11);
        REQUIRE(test_vec_1.capacity() >= 11);
        for (unsigned int i = 0; i < 10; i++) {
            REQUIRE(test_vec_1.at(i) == 11);
        }
        REQUIRE(test_vec_1.at(10) == 13);
    }
}
