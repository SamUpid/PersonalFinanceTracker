// FinanceTracker.cpp - Core Implementation
#include "FinanceTracker.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>

namespace FinanceTracker {

// ============================================================================
// DATE IMPLEMENTATION
// ============================================================================
std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << year << "-"
        << std::setw(2) << month << "-" << std::setw(2) << day;
    return oss.str();
}

Date Date::fromInt(int date) {
    return Date(date / 10000, (date / 100) % 100, date % 100);
}

// ============================================================================
// TRANSACTION IMPLEMENTATION
// ============================================================================
int Transaction::nextId = 1;

Transaction::Transaction(Date d, float amt, const std::string& cat,
                        const std::string& desc, bool income)
    : id(nextId++), date(d), amount(amt), category(cat),
      description(desc), isIncome(income) {}

// ============================================================================
// BUDGET IMPLEMENTATION
// Using Observer Pattern for notifications
// ============================================================================
void Budget::addCategory(const std::string& category, float limit) {
    categories.emplace(std::piecewise_construct,
                      std::forward_as_tuple(category),
                      std::forward_as_tuple(category, limit));
}

void Budget::updateSpending(const std::string& category, float amount) {
    if (categories.find(category) != categories.end()) {
        categories[category].spent += amount;
        
        // Check if we should notify observers
        float percentage = getSpentPercentage(category);
        if (percentage >= 80.0f) {
            notifyObservers(category);
        }
    }
}

float Budget::getRemainingBudget(const std::string& category) const {
    auto it = categories.find(category);
    return (it != categories.end()) ? (it->second.limit - it->second.spent) : 0.0f;
}

float Budget::getSpentPercentage(const std::string& category) const {
    auto it = categories.find(category);
    if (it != categories.end() && it->second.limit > 0) {
        return (it->second.spent / it->second.limit) * 100.0f;
    }
    return 0.0f;
}

void Budget::attachObserver(std::shared_ptr<BudgetObserver> observer) {
    observers.push_back(observer);
}

void Budget::notifyObservers(const std::string& category) {
    float percentage = getSpentPercentage(category);
    
    for (auto& observer : observers) {
        if (percentage >= 100.0f) {
            observer->onBudgetExceeded(category);
        } else if (percentage >= 80.0f) {
            observer->onBudgetWarning(category, percentage);
        }
    }
}

std::map<std::string, float> Budget::getCategoryBreakdown() const {
    std::map<std::string, float> breakdown;
    for (const auto& [name, cat] : categories) {
        breakdown[name] = cat.spent;
    }
    return breakdown;
}

std::map<std::string, float> Budget::getCategoryLimits() const {
    std::map<std::string, float> limits;
    for (const auto& [name, cat] : categories) {
        limits[name] = cat.limit;
    }
    return limits;
}

void Budget::display() const {
    std::cout << "\n╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║                   BUDGET OVERVIEW                      ║\n";
    std::cout << "╠════════════════════════════════════════════════════════╣\n";
    
    for (const auto& [name, cat] : categories) {
        float percentage = (cat.spent / cat.limit) * 100.0f;
        
        std::cout << "║ " << std::left << std::setw(18) << name;
        std::cout << " $" << std::right << std::setw(8) << std::fixed 
                  << std::setprecision(2) << cat.spent;
        std::cout << " / $" << std::setw(8) << cat.limit;
        
        // Progress bar
        int barWidth = 10;
        int filled = static_cast<int>((percentage / 100.0f) * barWidth);
        std::cout << " [";
        for (int i = 0; i < barWidth; ++i) {
            if (i < filled) std::cout << "█";
            else std::cout << "░";
        }
        std::cout << "] " << std::setw(3) << static_cast<int>(percentage) << "% ║\n";
    }
    
    std::cout << "╚════════════════════════════════════════════════════════╝\n";
}

// ============================================================================
// ANALYTICS IMPLEMENTATION
// Using Strategy Pattern for different report formats
// ============================================================================
FinancialAnalytics::FinancialAnalytics() 
    : reportStrategy(std::make_unique<ConsoleReportStrategy>()) {}

float FinancialAnalytics::getTotalIncome() const {
    float total = 0.0f;
    for (const auto& trans : transactions) {
        if (trans.getIsIncome()) {
            total += trans.getAmount();
        }
    }
    return total;
}

float FinancialAnalytics::getTotalExpenses() const {
    float total = 0.0f;
    for (const auto& trans : transactions) {
        if (!trans.getIsIncome()) {
            total += trans.getAmount();
        }
    }
    return total;
}

float FinancialAnalytics::getNetSavings() const {
    return getTotalIncome() - getTotalExpenses();
}

