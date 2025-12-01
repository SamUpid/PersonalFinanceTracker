// main.cpp - Personal Finance Tracker Application
#include "FinanceTracker.h"
#include <iostream>
#include <memory>
#include <fstream>

using namespace FinanceTracker;

// ============================================================================
// BUDGET OBSERVER - Implements Observer Pattern
// Gets notified when budget thresholds are crossed
// ============================================================================
class ConsoleBudgetObserver : public BudgetObserver {
public:
    void onBudgetWarning(const std::string& category, float percentage) override {
        std::cout << "\n⚠️  WARNING: " << category << " budget at " 
                  << static_cast<int>(percentage) << "%\n";
    }
    
    void onBudgetExceeded(const std::string& category) override {
        std::cout << "\n🚨 ALERT: " << category << " budget EXCEEDED!\n";
    }
};

// ============================================================================
// MAIN APPLICATION CLASS
// ============================================================================
class FinanceTrackerApp {
private:
    std::unique_ptr<Account> account;
    Budget budget;
    FinancialAnalytics analytics;
    DatabaseManager* dbManager;
    std::shared_ptr<ConsoleBudgetObserver> budgetObserver;
    
public:
    FinanceTrackerApp() 
        : account(nullptr), 
          dbManager(nullptr),
          budgetObserver(std::make_shared<ConsoleBudgetObserver>()) {
        
        // Attach observer to budget for notifications
        budget.attachObserver(budgetObserver);
    }
    
    ~FinanceTrackerApp() {
        if (dbManager) {
            DatabaseManager::destroyInstance();
        }
    }
    
