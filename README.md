# 💰 Personal Finance Tracker

A powerful, console-based personal finance management application built in C++ with SQLite database integration. Track your income, expenses, set budgets, and visualize your spending with beautiful ASCII charts!

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![SQLite](https://img.shields.io/badge/SQLite-3-green.svg)
![License](https://img.shields.io/badge/license-MIT-orange.svg)

## ✨ Features

- 📊 **Transaction Management** - Track income and expenses with detailed categorization
- 💳 **Account Management** - Manage multiple accounts with real-time balance updates
- 🎯 **Budget Tracking** - Set category budgets with automatic alerts at 80% and 100%
- 📈 **Financial Analytics** - Generate comprehensive reports in console or HTML format
- 📉 **Data Visualization** - Beautiful ASCII bar charts and pie charts
- 💾 **Database Persistence** - SQLite integration for reliable data storage
- 🎨 **Beautiful UI** - Clean console interface with ASCII art and formatting

## 🏗️ Design Patterns

This project demonstrates three key design patterns:

1. **Observer Pattern** - Budget notification system
2. **Strategy Pattern** - Multiple report format generators (Console/HTML)
3. **Singleton Pattern** - Database connection management

## 🚀 Quick Start

### Prerequisites

- C++ compiler with C++17 support (g++, clang++)
- SQLite3 development libraries

#### macOS:
```bash
brew install sqlite3
```

#### Ubuntu/Debian:
```bash
sudo apt-get install libsqlite3-dev
```

### Build and Run

#### Option 1: Direct Compilation (Fastest)
```bash
g++ -std=c++17 -o finance_tracker \
    src/main.cpp \
    src/FinanceTracker.cpp \
    src/DatabaseManager.cpp \
    -Iinclude \
    -lsqlite3 \
    -O2

./finance_tracker
```

#### Option 2: Using CMake
```bash
mkdir build
cd build
cmake ..
make
./finance_tracker
```

#### Option 3: Using Makefile
```bash
make
make run
```

## 📁 Project Structure

```
PersonalFinanceTracker/
├── include/
│   └── FinanceTracker.h          # Main header file
├── src/
│   ├── main.cpp                  # Application entry point
│   ├── FinanceTracker.cpp        # Core implementation
│   └── DatabaseManager.cpp       # Database operations
├── tests/
│   └── test_finance_tracker.cpp  # Unit tests (30+ tests)
├── CMakeLists.txt                # CMake configuration
├── Makefile                      # Simple makefile
└── README.md                     # This file
```

## 🎮 Usage

### Main Menu

```
╔════════════════════════════════════════════════╗
║              PERSONAL FINANCE TRACKER          ║
╚════════════════════════════════════════════════╝

1. Add Transaction
2. View All Transactions
3. Manage Budget
4. View Analytics Report
5. Data Visualization
6. Save & Exit
```

### Adding a Transaction

1. Select "Add Transaction" from menu
2. Enter date (YYYY MM DD)
3. Enter amount
4. Enter category (e.g., Food, Transport, Entertainment)
5. Enter description
6. Choose type: Income or Expense

### Setting Budgets

1. Select "Manage Budget"
2. Add budget categories with spending limits
3. Track spending against budgets
4. Receive automatic warnings at 80% usage
5. Get alerts when budget is exceeded

### Viewing Analytics

Generate comprehensive reports showing:
- Total income and expenses
- Net savings
- Category-wise spending breakdown
- Spending percentages

Export as:
- Console report with ASCII formatting
- HTML report for browser viewing

### Data Visualization

Create visual representations of your data:
- **Bar Charts** - Category spending comparison
- **Pie Charts** - Spending distribution
- **Progress Bars** - Budget utilization

## 🧪 Running Tests

### Prerequisites
```bash
# macOS
brew install googletest

# Ubuntu/Debian
sudo apt-get install libgtest-dev
```

### Compile and Run Tests
```bash
g++ -std=c++17 -o test_finance_tracker \
    tests/test_finance_tracker.cpp \
    src/FinanceTracker.cpp \
    src/DatabaseManager.cpp \
    -Iinclude \
    -lsqlite3 \
    -lgtest -lgtest_main -pthread

./test_finance_tracker
```

### Test Coverage
- ✅ Date operations and conversions
- ✅ Transaction management
- ✅ Budget tracking and alerts
- ✅ Observer pattern notifications
- ✅ Account balance updates
- ✅ Financial analytics calculations
- ✅ Strategy pattern report generation
- ✅ Data visualization rendering
- ✅ Integration workflows

**Total: 30+ unit tests**

## 💡 Example Screenshots

### Dashboard
```
╔════════════════════════════════════════════════╗
║  Account: Savings                            ║
║  Balance: $1,500.00                          ║
║  Transactions: 15                            ║
╚════════════════════════════════════════════════╝
```

### Budget Overview
```
╔═══════════════════════════════════════════════╗
║              BUDGET OVERVIEW                  ║
╠═══════════════════════════════════════════════╣
║ Food          $400.00 / $500.00 [████████░░] 80% ║
║ Transport     $150.00 / $200.00 [███████░░░] 75% ║
║ Entertainment $100.00 / $150.00 [██████░░░░] 67% ║
╚═══════════════════════════════════════════════╝
```

## 🔧 Development

### Code Quality
- Modern C++17 standards
- Clean architecture with separation of concerns
- Comprehensive error handling
- Memory-safe with smart pointers
- Well-documented code

### Database Schema
- **transactions** - Stores all financial transactions
- **budgets** - Stores budget limits and spending
- Indexed for fast queries

## 📝 License

This project is open source and available under the MIT License.

## 🤝 Contributing

Contributions, issues, and feature requests are welcome!

## 👨‍💻 Author

**NeerajKumar**
- GitHub: [@SamUpId](https://github.com/SamUpId)

## 🙏 Acknowledgments

- Built with C++17
- Powered by SQLite
- Tested with Google Test

---

⭐ **Star this repository if you find it helpful!**