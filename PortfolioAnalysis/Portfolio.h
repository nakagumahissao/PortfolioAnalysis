#pragma once
#include <string>

struct Portfolio
{
	std::string Symbol {  };
	std::string CompanyName { };
	double SharesOwned { 0.0 };
	double PurchasePrice { 0.0 };

	double ProfitLoss { 0.0 }; // Not used in current implementation but can be calculated later
	double TotalValue { 0.0 };  // Not used in current implementation but can be calculated later
};

