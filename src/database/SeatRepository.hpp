#pragma once
#include "DbPool.hpp"
#include <memory>
#include <vector>

struct Seat {
    int id;
    int seat_number;
    int row_number;
    bool is_booked;
    double price;
};

class SeatRepository {
public:
    explicit SeatRepository(std::shared_ptr<DbPool> pool);

    std::vector<Seat> getAllSeats();

    bool reserveSeat(int seat_id, int user_id);

private:
    std::shared_ptr<DbPool> pool_;
};