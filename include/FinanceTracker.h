// FinanceTracker.h - Simplified but Powerful Version
#ifndef FINANCE_TRACKER_H
#define FINANCE_TRACKER_H

#include <string>
#include <vector>
#include <memory>
#include <map>

namespace FinanceTracker {

// ============================================================================
// SIMPLE DATE STRUCTURE
// ============================================================================
struct Date {
    int year;
    int month;
    int day;
    
    Date() : year(2024), month(1), day(1) {}
    Date(int y, int m, int d) : year(y), month(m), day(d) {}
    
    int toInt() const { return year * 10000 + month * 100 + day; }
    std::string toString() const;
    static Date fromInt(int date);
    
    bool operator<(const Date& other) const { return toInt() < other.toInt(); }
    bool operator==(const Date& other) const { return toInt() == other.toInt(); }
};

// ============================================================================
// TRANSACTION CLASS - Represents a single transaction
// ============================================================================
class Transaction {
private:
    int id;
    Date date;
    float amount;
    std::string category;
    std::string description;
    bool isIncome;  // true = income, false = expense
    
public:
    Transaction(Date d, float amt, const std::string& cat, 
                const std::string& desc, bool income = false);
    
    // Getters
    int getId() const { return id; }
    Date getDate() const { return date; }
    float getAmount() const { return amount; }
    std::string getCategory() const { return category; }
    std::string getDescription() const { return description; }
    bool getIsIncome() const { return isIncome; }
    
    // Setters
    void setAmount(float amt) { amount = amt; }
    void setCategory(const std::string& cat) { category = cat; }
    void setDescription(const std::string& desc) { description = desc; }
    
private:
    static int nextId;
};

// ============================================================================
// OBSERVER PATTERN - For budget notifications
// Design Pattern #1: This allows different parts of the app to get notified
// when budget changes without tight coupling
// ============================================================================
class BudgetObserver {
public:
    virtual ~BudgetObserver() = default;
    virtual void onBudgetWarning(const std::string& category, float percentage) = 0;
    virtual void onBudgetExceeded(const std::string& category) = 0;
};

// ============================================================================
// BUDGET CLASS - Manages spending limits
// ============================================================================
class Budget {
private:
    struct CategoryBudget {
    std::string name;
    float limit;
    float spent;
    
    CategoryBudget() : name(""), limit(0.0f), spent(0.0f) {} 
    
    CategoryBudget(const std::string& n, float l) 
        : name(n), limit(l), spent(0.0f) {}
};
    
    std::map<std::string, CategoryBudget> categories;
    std::vector<std::shared_ptr<BudgetObserver>> observers;
    
public:
    Budget() = default;
    void addCategory(const std::string& category, float limit);
    void updateSpending(const std::string& category, float amount);
    float getRemainingBudget(const std::string& category) const;
    float getSpentPercentage(const std::string& category) const;
    
    // Observer pattern methods
    void attachObserver(std::shared_ptr<BudgetObserver> observer);
    void notifyObservers(const std::string& category);
    
    std::map<std::string, float> getCategoryBreakdown() const;
    std::map<std::string, float> getCategoryLimits() const;
    void display() const;
};

// ============================================================================
// STRATEGY PATTERN - Different report formats
// Design Pattern #2: Allows switching report formats without changing code
// ============================================================================
class ReportStrategy {
public:
    virtual ~ReportStrategy() = default;
    virtual std::string generate(const std::vector<Transaction>& transactions) = 0;
};

// Console report with nice formatting
class ConsoleReportStrategy : public ReportStrategy {
public:
    std::string generate(const std::vector<Transaction>& transactions) override;
};

// HTML report for opening in browser
class HTMLReportStrategy : public ReportStrategy {
public:
    std::string generate(const std::vector<Transaction>& transactions) override;
};

// ============================================================================
// ANALYTICS - Calculate spending insights
// ============================================================================
class FinancialAnalytics {
private:
    std::vector<Transaction> transactions;
    std::unique_ptr<ReportStrategy> reportStrategy;
    
public:
    FinancialAnalytics();
    
    void setTransactions(const std::vector<Transaction>& trans) { 
        transactions = trans; 
    }
    
    void setReportStrategy(std::unique_ptr<ReportStrategy> strategy) {
        reportStrategy = std::move(strategy);
    }
    
    // Calculate totals
    float getTotalIncome() const;
    float getTotalExpenses() const;
    float getNetSavings() const;
    
    // Category breakdown
    std::map<std::string, float> getCategorySpending() const;
    
    // Generate report
    std::string generateReport();
};

// ============================================================================
// DATA VISUALIZATION - ASCII charts
// Feature: Beautiful console charts for data understanding
// ============================================================================
class DataVisualizer {
public:
    // Create a horizontal bar chart
    static std::string createBarChart(const std::map<std::string, float>& data, 
                                     int maxWidth = 40);
    
    // Create a pie chart representation
    static std::string createPieChart(const std::map<std::string, float>& data);
    
    // Create budget progress bars
    static std::string createBudgetProgress(const std::map<std::string, float>& spent,
                                           const std::map<std::string, float>& limits);
};

// ============================================================================
// DATABASE MANAGER - SQLite integration
// Design Pattern #3: Singleton pattern - only one database connection needed
// ============================================================================
class DatabaseManager {
private:
    void* db;  // SQLite database handle
    static DatabaseManager* instance;
    std::string dbPath;
    
    DatabaseManager(const std::string& path);
    ~DatabaseManager();
    
public:
    // Singleton access
    static DatabaseManager* getInstance(const std::string& path = "finance.db");
    static void destroyInstance();
    
    // Initialize database (create tables)
    bool initialize();
    
    // Transaction operations
    bool saveTransaction(const Transaction& trans);
    std::vector<Transaction> loadTransactions();
    bool deleteTransaction(int id);
    
    // Budget operations
    bool saveBudget(const Budget& budget);
    bool loadBudget(Budget& budget);
    
    // Query operations
    std::vector<Transaction> getTransactionsByCategory(const std::string& category);
    std::vector<Transaction> getTransactionsByMonth(int month, int year);
    
private:
    bool executeSQL(const std::string& sql);
    std::string sanitizeInput(const std::string& input);
};

// ============================================================================
// ACCOUNT CLASS - Manages a financial account
// ============================================================================
class Account {
private:
    std::string accountName;
    float balance;
    std::vector<Transaction> transactions;
    
public:
    Account(const std::string& name, float initialBalance);
    
    void addTransaction(const Transaction& trans);
    void removeTransaction(int id);
    
    float getBalance() const { return balance; }
    std::string getName() const { return accountName; }
    const std::vector<Transaction>& getTransactions() const { return transactions; }
    
    void display() const;
};

// ============================================================================
// UI MANAGER - Beautiful console interface
// Feature: Enhanced UI with boxes, colors, and formatting
// ============================================================================
class UIManager {
public:
    // Display functions
    static void displayHeader(const std::string& title);
    static void displayMenu(const std::vector<std::string>& options);
    static int getChoice(int min, int max);
    
    // Input helpers
    static std::string getStringInput(const std::string& prompt);
    static float getFloatInput(const std::string& prompt);
    static Date getDateInput(const std::string& prompt);
    
    // Display tables
    static void displayTransactionTable(const std::vector<Transaction>& transactions);
    
    // Messages
    static void printSuccess(const std::string& message);
    static void printError(const std::string& message);
    static void printInfo(const std::string& message);
    
    // Screen management
    static void clearScreen();
    static void pause();
};

} // namespace FinanceTracker

#endif // FINANCE_TRACKER_H