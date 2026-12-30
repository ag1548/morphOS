#include "catch.hpp"

/*

TEST_CASE("") {

    SECTION("") {
    }
}

*/

#include <AG/String.h>

TEST_CASE("Test each constructor/assignment") {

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

    SECTION("Construct from String") {

        char   my_ptr[9] = "asdffdsa";
        String str(my_ptr);

        String other_str(str);
        REQUIRE(other_str.data() != my_ptr);
        REQUIRE(other_str.data() != str.data());
        REQUIRE(other_str.size() == 8);
        REQUIRE(other_str.capacity() >= 8);
        REQUIRE(other_str.empty() == false);
        REQUIRE(other_str.front() == 'a');
        REQUIRE(other_str.back() == 'a');

        REQUIRE(other_str[0] == 'a');
        REQUIRE(other_str[1] == 's');
        REQUIRE(other_str[2] == 'd');
        REQUIRE(other_str[3] == 'f');
        REQUIRE(other_str[4] == 'f');
        REQUIRE(other_str[5] == 'd');
        REQUIRE(other_str[6] == 's');
        REQUIRE(other_str[7] == 'a');
        REQUIRE(other_str[8] == '\0');
    }

    SECTION("Copy assignment from String") {

        char   my_ptr[13] = "asdffdsaasdf";
        String str(my_ptr);

        String other_str;
        REQUIRE(other_str.data() == nullptr);

        other_str = str;

        REQUIRE(other_str.data() != my_ptr);
        REQUIRE(other_str.data() != str.data());
        REQUIRE(other_str.size() == 12);
        REQUIRE(other_str.capacity() >= 12);
        REQUIRE(other_str.empty() == false);
        REQUIRE(other_str.front() == 'a');
        REQUIRE(other_str.back() == 'f');

        REQUIRE(other_str[0] == 'a');
        REQUIRE(other_str[1] == 's');
        REQUIRE(other_str[2] == 'd');
        REQUIRE(other_str[3] == 'f');
        REQUIRE(other_str[4] == 'f');
        REQUIRE(other_str[5] == 'd');
        REQUIRE(other_str[6] == 's');
        REQUIRE(other_str[7] == 'a');
        REQUIRE(other_str[8] == 'a');
        REQUIRE(other_str[9] == 's');
        REQUIRE(other_str[10] == 'd');
        REQUIRE(other_str[11] == 'f');
        REQUIRE(other_str[12] == '\0');
    }

    SECTION("Copy assignment from char*") {

        char my_ptr[17] = "asdffdsaasdffdsa";

        String str;
        REQUIRE(str.data() == nullptr);

        str = my_ptr;

        REQUIRE(str.data() != my_ptr);
        REQUIRE(str.size() == 16);
        REQUIRE(str.capacity() >= 16);
        REQUIRE(str.empty() == false);
        REQUIRE(str.front() == 'a');
        REQUIRE(str.back() == 'a');

        REQUIRE(str[0] == 'a');
        REQUIRE(str[1] == 's');
        REQUIRE(str[2] == 'd');
        REQUIRE(str[3] == 'f');
        REQUIRE(str[4] == 'f');
        REQUIRE(str[5] == 'd');
        REQUIRE(str[6] == 's');
        REQUIRE(str[7] == 'a');
        REQUIRE(str[8] == 'a');
        REQUIRE(str[9] == 's');
        REQUIRE(str[10] == 'd');
        REQUIRE(str[11] == 'f');
        REQUIRE(str[12] == 'f');
        REQUIRE(str[13] == 'd');
        REQUIRE(str[14] == 's');
        REQUIRE(str[15] == 'a');
        REQUIRE(str[16] == '\0');
    }

    SECTION("Move constructor from String") {

        char   my_ptr[21] = "asdffdsaasdffdsaasdf";
        String str(my_ptr);

        String other_str(static_cast<String &&>(str));

        REQUIRE(other_str.data() != my_ptr);
        REQUIRE(other_str.data() != str.data());
        REQUIRE(other_str.size() == 20);
        REQUIRE(other_str.capacity() >= 20);
        REQUIRE(other_str.empty() == false);
        REQUIRE(other_str.front() == 'a');
        REQUIRE(other_str.back() == 'f');

        REQUIRE(other_str[0] == 'a');
        REQUIRE(other_str[1] == 's');
        REQUIRE(other_str[2] == 'd');
        REQUIRE(other_str[3] == 'f');
        REQUIRE(other_str[4] == 'f');
        REQUIRE(other_str[5] == 'd');
        REQUIRE(other_str[6] == 's');
        REQUIRE(other_str[7] == 'a');
        REQUIRE(other_str[8] == 'a');
        REQUIRE(other_str[9] == 's');
        REQUIRE(other_str[10] == 'd');
        REQUIRE(other_str[11] == 'f');
        REQUIRE(other_str[12] == 'f');
        REQUIRE(other_str[13] == 'd');
        REQUIRE(other_str[14] == 's');
        REQUIRE(other_str[15] == 'a');
        REQUIRE(other_str[16] == 'a');
        REQUIRE(other_str[17] == 's');
        REQUIRE(other_str[18] == 'd');
        REQUIRE(other_str[19] == 'f');
        REQUIRE(other_str[20] == '\0');
    }

    SECTION("Move assignment") {

        char   my_ptr[25] = "asdffdsaasdffdsaasdffdsa";
        String str(my_ptr);

        char              *original_ptr      = str.data();
        const unsigned int original_size     = str.size();
        const unsigned int original_capacity = str.capacity();

        String other_str;
        REQUIRE(other_str.data() == nullptr);
        other_str = static_cast<String &&>(str);

        REQUIRE(str.data() == nullptr);
        REQUIRE(other_str.data() != nullptr);
        REQUIRE(other_str.data() == original_ptr);

        REQUIRE(str.size() == 0);
        REQUIRE(str.capacity() == 0);

        REQUIRE(other_str.size() == original_size);
        REQUIRE(other_str.capacity() == original_capacity);

        REQUIRE(other_str.data() != str.data());
        REQUIRE(other_str.size() == 24);
        REQUIRE(other_str.capacity() >= 24);
        REQUIRE(other_str.empty() == false);
        REQUIRE(other_str.front() == 'a');
        REQUIRE(other_str.back() == 'a');
    }
}

