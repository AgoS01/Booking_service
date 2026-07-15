#pragma once
#include <boost/asio.hpp>
#include <thread>
#include <vector>
#include <memory>
#include "../logic/BookingManager.hpp"
#include <boost/asio/executor_work_guard.hpp>

using boost::asio::ip::tcp;

class HttpServer {
public:
    HttpServer(const std::string& address, unsigned short port, int thread_count, std::shared_ptr<BookingManager> manager);
    ~HttpServer();

    void start();

private:
    void do_accept();
    void handle_client(tcp::socket socket);

    boost::asio::io_context io_context_;
    boost::asio::executor_work_guard<boost::asio::io_context::executor_type> work_guard_;
    tcp::acceptor acceptor_;
    std::vector<std::thread> thread_pool_;
    std::shared_ptr<BookingManager> booking_manager_;
};