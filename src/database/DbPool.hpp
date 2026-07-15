#pragma once
#include <pqxx/pqxx>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <string>

class DbPool {
public:
    // Конструктор инициализирует пул подключений к БД
    DbPool(const std::string& conn_str, size_t pool_size);
    ~DbPool() = default;

    // Метод для получения свободного соединения (блокирующий)
    std::shared_ptr<pqxx::connection> acquire();

    // Метод для возврата соединения в пул
    void release(std::shared_ptr<pqxx::connection> conn);

private:
    std::string conn_str_;
    std::queue<std::shared_ptr<pqxx::connection>> pool_;
    std::mutex mutex_;
    std::condition_variable cv_;
};