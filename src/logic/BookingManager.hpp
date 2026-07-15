#pragma once
#include "../database/SeatRepository.hpp"
#include <memory>
#include <string>

class BookingManager {
public:
    explicit BookingManager(std::shared_ptr<SeatRepository> seat_repo);
    std::pair<bool, std::string> processBooking(int seat_id, int user_id);

private:
    std::shared_ptr<SeatRepository> seat_repo_;
    bool checkUserBookingLimit(int user_id);
};