#include "BookingManager.hpp"
#include <iostream>

BookingManager::BookingManager(std::shared_ptr<SeatRepository> seat_repo) 
    : seat_repo_(seat_repo) {}

bool BookingManager::checkUserBookingLimit(int user_id) {
    // здесь могли бы быть ограничения
    return true; 
}

std::pair<bool, std::string> BookingManager::processBooking(int seat_id, int user_id) {
    std::cout << "[BookingManager] Processing booking request: User " << user_id 
              << " wants seat " << seat_id << std::endl;

    if (!checkUserBookingLimit(user_id)) {
        return {false, "User has reached the maximum limit of bookings."};
    }

    bool success = seat_repo_->reserveSeat(seat_id, user_id);

    if (success) {
        // Здесь могла бы быть логика отправки email/SMS уведомления
        std::cout << "[BookingManager] Sending booking confirmation email to user " << user_id << std::endl;
        return {true, "Booking successful!"};
    } else {
        return {false, "Seat is already booked or does not exist."};
    }
}