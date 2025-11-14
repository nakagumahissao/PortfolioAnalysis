#pragma once
#include "vincentlaucsb-csv-parser/csv.hpp" // Ensure csv.hpp is in your project's include path
#include <string>
#include <vector>
#include "Portfolio.h"
#include "Tick.h"
#include <chrono>
#include <sstream>
#include <iomanip>


std::chrono::system_clock::time_point parse_timestamp_string(const std::string& ts_str)
{
	std::tm tm = {};
	std::istringstream ss(ts_str);

	// Parse format: "YYYY-MM-DD HH:MM:SS"
	ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
	if (ss.fail()) {
		return {}; // Return epoch if parsing fails
	}

	std::time_t tt = std::mktime(&tm); // convert to time_t
	return std::chrono::system_clock::from_time_t(tt);
}

template<typename T>
class ProcessCSV
{
	public:		
		// Constructor
		ProcessCSV(const std::string& file) : filename(file) {}

		// Method to read CSV and populate vector of T using Ticks or Portfolio structure
		std::vector<T> ProduceCSVData()
		{
			csv::CSVReader reader(filename);
			for (csv::CSVRow& row : reader)
			{
				T entry;
				if constexpr (std::is_same_v<T, Tick>)
				{
					std::string ts_str = row["Timestamp"].get<>();
					entry.Timestamp = parse_timestamp_string(ts_str); // now correct for each row
					entry.Symbol = row["Symbol"].get<>();
					entry.Price = row["Price"].get<double>();
					entry.Volume = row["Volume"].get<double>();
				}
				else if constexpr (std::is_same_v<T, Portfolio>)
				{
					entry.Symbol = row["Symbol"].get<>();
					entry.CompanyName = row["CompanyName"].get<>();
					entry.SharesOwned = row["SharesOwned"].get<double>();
					entry.PurchasePrice = row["PurchasePrice"].get<double>();
				}

				vData.push_back(entry);
			}

			return vData;
		}

private:
	std::string filename;
	T data;
	std::vector<T> vData;
};