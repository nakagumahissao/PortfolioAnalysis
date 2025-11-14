// PortfolioAnalysis.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include "Tick.h"
#include "ProcessCSV.h"
#include "Stock.h"
#include "Portfolio.h"
#include "PriceStatistics.h"
#include "nlohmann/json.hpp"
#include "StockSerialization.h"

using json = nlohmann::json; // alias for convenience

void GenerateJSONFile(const std::vector<Stock> & stocks)
{
	// Convert vector<Stock> to JSON array
	json j_stocks = stocks;

	// Save to file
	std::ofstream file("stocks.json");
	file << j_stocks.dump(4); // pretty-print with 4 spaces
}

int main()
{
	std::vector<Portfolio> portfolios{};
	std::vector<Tick> ticks{};

	Stock stock;
	std::vector<Stock> stocks{};

	// Process Portfolio CSV
	ProcessCSV<Portfolio> pcsv("Portfolio.csv");
	portfolios = pcsv.ProduceCSVData();

	// Process Tick CSV
	ProcessCSV<Tick> tcsv("trades_1500.csv");
	ticks = tcsv.ProduceCSVData();	

	// For each portfolio create a Stock and collect matching ticks
	for (const auto& port : portfolios)
	{
		Stock s;
		s.portfolio = port;

		// collect ticks that match the portfolio symbol
		std::vector<Tick> matchedTicks{};
		for (const auto& tick : ticks)
		{
			if (tick.Symbol == port.Symbol)
			{
				matchedTicks.push_back(tick);
			}
		}

		// Sort the vector
		std::sort(matchedTicks.begin(), matchedTicks.end(), [](const Tick& a, const Tick& b) {
			// We compare the Timestamp members directly.
			// The < operator for std::chrono::time_point handles the time comparison correctly.
			return a.Timestamp < b.Timestamp;
			});

		// For all the matched ticks, evaluate their price returns
		for (size_t i = 0; i < matchedTicks.size(); ++i)
		{
			double price = matchedTicks[i].Price;

			// For each tick where i > 0, we can calculate Price Returns
			if (i > 0)
			{
				double prevPrice = matchedTicks[i - 1].Price;
				if (prevPrice != 0.0)
				{
					matchedTicks[i].PriceReturns = (price - prevPrice) / prevPrice;
				}
			}
			else
			{
				matchedTicks[0].PriceReturns = 0.0;
			}
		}

		// assign matched ticks to stock
		s.ticks = std::move(matchedTicks);

		// assign latest price
		// .back() gets the last element in ticks and use its Price since ticks is sorted by Timestamp
		s.latestPrice = s.ticks.empty() ? 0.0 : s.ticks.back().Price;

		// Evaluate ProfitLoss and TotalValue for the portfolio
		s.portfolio.TotalValue = s.portfolio.SharesOwned * s.latestPrice;
		s.portfolio.ProfitLoss = (s.latestPrice - s.portfolio.PurchasePrice) * s.portfolio.SharesOwned;

		Stats stockStatistics;

		// Calculate statistics for the stock
		stockStatistics = PriceStatistics::CalculateStatistics(s);
		s.statistics = stockStatistics;

		stocks.push_back(std::move(s));
	}	

	// Generate JSON file from stocks data
	GenerateJSONFile(stocks);

	// debug output
	// Lets print out some info to verify
#if DEBUG
	int countStocks{ 0 };
	int countTicks{ 0 };

	for (const auto& s : stocks)
	{
		while (countStocks++ < 3)
		{
			// print portfolio info
			std::cout << "Symbol: " << s.portfolio.Symbol << ", Company: " << s.portfolio.CompanyName
				<< ", Shares Owned: " << s.portfolio.SharesOwned << ", Purchase Price: " << s.portfolio.PurchasePrice << 
				", Profit/Loss: " << s.portfolio.ProfitLoss << ", Total Value: " << s.portfolio.TotalValue <<
				std::endl;

			// Prints the last 3 ticks for this stock
			while (countTicks++ < 3 && countTicks <= s.ticks.size())
			{
				const Tick& t = s.ticks[s.ticks.size() - countTicks]; // Access from the end
				std::cout << "  Tick " << countTicks << ": Timestamp: "
					<< std::chrono::duration_cast<std::chrono::milliseconds>(t.Timestamp.time_since_epoch()).count()
					<< ", Price: " << t.Price << ", Volume: " << t.Volume 
					<< ", Price Returns: " << t.PriceReturns
					<< std::endl;
			}

			// Prints the latest price
			std::cout << "Latest Price: " << s.latestPrice << std::endl;

			// Prints a separator
			std::cout << "----------------------------------------" << std::endl;

			// Show statistics for only first 3 stocks
			const Stats& stats = s.statistics;
			std::cout << "Statistics for " << s.portfolio.Symbol << " :" << std::endl;
			std::cout << "  Mean Price: " << stats.MeanPrice << std::endl;
			std::cout << "  Standard Deviation (Volatility): " << stats.StandardDeviation_Volatility << std::endl;
			std::cout << "  Max Price: " << stats.MaxPrice << std::endl;
			std::cout << "  Min Price: " << stats.MinPrice << std::endl;
			std::cout << "  Mean Return: " << stats.MeanReturn << std::endl;
			std::cout << "  Volatility of Returns: " << stats.VolatilityOfReturns << std::endl;
			std::cout << "========================================" << std::endl;


			countTicks = 0; // reset for next stock
		}
	}
#endif

}