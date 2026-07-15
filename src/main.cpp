#include "database/DbPool.hpp"
#include "database/SeatRepository.hpp"
#include "logic/BookingManager.hpp"
#include "network/HttpServer.hpp"
#include <iostream>
#include <memory>

int main() {
    try {
        const char* env_conn_str = std::getenv("DB_CONN_STR");
        std::string conn_str = env_conn_str ? env_conn_str : "host=127.0.0.1 port=5432 dbname=booking_db user=db_user password=db_pass";
        
        auto db_pool = std::make_shared<DbPool>(conn_str, 5);

        auto seat_repo = std::make_shared<SeatRepository>(db_pool);
        auto booking_manager = std::make_shared<BookingManager>(seat_repo);

        HttpServer server("0.0.0.0", 8080, 4, booking_manager);
        server.start();

        // Главный поток приложения просто спит, пока воркеры обрабатывают клиентов в фоновом режиме
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}