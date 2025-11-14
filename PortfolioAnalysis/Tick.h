#pragma once
#include <string>
#include <chrono>

struct Tick
{
	std::chrono::system_clock::time_point Timestamp{};
	std::string Symbol{ };
	double Price{ 0.0 };
	double Volume{ 0.0 };

	double PriceReturns{ 0.0 }; // Not used in current implementation but can be calculated later
};

