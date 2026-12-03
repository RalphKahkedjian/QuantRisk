#include <quantrisk/Version.hpp>
#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <quantrisk/position/Portfolio.hpp>
#include <quantrisk/position/Trade.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>
#include <quantrisk/pricing/FixedRateBond.hpp>
#include <quantrisk/risk/VaRCalculator.hpp>

#include <exception>
#include <iostream>
#include <memory>
#include <vector>

using namespace quantrisk;

int main()
{
    try
    {
        std::cout << "QuantRisk " << version() << "\n\n";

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
        std::cout << "90% VaR:         " << var.compute(portfolio, market, scenarios) << '\n';
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}