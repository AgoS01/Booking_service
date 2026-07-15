#include "SeatRepository.hpp"
#include <iostream>

SeatRepository::SeatRepository(std::shared_ptr<DbPool> pool) : pool_(pool) {}

std::vector<Seat> SeatRepository::getAllSeats() {
    auto conn = pool_->acquire();
    std::vector<Seat> seats;
    try {
        pqxx::work tx(*conn);
        pqxx::result res = tx.exec("SELECT id, seat_number, row_number, is_booked, price FROM seats ORDER BY id;");
        
        for (const auto& row : res) {
            seats.push_back({
                row["id"].as<int>(),
                row["seat_number"].as<int>(),
                row["row_number"].is_null() ? 0 : row["row_number"].as<int>(),
                row["is_booked"].as<bool>(),
                row["price"].as<double>()
            });
        }
        tx.commit();
    } catch (const std::exception& e) {
        std::cerr << "Error getting seats: " << e.what() << std::endl;
    }
    pool_->release(conn);
    return seats;
}

bool SeatRepository::reserveSeat(int seat_id, int user_id) {
    auto conn = pool_->acquire();
    bool success = false;
    
    try {
        pqxx::work tx(*conn); // Старт транзакции

        // Пессимистическая блокировка выбранного места
        pqxx::result res = tx.exec_params(
            "SELECT is_booked FROM seats WHERE id = $1 FOR UPDATE;", seat_id
        );

        if (res.empty()) {
            std::cerr << "Seat with ID " << seat_id << " not found." << std::endl;
        } else {
            bool is_booked = res[0]["is_booked"].as<bool>();
            
            if (!is_booked) {
                // Изменяем статус места на "забронировано"
                tx.exec_params("UPDATE seats SET is_booked = TRUE WHERE id = $1;", seat_id);
                tx.exec_params("INSERT INTO bookings (user_id, seat_id) VALUES ($1, $2);", user_id, seat_id);
                tx.commit();
                success = true;
            } else {
                std::cout << "Seat " << seat_id << " is already booked!" << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Transaction failed: " << e.what() << std::endl;
    }

    pool_->release(conn);
    return success;
}