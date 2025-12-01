// DatabaseManager.cpp - SQLite Integration
// Design Pattern: Singleton - Only one database connection needed
#include "FinanceTracker.h"
#include <iomanip>
#include <sqlite3.h>
#include <iostream>
#include <sstream>

namespace FinanceTracker {

// Static instance for Singleton pattern
DatabaseManager* DatabaseManager::instance = nullptr;

// Private constructor - can only be created through getInstance()
DatabaseManager::DatabaseManager(const std::string& path) 
    : db(nullptr), dbPath(path) {}

DatabaseManager::~DatabaseManager() {
    if (db) {
        sqlite3_close(static_cast<sqlite3*>(db));
    }
}

// Singleton getInstance - creates instance if it doesn't exist
DatabaseManager* DatabaseManager::getInstance(const std::string& path) {
    if (!instance) {
        instance = new DatabaseManager(path);
        if (!instance->initialize()) {
            delete instance;
            instance = nullptr;
            std::cerr << "Failed to initialize database\n";
        }
    }
    return instance;
}

void DatabaseManager::destroyInstance() {
    if (instance) {
        delete instance;
        instance = nullptr;
    }
}

// Initialize database - create tables if they don't exist
bool DatabaseManager::initialize() {
    // Open database connection
    int rc = sqlite3_open(dbPath.c_str(), reinterpret_cast<sqlite3**>(&db));
    
    if (rc != SQLITE_OK) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(static_cast<sqlite3*>(db)) << std::endl;
        return false;
    }
    
    // Create transactions table
    const char* createTransactionsTable = R"(
        CREATE TABLE IF NOT EXISTS transactions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            date TEXT NOT NULL,
            amount REAL NOT NULL,
            category TEXT NOT NULL,
            description TEXT,
            is_income INTEGER NOT NULL,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";
    
    // Create budgets table
    const char* createBudgetsTable = R"(
        CREATE TABLE IF NOT EXISTS budgets (
            category TEXT PRIMARY KEY,
            limit_amount REAL NOT NULL,
            spent_amount REAL DEFAULT 0,
            updated_at DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";
    
    // Create indexes for faster queries
    const char* createIndexes = R"(
        CREATE INDEX IF NOT EXISTS idx_trans_date ON transactions(date);
        CREATE INDEX IF NOT EXISTS idx_trans_category ON transactions(category);
    )";
    
    // Execute all table creation statements
    if (!executeSQL(createTransactionsTable)) return false;
    if (!executeSQL(createBudgetsTable)) return false;
    if (!executeSQL(createIndexes)) return false;
    
    return true;
}

// Execute SQL statement
bool DatabaseManager::executeSQL(const std::string& sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(static_cast<sqlite3*>(db), sql.c_str(), nullptr, nullptr, &errMsg);
    
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }
    
    return true;
}

// Sanitize input to prevent SQL injection
std::string DatabaseManager::sanitizeInput(const std::string& input) {
    std::string sanitized = input;
    size_t pos = 0;
    
    // Replace single quotes with two single quotes (SQL escaping)
    while ((pos = sanitized.find("'", pos)) != std::string::npos) {
        sanitized.replace(pos, 1, "''");
        pos += 2;
    }
    
    return sanitized;
}

// Save a transaction to database
bool DatabaseManager::saveTransaction(const Transaction& trans) {
    std::ostringstream sql;
    sql << "INSERT INTO transactions (date, amount, category, description, is_income) VALUES ('"
        << trans.getDate().toString() << "', "
        << trans.getAmount() << ", '"
        << sanitizeInput(trans.getCategory()) << "', '"
        << sanitizeInput(trans.getDescription()) << "', "
        << (trans.getIsIncome() ? 1 : 0) << ");";
    
    return executeSQL(sql.str());
}

// Load all transactions from database
std::vector<Transaction> DatabaseManager::loadTransactions() {
    std::vector<Transaction> transactions;
    
    const char* sql = "SELECT date, amount, category, description, is_income "
                     "FROM transactions ORDER BY date DESC;";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(static_cast<sqlite3*>(db), sql, -1, &stmt, nullptr);
    
    if (rc == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            // Extract data from each row
            std::string dateStr = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            float amount = static_cast<float>(sqlite3_column_double(stmt, 1));
            std::string category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            std::string description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            bool isIncome = sqlite3_column_int(stmt, 4) == 1;
            
            // Parse date string (YYYY-MM-DD)
            int year, month, day;
            sscanf(dateStr.c_str(), "%d-%d-%d", &year, &month, &day);
            
            // Create transaction and add to vector
            Transaction trans(Date(year, month, day), amount, category, description, isIncome);
            transactions.push_back(trans);
        }
    } else {
        std::cerr << "Failed to load transactions: " << sqlite3_errmsg(static_cast<sqlite3*>(db)) << std::endl;
    }
    
    sqlite3_finalize(stmt);
    return transactions;
}

