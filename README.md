# PortfolioAnalysis ![C++20](https://img.shields.io/badge/C%2B%2B-20-blue) ![VS 2026](https://img.shields.io/badge/IDE-VS%202026-brightgreen) ![AGPL](https://img.shields.io/badge/License-AGPL-orange)

**PortfolioAnalysis** is a **C++20 application** for stock and portfolio analysis. It supports **CSV ingestion**, **tick-level tracking**, **statistical analysis**, and **JSON export**, providing a powerful foundation for financial data processing.

---

## Table of Contents

- [Getting Started](#getting-started)
- [Features](#features)  
- [Data Structures](#data-structures)  
- [Technology Stack](#technology-stack)  
- [Installation](#installation)  
- [Usage](#usage)  
- [Data Example](#data-example)  
- [License](#license)  
- [Future Improvements](#future-improvements)  
- [Contact](#contact)  

---

## Getting Started

<details>
<summary>Click to expand</summary>

### Quick Build

1. Clone the repository:
```bash
git clone <your-repo-url>
cd PortfolioAnalysis
```
2. Install dependencies via vcpkg:
```cmd
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
vcpkg install nlohmann-json
```
3. Open `PortfolioAnalysis.sln` in Visual Studio 2026.
4. Set C++20 as the language standard.
5. Build and run the project.

</details>

---

## Features

<details>
<summary>Click to expand</summary>

- **CSV Data Processing**
  - Generic template `ProcessCSV<T>` to read CSV files into `Tick` or `Portfolio`.  
  - Supports timestamps in "YYYY-MM-DD HH:MM:SS" format.  
  - Converts CSV rows into structured C++ objects.

- **JSON Export**
  - Uses [nlohmann/json](https://github.com/nlohmann/json) for serialization.  
  - Supports exporting single `Stock` objects or `std::vector<Stock>`.  
  - Pretty-printed JSON output for readability.

- **Statistical Analysis**
  - Computes metrics such as mean and variance of stock prices.  
  - Extendable to include moving averages, standard deviation, and other indicators.

</details>

---

## Data Structures

<details>
<summary>Click to expand</summary>

- **Stock**
  - `Portfolio portfolio` — purchased portfolio info  
  - `std::vector<Tick> ticks` — tick-level price entries  
  - `double latestPrice` — most recent price  
  - `Stats statistics` — computed metrics

- **Portfolio**
  - Symbol, company name, shares owned, purchase price  

- **Tick**
  - `std::chrono::system_clock::time_point Timestamp`  
  - Symbol, price, and volume  

- **Stats**
  - Mean, variance, etc.

</details>

---

## Technology Stack

- **Language:** C++20  
- **IDE:** Visual Studio 2026  
- **CSV Parsing:** vincentlaucsb-csv-parser  
- **JSON Serialization:** nlohmann/json  
- **Dependency Management:** vcpkg  

---

## Installation

<details>
<summary>Click to expand</summary>

### Dependencies via vcpkg

```cmd
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
vcpkg install nlohmann-json
```

Include `vincentlaucsb-csv-parser` headers in your project.

### Build in Visual Studio 2026

1. Open the solution in VS 2026.  
2. Set **C++20** as the language standard.  
3. Configure include directories for vcpkg and CSV parser.  
4. Build the project.

</details>

---

## Usage

<details>
<summary>Click to expand</summary>

### Reading CSV Files

```cpp
ProcessCSV<Tick> tickProcessor("ticks.csv");
std::vector<Tick> ticks = tickProcessor.ProduceCSVData();

ProcessCSV<Portfolio> portfolioProcessor("portfolio.csv");
std::vector<Portfolio> portfolios = portfolioProcessor.ProduceCSVData();
```

### Exporting JSON

```cpp
#include "StockSerialization.h"
#include <fstream>

std::vector<Stock> stocks = ...; // populate with data
nlohmann::json j_stocks = stocks;
std::ofstream file("stocks.json");
file << j_stocks.dump(4); // pretty-print
```

</details>

---

## Data Example

<details>
<summary>Click to expand</summary>

**CSV (`ticks.csv`):**

```csv
Timestamp,Symbol,Price,Volume
2025-11-13 09:30:02,APPL,150.5,1000
2025-11-13 09:31:02,APPL,151.0,500
```

**JSON Output:**

```json
[
    {
        "portfolio": { "name": "Tech Fund", "quantity": 50 },
        "ticks": [
            { "Timestamp": "2025-11-13T09:30:02", "Symbol": "APPL", "Price": 150.5, "Volume": 1000 },
            { "Timestamp": "2025-11-13T09:31:02", "Symbol": "APPL", "Price": 151.0, "Volume": 500 }
        ],
        "latestPrice": 151.0,
        "statistics": { "mean": 150.75, "variance": 0.25 }
    }
]
```

</details>

---

## License

**PortfolioAnalysis** is licensed under the **[AGPL-3.0 License](https://www.gnu.org/licenses/agpl-3.0.html)**.  
**Note:** Dependencies such as nlohmann/json and vincentlaucsb-csv-parser use the MIT license.

---

## Future Improvements

- Advanced statistical metrics (moving averages, Bollinger Bands, etc.)  
- Real-time tick data ingestion  
- Multithreaded CSV parsing for large datasets  
- Enhanced JSON export with additional metadata  

---

## Contact

**Developer:** Sandro Hissao Nakaguma  
**Location:** Tsukubamirai City, Japan
**EMail:** sandrohnakaguma@gmail.com