std::map<std::string, float> FinancialAnalytics::getCategorySpending() const {
    std::map<std::string, float> spending;
    
    for (const auto& trans : transactions) {
        if (!trans.getIsIncome()) {
            spending[trans.getCategory()] += trans.getAmount();
        }
    }
    
    return spending;
}

std::string FinancialAnalytics::generateReport() {
    return reportStrategy->generate(transactions);
}

// Console Report Strategy Implementation
std::string ConsoleReportStrategy::generate(const std::vector<Transaction>& transactions) {
    std::ostringstream report;
    
    // Calculate totals
    float totalIncome = 0.0f;
    float totalExpenses = 0.0f;
    std::map<std::string, float> categorySpending;
    
    for (const auto& trans : transactions) {
        if (trans.getIsIncome()) {
            totalIncome += trans.getAmount();
        } else {
            totalExpenses += trans.getAmount();
            categorySpending[trans.getCategory()] += trans.getAmount();
        }
    }
    
    report << "\n╔════════════════════════════════════════════════════════╗\n";
    report << "║              FINANCIAL ANALYTICS REPORT                ║\n";
    report << "╠════════════════════════════════════════════════════════╣\n";
    report << "║ Total Income:      $" << std::setw(10) << std::fixed 
           << std::setprecision(2) << totalIncome << "                     ║\n";
    report << "║ Total Expenses:    $" << std::setw(10) << totalExpenses 
           << "                     ║\n";
    report << "║ Net Savings:       $" << std::setw(10) << (totalIncome - totalExpenses) 
           << "                     ║\n";
    report << "╠════════════════════════════════════════════════════════╣\n";
    report << "║              CATEGORY BREAKDOWN                        ║\n";
    report << "╠════════════════════════════════════════════════════════╣\n";
    
    for (const auto& [cat, amt] : categorySpending) {
        float percentage = (amt / totalExpenses) * 100.0f;
        report << "║ " << std::left << std::setw(25) << cat;
        report << " $" << std::right << std::setw(10) << std::fixed 
               << std::setprecision(2) << amt;
        report << " (" << std::setw(5) << std::setprecision(1) 
               << percentage << "%) ║\n";
    }
    
    report << "╚════════════════════════════════════════════════════════╝\n";
    
    return report.str();
}

// HTML Report Strategy Implementation
std::string HTMLReportStrategy::generate(const std::vector<Transaction>& transactions) {
    std::ostringstream html;
    
    float totalIncome = 0.0f;
    float totalExpenses = 0.0f;
    std::map<std::string, float> categorySpending;
    
    for (const auto& trans : transactions) {
        if (trans.getIsIncome()) {
            totalIncome += trans.getAmount();
        } else {
            totalExpenses += trans.getAmount();
            categorySpending[trans.getCategory()] += trans.getAmount();
        }
    }
    
    html << "<!DOCTYPE html>\n<html>\n<head>\n";
    html << "<title>Financial Report</title>\n";
    html << "<style>\n";
    html << "body { font-family: Arial, sans-serif; margin: 20px; background: #f5f5f5; }\n";
    html << ".container { max-width: 800px; margin: 0 auto; background: white; padding: 30px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }\n";
    html << "h1 { color: #2c3e50; border-bottom: 3px solid #3498db; padding-bottom: 10px; }\n";
    html << "table { border-collapse: collapse; width: 100%; margin: 20px 0; }\n";
    html << "th, td { border: 1px solid #ddd; padding: 12px; text-align: left; }\n";
    html << "th { background-color: #3498db; color: white; }\n";
    html << "tr:nth-child(even) { background-color: #f2f2f2; }\n";
    html << ".summary { background-color: #ecf0f1; padding: 20px; margin: 20px 0; border-radius: 5px; }\n";
    html << ".summary-item { margin: 10px 0; font-size: 18px; }\n";
    html << "</style>\n</head>\n<body>\n";
    
    html << "<div class='container'>\n";
    html << "<h1>Financial Analytics Report</h1>\n";
    html << "<div class='summary'>\n";
    html << "<div class='summary-item'><strong>Total Income:</strong> $" << std::fixed << std::setprecision(2) << totalIncome << "</div>\n";
    html << "<div class='summary-item'><strong>Total Expenses:</strong> $" << totalExpenses << "</div>\n";
    html << "<div class='summary-item'><strong>Net Savings:</strong> $" << (totalIncome - totalExpenses) << "</div>\n";
    html << "</div>\n";
    
    html << "<h2>Category Breakdown</h2>\n";
    html << "<table>\n<tr><th>Category</th><th>Amount</th><th>Percentage</th></tr>\n";
    
    for (const auto& [cat, amt] : categorySpending) {
        float percentage = (amt / totalExpenses) * 100.0f;
        html << "<tr><td>" << cat << "</td><td>$" << std::fixed << std::setprecision(2) 
             << amt << "</td><td>" << std::setprecision(1) << percentage << "%</td></tr>\n";
    }
    
    html << "</table>\n</div>\n</body>\n</html>";
    
    return html.str();
}