// Delete a transaction by ID
bool DatabaseManager::deleteTransaction(int id) {
    std::ostringstream sql;
    sql << "DELETE FROM transactions WHERE id = " << id << ";";
    return executeSQL(sql.str());
}

// Save budget to database
bool DatabaseManager::saveBudget(const Budget& budget) {
    auto breakdown = budget.getCategoryBreakdown();
    auto limits = budget.getCategoryLimits();
    
    for (const auto& [category, spent] : breakdown) {
        auto limitIt = limits.find(category);
        if (limitIt != limits.end()) {
            std::ostringstream sql;
            sql << "INSERT OR REPLACE INTO budgets (category, limit_amount, spent_amount) VALUES ('"
                << sanitizeInput(category) << "', "
                << limitIt->second << ", "
                << spent << ");";
            
            if (!executeSQL(sql.str())) {
                return false;
            }
        }
    }
    
    return true;
}

// Load budget from database
bool DatabaseManager::loadBudget(Budget& budget) {
    const char* sql = "SELECT category, limit_amount FROM budgets;";
    sqlite3_stmt* stmt;
    
    int rc = sqlite3_prepare_v2(static_cast<sqlite3*>(db), sql, -1, &stmt, nullptr);
    
    if (rc == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            float limit = static_cast<float>(sqlite3_column_double(stmt, 1));
            
            budget.addCategory(category, limit);
        }
    } else {
        std::cerr << "Failed to load budget: " << sqlite3_errmsg(static_cast<sqlite3*>(db)) << std::endl;
        sqlite3_finalize(stmt);
        return false;
    }
    
    sqlite3_finalize(stmt);
    return true;
}

// Query transactions by category
std::vector<Transaction> DatabaseManager::getTransactionsByCategory(const std::string& category) {
    std::vector<Transaction> transactions;
    
    std::ostringstream sql;
    sql << "SELECT date, amount, category, description, is_income FROM transactions "
        << "WHERE category = '" << sanitizeInput(category) << "' ORDER BY date DESC;";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(static_cast<sqlite3*>(db), sql.str().c_str(), -1, &stmt, nullptr);
    
    if (rc == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string dateStr = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            float amount = static_cast<float>(sqlite3_column_double(stmt, 1));
            std::string cat = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            std::string description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            bool isIncome = sqlite3_column_int(stmt, 4) == 1;
            
            int year, month, day;
            sscanf(dateStr.c_str(), "%d-%d-%d", &year, &month, &day);
            
            Transaction trans(Date(year, month, day), amount, cat, description, isIncome);
            transactions.push_back(trans);
        }
    }
    
    sqlite3_finalize(stmt);
    return transactions;
}

// Query transactions by month
std::vector<Transaction> DatabaseManager::getTransactionsByMonth(int month, int year) {
    std::vector<Transaction> transactions;
    
    std::ostringstream sql;
    sql << "SELECT date, amount, category, description, is_income FROM transactions "
        << "WHERE strftime('%Y', date) = '" << year << "' "
        << "AND strftime('%m', date) = '" << std::setfill('0') << std::setw(2) << month << "' "
        << "ORDER BY date DESC;";
    
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(static_cast<sqlite3*>(db), sql.str().c_str(), -1, &stmt, nullptr);
    
    if (rc == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string dateStr = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            float amount = static_cast<float>(sqlite3_column_double(stmt, 1));
            std::string category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            std::string description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            bool isIncome = sqlite3_column_int(stmt, 4) == 1;
            
            int y, m, d;
            sscanf(dateStr.c_str(), "%d-%d-%d", &y, &m, &d);
            
            Transaction trans(Date(y, m, d), amount, category, description, isIncome);
            transactions.push_back(trans);
        }
    }
    
    sqlite3_finalize(stmt);
    return transactions;
}

} // namespace FinanceTracker