#define BOOST_TEST_MODULE ip_filter_tests
#include <boost/test/included/unit_test.hpp>
#include "ip_filter.h"

BOOST_AUTO_TEST_CASE(parse_valid_ip)
{
    Ip ip = parse_ip("1.2.3.4");
    BOOST_TEST((ip == Ip{1, 2, 3, 4}));
}

BOOST_AUTO_TEST_CASE(split_cases)
{
    using V = std::vector<std::string>;
    BOOST_TEST(split("", '.')      == V{""}); 
    V dots{"", "", ""};
    BOOST_TEST(split("..", '.')    == dots);
    V trailing{"11", ""};
    BOOST_TEST(split("11.", '.')   == trailing);
}

BOOST_AUTO_TEST_CASE(generate_ip_is_deterministic)
{
    constexpr Ip ip_1 = generate_ip(1356);
    constexpr Ip ip_2 = generate_ip(1356);

    static_assert(ip_1 == ip_2);
    BOOST_TEST((ip_1 == ip_2));
}

BOOST_AUTO_TEST_CASE(throw_invalid_ip)
{
    BOOST_CHECK_THROW(parse_ip("1000.1000.1000.1000"), std::invalid_argument);
    BOOST_CHECK_THROW(parse_ip("1.2.3"), std::invalid_argument);
    BOOST_CHECK_THROW(parse_ip("12a.1.1.1"), std::invalid_argument);
    BOOST_CHECK_THROW(parse_ip("1..2.3"), std::invalid_argument);
}