// ============================================================================
// DATA VISUALIZATION IMPLEMENTATION
// Creates beautiful ASCII charts for console
// ============================================================================
std::string DataVisualizer::createBarChart(const std::map<std::string, float>& data, int maxWidth) {
    if (data.empty()) return "No data to visualize\n";
    
    // Find max value for scaling
    float maxValue = 0.0f;
    for (const auto& [key, value] : data) {
        maxValue = std::max(maxValue, value);
    }
    
    std::ostringstream chart;
    chart << "\n┌" << std::string(maxWidth + 35, '-') << "┐\n";
    chart << "│" << std::string((maxWidth + 35 - 18) / 2, ' ') << "SPENDING BY CATEGORY" 
          << std::string((maxWidth + 35 - 18) / 2, ' ') << "│\n";
    chart << "├" << std::string(maxWidth + 35, '-') << "┤\n";
    
    for (const auto& [key, value] : data) {
        int barLength = static_cast<int>((value / maxValue) * maxWidth);
        
        chart << "│ " << std::left << std::setw(18) << key << " │";
        chart << std::string(barLength, '#');
        chart << std::string(maxWidth - barLength, ' ');
        chart << "│ $" << std::right << std::setw(8) << std::fixed 
              << std::setprecision(2) << value << " │\n";
    }
    
    chart << "└" << std::string(maxWidth + 35, '-') << "┘\n";
    
    return chart.str();
}

std::string DataVisualizer::createPieChart(const std::map<std::string, float>& data) {
    if (data.empty()) return "No data to visualize\n";
    
    float total = 0.0f;
    for (const auto& [key, value] : data) {
        total += value;
    }
    
    std::ostringstream chart;
    chart << "\n╔════════════════════════════════════════════╗\n";
    chart << "║       SPENDING DISTRIBUTION (%)            ║\n";
    chart << "╠════════════════════════════════════════════╣\n";
    
    const std::string colors[] = {"🔴", "🟢", "🔵", "🟡", "🟣", "🟠", "⚫", "⚪"};
    int colorIdx = 0;
    
    for (const auto& [key, value] : data) {
        float percentage = (value / total) * 100.0f;
        int segments = static_cast<int>(percentage / 5);  // 20 segments = 100%
        
        chart << "║ " << colors[colorIdx++ % 8] << " " << std::left << std::setw(15) << key;
        chart << " " << std::string(segments, '#');
        chart << std::string(20 - segments, '-');
        chart << " " << std::right << std::setw(5) << std::fixed 
              << std::setprecision(1) << percentage << "% ║\n";
    }
    
    chart << "╚════════════════════════════════════════════╝\n";
    
    return chart.str();
}

std::string DataVisualizer::createBudgetProgress(const std::map<std::string, float>& spent,
                                                 const std::map<std::string, float>& limits) {
    std::ostringstream progress;
    
    progress << "\n╔════════════════════════════════════════════════════════╗\n";
    progress << "║              BUDGET PROGRESS                           ║\n";
    progress << "╠════════════════════════════════════════════════════════╣\n";
    
    for (const auto& [category, spentAmt] : spent) {
        auto limitIt = limits.find(category);
        if (limitIt != limits.end()) {
            float limitAmt = limitIt->second;
            float percentage = (spentAmt / limitAmt) * 100.0f;
            int barWidth = 30;
            int filled = static_cast<int>((percentage / 100.0f) * barWidth);
            filled = std::min(filled, barWidth);
            
            progress << "║ " << std::left << std::setw(18) << category;
            progress << " [";
            
            // Color code the progress bar
            for (int i = 0; i < barWidth; ++i) {
                if (i < filled) {
                    if (percentage >= 100.0f) progress << "█";
                    else if (percentage >= 80.0f) progress << "▓";
                    else progress << "▒";
                } else {
                    progress << "░";
                }
            }
            
            progress << "] " << std::setw(3) << static_cast<int>(percentage) << "% ║\n";
        }
    }
    
    progress << "╚════════════════════════════════════════════════════════╝\n";
    
    return progress.str();
}

// ============================================================================
// ACCOUNT IMPLEMENTATION
// ============================================================================
Account::Account(const std::string& name, float initialBalance)
    : accountName(name), balance(initialBalance) {}

