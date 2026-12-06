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
    test_portfolio.cpp
    test_registry.cpp
    test_market_data.cpp
    test_sensitivity.cpp
    test_var_calculator.cpp
    test_yield_curve.cpp
    test_bond_pricer.cpp
    test_monte_carlo.cpp
    test_thread_pool.cpp
)
target_link_libraries(quantrisk_tests PRIVATE quantrisk_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(quantrisk_tests)
