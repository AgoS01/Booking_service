#include "DbPool.hpp"
#include <iostream>

DbPool::DbPool(const std::string& conn_str, size_t pool_size) : conn_str_(conn_str) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (size_t i = 0; i < pool_size; ++i) {
        try {
            pool_.push(std::make_shared<pqxx::connection>(conn_str_));
        } catch (const std::exception& e) {
            std::cerr << "Failed to create DB connection: " << e.what() << std::endl;
            throw;
        }
    }
    std::cout << "Database connection pool initialized with " << pool_size << " connections." << std::endl;
}

std::shared_ptr<pqxx::connection> DbPool::acquire() {
    std::unique_lock<std::mutex> lock(mutex_);
    cv_.wait(lock, [this]() { return !pool_.empty(); });

    auto conn = pool_.front();
    pool_.pop();
    return conn;
}

void DbPool::release(std::shared_ptr<pqxx::connection> conn) {
    if (!conn) return;
    
    std::lock_guard<std::mutex> lock(mutex_);
    pool_.push(conn);
    cv_.notify_one();
}