void Account::addTransaction(const Transaction& trans) {
    transactions.push_back(trans);
    
    // Update balance
    if (trans.getIsIncome()) {
        balance += trans.getAmount();
    } else {
        balance -= trans.getAmount();
    }
}

void Account::removeTransaction(int id) {
    auto it = std::find_if(transactions.begin(), transactions.end(),
        [id](const Transaction& t) { return t.getId() == id; });
    
    if (it != transactions.end()) {
        // Reverse the balance change
        if (it->getIsIncome()) {
            balance -= it->getAmount();
        } else {
            balance += it->getAmount();
        }
        
        transactions.erase(it);
        std::cout << "Transaction removed successfully!\n";
    } else {
        std::cout << "Transaction not found.\n";
    }
}

void Account::display() const {
    std::cout << "\n╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║  Account: " << std::left << std::setw(43) << accountName << "║\n";
    std::cout << "║  Balance: $" << std::right << std::setw(42) << std::fixed 
              << std::setprecision(2) << balance << "║\n";
    std::cout << "║  Transactions: " << std::setw(38) << transactions.size() << "║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n";
}

// ============================================================================
// UI MANAGER IMPLEMENTATION
// Creates beautiful console interface
// ============================================================================
void UIManager::displayHeader(const std::string& title) {
    int width = 60;
    int padding = (width - title.length()) / 2;
    
    std::cout << "\n╔" << std::string(width, '=') << "╗\n";
    std::cout << "║" << std::string(padding, ' ') << title 
              << std::string(width - padding - title.length(), ' ') << "║\n";
    std::cout << "╚" << std::string(width, '=') << "╝\n\n";
}

void UIManager::displayMenu(const std::vector<std::string>& options) {
    std::cout << "\n┌────────────────────────────────────────────┐\n";
    for (size_t i = 0; i < options.size(); ++i) {
        std::cout << "│ " << (i + 1) << ". " << std::left << std::setw(40) 
                  << options[i] << "│\n";
    }
    std::cout << "└────────────────────────────────────────────┘\n";
}

int UIManager::getChoice(int min, int max) {
    int choice;
    while (true) {
        std::cout << "\nEnter choice (" << min << "-" << max << "): ";
        std::cin >> choice;
        
        if (std::cin.fail() || choice < min || choice > max) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            printError("Invalid choice. Try again.");
        } else {
            std::cin.ignore(10000, '\n');
            return choice;
        }
    }
}

std::string UIManager::getStringInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

float UIManager::getFloatInput(const std::string& prompt) {
    float value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        
        if (std::cin.fail() || value < 0) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            printError("Invalid amount. Try again.");
        } else {
            std::cin.ignore(10000, '\n');
            return value;
        }
    }
}

Date UIManager::getDateInput(const std::string& prompt) {
    int year, month, day;
    std::cout << prompt << " (YYYY MM DD): ";
    std::cin >> year >> month >> day;
    std::cin.ignore(10000, '\n');
    return Date(year, month, day);
}

void UIManager::displayTransactionTable(const std::vector<Transaction>& transactions) {
    if (transactions.empty()) {
        printInfo("No transactions to display.");
        return;
    }
    
    std::cout << "\n┌────┬────────────┬──────────────────┬──────────────────┬──────────┬──────────┐\n";
    std::cout << "│ ID │    Date    │     Category     │   Description    │   Amount │   Type   │\n";
    std::cout << "├────┼────────────┼──────────────────┼──────────────────┼──────────┼──────────┤\n";
    
    for (const auto& trans : transactions) {
        std::cout << "│ " << std::setw(2) << trans.getId() << " │ ";
        std::cout << std::setw(10) << trans.getDate().toString() << " │ ";
        std::cout << std::setw(16) << std::left << trans.getCategory().substr(0, 16) << " │ ";
        std::cout << std::setw(16) << trans.getDescription().substr(0, 16) << " │ ";
        std::cout << "$" << std::setw(7) << std::right << std::fixed << std::setprecision(2) 
                  << trans.getAmount() << " │ ";
        std::cout << std::setw(8) << (trans.getIsIncome() ? "Income" : "Expense") << " │\n";
    }
    
    std::cout << "└────┴────────────┴──────────────────┴──────────────────┴──────────┴──────────┘\n";
}

void UIManager::printSuccess(const std::string& message) {
    std::cout << "✓ " << message << std::endl;
}

void UIManager::printError(const std::string& message) {
    std::cout << "✗ " << message << std::endl;
}

void UIManager::printInfo(const std::string& message) {
    std::cout << "ℹ " << message << std::endl;
}

void UIManager::clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void UIManager::pause() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

} // namespace FinanceTracker