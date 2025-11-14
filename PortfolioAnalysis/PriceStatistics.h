#pragma once
#include <string>
#include <vector>
#include "Stock.h"
#include "Portfolio.h"
#include "Tick.h"
#include <algorithm>

class PriceStatistics
{
	public:
		// Method to calculate statistics from a vector of Ticks
		static Stats CalculateStatistics(const Stock& stock);
};