TEST_CASE("Test the rest") {

    SECTION("Fn - at") {
        char   my_chars[5] = "qwer";
        String my_str(my_chars);
        REQUIRE(my_str.at(3) == 'r');
    }

    SECTION("Fn - at (const)") {
        char         my_chars[5] = "rewq";
        const String my_str(my_chars);
        REQUIRE(my_str.at(3) == 'q');
    }

    SECTION("Fn - operator[]") {
        char   my_chars[9] = "qwerqwer";
        String my_str(my_chars);
        REQUIRE(my_str[6] == 'e');
    }

    SECTION("Fn - operator[] (const)") {
        char         my_chars[9] = "rewqrewq";
        const String my_str(my_chars);
        REQUIRE(my_str.at(6) == 'w');
    }

    SECTION("Fn - reserve") {

        const unsigned int old_size = 9;
        const unsigned int new_size = 20;

        char   my_chars[old_size] = "qwerqwer";
        String my_str(my_chars);

        const unsigned int old_length = my_str.size();
        const char        *old_data   = my_str.data();

        my_str.reserve(new_size);

        const unsigned int new_length = my_str.size();
        const char        *new_data   = my_str.data();

        REQUIRE(old_data != new_data);
        REQUIRE(old_length == new_length);
        for (unsigned int i = 0; i < my_str.size(); i++) {
            REQUIRE(new_data[i] == my_chars[i]);
        }
    }

    SECTION("Fn - clear") {

        const unsigned int str_size = 12;

        char   my_chars[str_size + 1] = "rewqrewqrewq";
        String my_str(my_chars);

        REQUIRE(my_str.data() != nullptr);
        REQUIRE(my_str.size() == str_size);
        REQUIRE(my_str.capacity() >= str_size);

        my_str.clear();

        REQUIRE(my_str.data() == nullptr);
        REQUIRE(my_str.size() == 0);
        REQUIRE(my_str.capacity() == 0);
    }
}
