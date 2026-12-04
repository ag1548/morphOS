# Catch2 Reference

### Quick Reference

- `TEST_CASE(test name [, tags])`
- `SECTION(section name)`

- `REQUIRE(expr)`
- `REQUIRE_FALSE(expr)`
- `REQUIRE_NOTHROW(expr)`
- `REQUIRE_THROWS(expr)`
- `REQUIRE_THROWS_AS(expr, exception type)`
- `REQUIRE_THROWS_WITH(expr, string or string matcher)`
- `REQUIRE_THROWS_MATCHES(expr, exception type, matcher for given exception type)`
- `CHECK(expr)`
- `CHECK_FALSE(expr)`
- `CHECK_NOTHROW(expr)`
- `CHECK_THROWS(expr)`
- `CHECK_THROWS_AS(expr, exception type)`
- `CHECK_THROWS_WITH(expr, string or string matcher)`
- `CHECK_THROWS_MATCHES(expr, exception type, matcher for given exception type)`

- `REQUIRE_THAT(lhs, matcher expr)`
- `CHECK_THAT(lhs, matcher expr)`

### Example

```cpp
#define CATCH_CONFIG_MAIN  // This tells Catch to provide a main() - only do this in one cpp file

#include "catch.hpp"

unsigned int Factorial( unsigned int number ) {
    return number <= 1 ? number : Factorial(number-1)*number;
}

TEST_CASE( "Factorials are computed", "[factorial]" ) {
    REQUIRE( Factorial(1) == 1 );
    REQUIRE( Factorial(2) == 2 );
    REQUIRE( Factorial(3) == 6 );
    REQUIRE( Factorial(10) == 3628800 );
}
```
