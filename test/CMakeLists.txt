add_executable(
    test
    test.cpp
)

target_link_libraries(
    test
    GTest::gtest_main
    todolistlib
)

include(GoogleTest)
gtest_discover_tests(test)
