# QuantRisk

![CI](https://github.com/RalphKahkedjian/QuantRisk/actions/workflows/ci.yml/badge.svg)

A C++17 pricing and risk engine for financial instruments. QuantRisk values bonds and options from market data, aggregates trades into a portfolio, and estimates potential losses with historical Value at Risk (VaR).

Its structure follows the layered design of capital-markets platforms, at a much smaller scale: market data, pricing engines, a position layer, and a risk engine.

## Features

- **Instruments:** zero-coupon bonds, fixed-rate bonds, and European call and put options, behind a polymorphic `Instrument` base class
- **Instrument registry:** O(1) lookup by id (hash map) and range queries by maturity using a hand-written binary search
- **Yield curve:** linear interpolation between pillars, flat extrapolation, and continuously compounded discount factors
- **Market data:** one yield curve plus spot prices and volatilities per symbol, with validation on every input
- **Pricing engines:** discounted cash flows for bonds and the Black-Scholes formula for European options, behind a common `Pricer` interface
- **Portfolio:** trades with signed quantities (long and short), shared instrument ownership, and automatic pricer selection per instrument
- **Monte Carlo pricing:** European options priced by simulating stock paths with `<random>`, converging to Black-Scholes, with a seed for reproducible results
- **Greeks:** delta, gamma, vega and DV01 by bump-and-reprice, working with any pricer
- **Value at Risk:** historical VaR from market scenarios, using `std::nth_element` for O(n) selection
- **Thread pool:** a fixed set of worker threads with a task queue, built on `std::mutex` and `std::condition_variable`

## Architecture

```mermaid
flowchart TB
    subgraph risk["Risk"]
        VaR[VaRCalculator]
        Greeks[SensitivityCalculator]
    end
    subgraph engine["Engine"]
        ThreadPool
    end
    subgraph position["Position"]
        Portfolio --> Trade
    end
    subgraph pricing["Pricing"]
        Pricer["Pricer (interface)"]
        Pricer --> BondPricer
        Pricer --> BlackScholesPricer
        Pricer --> MonteCarloPricer
        Instrument["Instrument (abstract)"]
        Instrument --> ZeroCouponBond
        Instrument --> FixedRateBond
        Instrument --> EuropeanOption
        InstrumentRegistry
    end
    subgraph marketdata["Market data"]
        MarketData --> YieldCurve
    end

    VaR --> Portfolio
    Greeks --> Pricer
    Portfolio --> BondPricer
    Portfolio --> BlackScholesPricer
    Trade --> Instrument
    BondPricer --> MarketData
    BlackScholesPricer --> MarketData
```

| Module | Classes | Responsibility |
|---|---|---|
| `marketdata` | `YieldCurve`, `MarketData` | Interest rates, discount factors, spot prices, volatilities |
| `pricing` | `Instrument` and subclasses, `InstrumentRegistry`, `Pricer`, `BondPricer`, `BlackScholesPricer`, `MonteCarloPricer` | What each product is, and what it is worth today |
| `position` | `Trade`, `Portfolio` | Positions held and their total market value |
| `risk` | `VaRCalculator`, `SensitivityCalculator` | How much the portfolio could lose, and how sensitive each instrument is to the market |
| `engine` | `ThreadPool` | Running independent calculations in parallel |

Instruments only describe products; pricers calculate their value. This keeps data and models separate, so a new pricing model can be added without changing any instrument class.

## Project layout

```
QuantRisk/
├── include/quantrisk/      Public headers, by module
│   ├── marketdata/
│   ├── pricing/
│   ├── position/
│   ├── risk/
│   └── engine/
├── src/                    Implementations, mirroring include/
├── app/main.cpp            Demo executable
├── tests/                  GoogleTest unit tests
├── ci/jenkins/Dockerfile   Jenkins image with the C++ toolchain
├── Jenkinsfile             Jenkins pipeline
└── .github/workflows/      GitHub Actions workflow
```

## Building and testing

Requirements: a C++17 compiler (GCC or Clang), CMake 3.20 or later, and Ninja. GoogleTest is downloaded automatically through CMake `FetchContent`.

```bash
cmake -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

To treat compiler warnings as errors, as the CI pipelines do:

```bash
cmake -B build -G Ninja -DQUANTRISK_WARNINGS_AS_ERRORS=ON
```

## Example

```cpp
#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <quantrisk/position/Portfolio.hpp>
#include <quantrisk/position/Trade.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>
#include <quantrisk/pricing/FixedRateBond.hpp>
#include <quantrisk/risk/VaRCalculator.hpp>

#include <iostream>
#include <memory>
#include <vector>

using namespace quantrisk;

int main()
{
    // Market: a yield curve, plus spot and volatility for AAPL
    MarketData market(YieldCurve({1.0, 2.0, 5.0}, {0.03, 0.035, 0.04}));
    market.setSpot("AAPL", 230.0);
    market.setVolatility("AAPL", 0.25);

    // Instruments, shared between trades
    auto bond = std::make_shared<FixedRateBond>("FRB-1", 1000.0, 0.05, 2.0, 2);
    auto call = std::make_shared<EuropeanOption>("OPT-1", "AAPL", 250.0, 1.0, OptionType::Call);

    // Portfolio: long 100 bonds, short 50 calls
    Portfolio portfolio;
    portfolio.addTrade(Trade("T-1", bond, 100.0));
    portfolio.addTrade(Trade("T-2", call, -50.0));

    std::cout << "Portfolio value: " << portfolio.totalValue(market) << '\n';

    // Scenarios: parallel rate shifts from -50bp to +40bp
    std::vector<MarketData> scenarios;
    for (int i = -5; i <= 4; ++i)
    {
        double shift = i * 0.001;
        MarketData s(YieldCurve({1.0, 2.0, 5.0}, {0.03 + shift, 0.035 + shift, 0.04 + shift}));
        s.setSpot("AAPL", 230.0);
        s.setVolatility("AAPL", 0.25);
        scenarios.push_back(s);
    }

    VaRCalculator var(0.90);
    std::cout << "90% VaR: " << var.compute(portfolio, market, scenarios) << '\n';
}
```

Output:

```
Portfolio value: 101954
90% VaR: 606.79
```

## Continuous integration

Every change is built and tested on Linux with warnings treated as errors, in two pipelines:

- **Jenkins:** the `Jenkinsfile` defines Configure, Build, and Test stages and publishes JUnit test reports. `ci/jenkins/Dockerfile` builds a Jenkins image with GCC, CMake, Ninja, and Git.
- **GitHub Actions:** `.github/workflows/ci.yml` runs the same steps on every push and pull request to `main`.

To run the Jenkins setup locally with Docker:

```bash
docker build -t quantrisk-jenkins ci/jenkins
docker run -d --name jenkins -p 8080:8080 -v jenkins_home:/var/jenkins_home quantrisk-jenkins
```

Then open `http://localhost:8080` and create a Pipeline job that reads the `Jenkinsfile` from this repository.

## Design notes

- **Validation at construction:** every class checks its inputs when it is built and throws `std::invalid_argument`, so invalid objects cannot exist. Missing market data throws `std::out_of_range` rather than returning a default value.
- **Ownership:** the registry owns instruments through `std::unique_ptr`; trades share instruments through `std::shared_ptr`; pricers and accessors take `const` references.
- **Binary search:** used for interpolation in `YieldCurve` and maturity queries in `InstrumentRegistry`, both O(log n).
- **Selection over sorting:** `VaRCalculator` uses `std::nth_element` to find the VaR quantile in O(n) average time instead of sorting all scenarios.
- **Bump-and-reprice Greeks:** sensitivities are computed by copying the market data, nudging one input up and down, and repricing, so they work with any pricer, including Monte Carlo. Tests check them against the closed-form Black-Scholes Greeks.
- **Reproducible simulation:** the Monte Carlo pricer creates its random generator from a fixed seed on every call, so the same inputs always give the same price, in tests and in CI.
- **Thread pool:** workers sleep on a condition variable until a task arrives, run tasks outside the lock, and are joined in the destructor (RAII). The tests pass under ThreadSanitizer with no data races.
- **Floating-point care:** values are compared with tolerances in tests, and the VaR rank calculation guards against rounding errors such as `(1 - 0.9) * 10` evaluating to `0.9999…`.

## Tech stack

C++17 · CMake · Ninja · GCC · GoogleTest · Git · Jenkins · Docker · GitHub Actions