    void run() {
        displayWelcome();
        initializeDatabase();
        createOrLoadAccount();
        loadData();
        mainMenu();
    }
    
private:
    void displayWelcome() {
        UIManager::clearScreen();
        std::cout << R"(
╔══════════════════════════════════════════════════════════╗
║                                                          ║
║          💰 PERSONAL FINANCE TRACKER 💰                  ║
║                                                          ║
║              Track Your Money, Build Wealth              ║
║                                                          ║
╚══════════════════════════════════════════════════════════╝
        )" << std::endl;
        UIManager::pause();
    }
    
    void initializeDatabase() {
        dbManager = DatabaseManager::getInstance("finance.db");
        if (!dbManager) {
            UIManager::printError("Failed to initialize database.");
            exit(1);
        }
        UIManager::printSuccess("Database connected successfully!");
    }
    
    void createOrLoadAccount() {
        std::string accountName = UIManager::getStringInput("\nEnter account name (e.g., 'My Checking'): ");
        float initialBalance = UIManager::getFloatInput("Enter starting balance: $");
        
        account = std::make_unique<Account>(accountName, initialBalance);
        UIManager::printSuccess("Account created!");
    }
    
    void loadData() {
        if (dbManager) {
            // Load transactions
            auto transactions = dbManager->loadTransactions();
            for (const auto& trans : transactions) {
                account->addTransaction(trans);
            }
            
            if (!transactions.empty()) {
                UIManager::printSuccess("Loaded " + std::to_string(transactions.size()) + " transactions.");
            }
            
            // Load budget
            dbManager->loadBudget(budget);
        }
    }
    
    void mainMenu() {
        while (true) {
            UIManager::clearScreen();
            displayDashboard();
            
            std::vector<std::string> options = {
                "Add Transaction",
                "View All Transactions",
                "Manage Budget",
                "View Analytics Report",
                "Data Visualization",
                "Save & Exit"
            };
            
            UIManager::displayMenu(options);
            int choice = UIManager::getChoice(1, 6);
            
            switch (choice) {
                case 1: addTransaction(); break;
                case 2: viewTransactions(); break;
                case 3: manageBudget(); break;
                case 4: viewAnalytics(); break;
                case 5: dataVisualization(); break;
                case 6:
                    saveAndExit();
                    return;
            }
        }
    }
    
    void displayDashboard() {
        UIManager::displayHeader("DASHBOARD");
        
        if (account) {
            account->display();
        }
    }
    
    void addTransaction() {
        UIManager::clearScreen();
        UIManager::displayHeader("ADD NEW TRANSACTION");
        
        // Get transaction details
        Date date = UIManager::getDateInput("Enter date");
        float amount = UIManager::getFloatInput("Enter amount: $");
        std::string category = UIManager::getStringInput("Enter category (e.g., Food, Transport): ");
        std::string description = UIManager::getStringInput("Enter description: ");
        
        std::cout << "\nType:\n";
        std::cout << "1. Income\n";
        std::cout << "2. Expense\n";
        int typeChoice = UIManager::getChoice(1, 2);
        bool isIncome = (typeChoice == 1);
        
        // Create and add transaction
        Transaction trans(date, amount, category, description, isIncome);
        account->addTransaction(trans);
        
        // Update budget if it's an expense
        if (!isIncome) {
            budget.updateSpending(category, amount);
        }
        
        // Save to database
        if (dbManager) {
            dbManager->saveTransaction(trans);
        }
        
        UIManager::printSuccess("Transaction added successfully!");
        UIManager::pause();
    }
    
    void viewTransactions() {
        UIManager::clearScreen();
        UIManager::displayHeader("TRANSACTION HISTORY");
        
        if (!account || account->getTransactions().empty()) {
            UIManager::printInfo("No transactions found.");
            UIManager::pause();
            return;
        }
        
        UIManager::displayTransactionTable(account->getTransactions());
        UIManager::pause();
    }
    
    void manageBudget() {
        while (true) {
            UIManager::clearScreen();
            UIManager::displayHeader("BUDGET MANAGEMENT");
            
            std::vector<std::string> options = {
                "Add Budget Category",
                "View Budget Status",
                "View Budget Progress Chart",
                "Back to Main Menu"
            };
            
            UIManager::displayMenu(options);
            int choice = UIManager::getChoice(1, 4);
            
            switch (choice) {
                case 1: addBudgetCategory(); break;
                case 2: viewBudgetStatus(); break;
                case 3: viewBudgetChart(); break;
                case 4: return;
            }
        }
    }
    
    void addBudgetCategory() {
        UIManager::clearScreen();
        UIManager::displayHeader("ADD BUDGET CATEGORY");
        
        std::string category = UIManager::getStringInput("Category name: ");
        float limit = UIManager::getFloatInput("Monthly budget limit: $");
        
        budget.addCategory(category, limit);
        
        // Save to database
        if (dbManager) {
            dbManager->saveBudget(budget);
        }
        
        UIManager::printSuccess("Budget category added!");
        UIManager::pause();
    }
    
    void viewBudgetStatus() {
        UIManager::clearScreen();
        UIManager::displayHeader("BUDGET STATUS");
        
        budget.display();
        UIManager::pause();
    }
    
    void viewBudgetChart() {
        UIManager::clearScreen();
        UIManager::displayHeader("BUDGET PROGRESS");
        
        auto spent = budget.getCategoryBreakdown();
        auto limits = budget.getCategoryLimits();
        
        if (spent.empty()) {
            UIManager::printInfo("No budget data available.");
        } else {
            std::cout << DataVisualizer::createBudgetProgress(spent, limits);
        }
        
        UIManager::pause();
    }
    
    void viewAnalytics() {
        UIManager::clearScreen();
        UIManager::displayHeader("FINANCIAL ANALYTICS");
        
        if (!account || account->getTransactions().empty()) {
            UIManager::printInfo("No transaction data for analysis.");
            UIManager::pause();
            return;
        }
        
        std::cout << "\n1. Console Report\n";
        std::cout << "2. HTML Report (save to file)\n";
        
        int choice = UIManager::getChoice(1, 2);
        
        analytics.setTransactions(account->getTransactions());
        
        if (choice == 1) {
            // Console report
            analytics.setReportStrategy(std::make_unique<ConsoleReportStrategy>());
            std::cout << analytics.generateReport();
        } else {
            // HTML report
            analytics.setReportStrategy(std::make_unique<HTMLReportStrategy>());
            std::string report = analytics.generateReport();
            
            std::ofstream outFile("financial_report.html");
            outFile << report;
            outFile.close();
            
            UIManager::printSuccess("HTML report saved to: financial_report.html");
        }
        
        UIManager::pause();
    }
    
    void dataVisualization() {
        UIManager::clearScreen();
        UIManager::displayHeader("DATA VISUALIZATION");
        
        if (!account || account->getTransactions().empty()) {
            UIManager::printInfo("No data to visualize.");
            UIManager::pause();
            return;
        }
        
        analytics.setTransactions(account->getTransactions());
        auto categorySpending = analytics.getCategorySpending();
        
        if (categorySpending.empty()) {
            UIManager::printInfo("No spending data available.");
            UIManager::pause();
            return;
        }
        
        std::cout << "\n1. Bar Chart (Category Spending)\n";
        std::cout << "2. Pie Chart (Spending Distribution)\n";
        std::cout << "3. Both Charts\n";
        
        int choice = UIManager::getChoice(1, 3);
        
        switch (choice) {
            case 1:
                std::cout << DataVisualizer::createBarChart(categorySpending);
                break;
            case 2:
                std::cout << DataVisualizer::createPieChart(categorySpending);
                break;
            case 3:
                std::cout << DataVisualizer::createBarChart(categorySpending);
                std::cout << "\n";
                std::cout << DataVisualizer::createPieChart(categorySpending);
                break;
        }
        
        UIManager::pause();
    }
    
    void saveAndExit() {
        UIManager::clearScreen();
        UIManager::displayHeader("SAVING DATA");
        
        if (dbManager) {
            // Save budget
            dbManager->saveBudget(budget);
            UIManager::printSuccess("All data saved successfully!");
        }
        
        std::cout << "\n";
        std::cout << "╔══════════════════════════════════════════════════════╗\n";
        std::cout << "║                                                      ║\n";
        std::cout << "║       Thank you for using Finance Tracker!          ║\n";
        std::cout << "║            Stay financially responsible! 💰          ║\n";
        std::cout << "║                                                      ║\n";
        std::cout << "╚══════════════════════════════════════════════════════╝\n\n";
    }
};

// ============================================================================
// MAIN FUNCTION
// ============================================================================
int main() {
    try {
        FinanceTrackerApp app;
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

/*
=============================================================================
COMPILATION INSTRUCTIONS:
=============================================================================

1. Install SQLite3:
   Ubuntu/Debian: sudo apt-get install libsqlite3-dev
   macOS: brew install sqlite3

2. Compile:
   g++ -std=c++17 -o finance_tracker \
       src/main.cpp \
       src/FinanceTracker.cpp \
       src/DatabaseManager.cpp \
       -Iinclude \
       -lsqlite3 \
       -O2

3. Run:
   ./finance_tracker

=============================================================================
FEATURES DEMONSTRATED:
=============================================================================

1. ✅ Better UI - Beautiful ASCII art with boxes and formatting
2. ✅ Data Visualization - Bar charts, pie charts, progress bars
3. ✅ Database Integration - SQLite with proper schema and queries
4. ✅ Design Patterns - Observer (budget alerts), Strategy (reports), 
                        Singleton (database)
5. ✅ Quality - Clean code, good structure, error handling

=============================================================================
*/