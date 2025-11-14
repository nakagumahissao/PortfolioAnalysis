#pragma once

#include "Stock.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

// to_json for each struct
inline void to_json(json& j, const Portfolio& p) {
    j = json{ 
        {"CompanyName", p.CompanyName}, 
        {"ProfitLoss", p.ProfitLoss}, 
        {"PurchasePrice", p.PurchasePrice}, 
        {"SharesOwned", p.SharesOwned }, 
        { "Symbol", p.Symbol }, 
        { "TotalValue", p.TotalValue }
    };
}

inline void to_json(json& j, const Tick& t) {
    using namespace std::chrono;

    auto ms = duration_cast<milliseconds>(t.Timestamp.time_since_epoch()).count();
    std::time_t tt = static_cast<std::time_t>(ms / 1000);

    std::tm tm_utc;

#if defined(_WIN32)
    gmtime_s(&tm_utc, &tt);
#else
    gmtime_r(&tt, &tm_utc);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm_utc, "%Y-%m-%dT%H:%M:%S");
    int millis = static_cast<int>(ms % 1000);
    oss << '.' << std::setw(3) << std::setfill('0') << millis << 'Z';

    j = json{
        {"Price", t.Price},
        {"PriceReturns", t.PriceReturns},
        {"Symbol", t.Symbol},
        {"Volume", t.Volume},
        {"Timestamp", oss.str()} // ISO-8601 built from t.Timestamp (UTC)
    };
}

inline void to_json(json& j, const Stats& s) {
    j = json{ 
		{"MeanPrice", s.MeanPrice},
        {"MaxPrice", s.MaxPrice},
        {"MinPrice", s.MinPrice},
        {"StandardDeviation_Volatility", s.StandardDeviation_Volatility},
        {"MeanReturn", s.MeanReturn},
        {"VolatilityOfReturns", s.VolatilityOfReturns}
    };
}

inline void to_json(json& j, const Stock& s) {
    j = json{
        {"portfolio", s.portfolio},
        {"ticks", s.ticks},
        {"latestPrice", s.latestPrice},
        {"statistics", s.statistics}
    };
}


