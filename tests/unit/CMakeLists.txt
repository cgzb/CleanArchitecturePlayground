# Unit tests for domain entities
add_executable(domain_entities_test
    UserTest.cpp
)

target_link_libraries(domain_entities_test
    domain_entities
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(domain_entities_test)
