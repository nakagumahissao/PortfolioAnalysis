#pragma once
#include <string>
#include <vector>
#include "Portfolio.h"
#include "Tick.h"
#include "Stats.h"

struct Stock
{
	Portfolio portfolio;		// Purchased Portfolio Info
	std::vector<Tick> ticks;	// All tick Entries
	double latestPrice{ 0.0 };	// Most recent price

	Stats statistics;			// Statistical data for the stock
};

