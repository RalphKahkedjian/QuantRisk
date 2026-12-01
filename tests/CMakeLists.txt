include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(quantrisk_tests
    test_version.cpp
    test_instruments.cpp
    test_registry.cpp
    test_market_data.cpp
    test_bond_pricer.cpp
)
target_link_libraries(quantrisk_tests PRIVATE quantrisk_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(quantrisk_tests)
