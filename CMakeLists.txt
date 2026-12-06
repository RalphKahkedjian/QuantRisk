cmake_minimum_required(VERSION 3.20)
project(QuantRisk VERSION 0.1.0 LANGUAGES CXX)

option(QUANTRISK_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# Library: all the real code
add_library(quantrisk_core
    src/Version.cpp
    src/pricing/Instrument.cpp
    src/pricing/ZeroCouponBond.cpp
    src/pricing/FixedRateBond.cpp
    src/pricing/EuropeanOption.cpp
    src/pricing/InstrumentRegistry.cpp
    src/marketdata/YieldCurve.cpp
    src/marketdata/MarketData.cpp
    src/pricing/BondPricer.cpp
    src/pricing/BlackScholesPricer.cpp
    src/position/Trade.cpp
    src/position/Portfolio.cpp
    src/risk/VaRCalculator.cpp
    src/risk/SensitivityCalculator.cpp
    src/pricing/MonteCarloPricer.cpp
    src/engine/ThreadPool.cpp
)
target_include_directories(quantrisk_core PUBLIC include)
target_compile_features(quantrisk_core PUBLIC cxx_std_17)
target_compile_options(quantrisk_core PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
if(QUANTRISK_WARNINGS_AS_ERRORS)
    target_compile_options(quantrisk_core PRIVATE -Werror)
endif()

# App: main.cpp only, uses the library
add_executable(quantrisk_app app/main.cpp)
target_link_libraries(quantrisk_app PRIVATE quantrisk_core)

# Tests
enable_testing()
add_subdirectory(tests)
