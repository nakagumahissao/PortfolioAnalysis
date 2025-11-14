#include "PriceStatistics.h"

Stats PriceStatistics::CalculateStatistics(const Stock& stock)
{
	Stats stats{};
	const auto& ticks = stock.ticks;

	if (ticks.empty())
	{
		return stats;
	}

	double sumPrices = 0.0;
	double sumSquaredDiffPrices = 0.0;

	// Determine Min and Max Price using std::minmax_element
	auto minmax_it = std::minmax_element(
		ticks.begin(), ticks.end(),
		[](const Tick& a, const Tick& b) { return a.Price < b.Price; }
	);

	stats.MaxPrice = minmax_it.second->Price;
	stats.MinPrice = minmax_it.first->Price;

	for (size_t i = 0; i < ticks.size(); ++i)
	{
		double price = ticks[i].Price;
		sumPrices += price;
	}

	stats.MeanPrice = sumPrices / ticks.size();

	// For each price, we need to sum the squared differences from the mean
	for (size_t i = 0; i < ticks.size(); ++i)
	{
		double price = ticks[i].Price;
		sumSquaredDiffPrices += (price - stats.MeanPrice) * (price - stats.MeanPrice);
	}

	stats.StandardDeviation_Volatility = sqrt(sumSquaredDiffPrices / ticks.size());

	// Mean return is the quantity of shares owned multiplied by the mean price
	stats.MeanReturn = stock.portfolio.SharesOwned * stats.MeanPrice;

	// Volatility of returns is the quantity of shares owned multiplied by the standard deviation of prices
	stats.VolatilityOfReturns = stock.portfolio.SharesOwned * stats.StandardDeviation_Volatility;
		
	return stats;
}
