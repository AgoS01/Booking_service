#include "HttpServer.hpp"
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <iostream>
#include <sstream>

namespace beast = boost::beast;
namespace http = beast::http;

HttpServer::HttpServer(const std::string& address, unsigned short port, int thread_count, std::shared_ptr<BookingManager> manager)
    : io_context_(),
      work_guard_(boost::asio::make_work_guard(io_context_)), // Инициализируем guard
      acceptor_(io_context_, tcp::endpoint(boost::asio::ip::make_address(address), port)),
      booking_manager_(manager) {
    
    for (int i = 0; i < thread_count; ++i) {
        thread_pool_.emplace_back([this, i]() {
            std::cout << "[Worker Thread " << i << "] Started and waiting for tasks..." << std::endl;
            io_context_.run(); // потоки не завершатся, пока существует work_guard_
        });
    }
}

HttpServer::~HttpServer() {
    work_guard_.reset(); // Разрешаем io_context завершить работу
    io_context_.stop();
    for (auto& t : thread_pool_) {
        if (t.joinable()) {
            t.join();
        }
    }
    std::cout << "[HttpServer] Stopped." << std::endl;
}

void HttpServer::start() {
    std::cout << "[HttpServer] Listening on " << acceptor_.local_endpoint().address().to_string() 
              << ":" << acceptor_.local_endpoint().port() << "..." << std::endl;
    do_accept();
}

void HttpServer::do_accept() {
    acceptor_.async_accept([this](boost::system::error_code ec, tcp::socket socket) {
        if (!ec) {
            std::cout << "\n[HttpServer] [NEW CONNECTION] Client connected from: " 
                      << socket.remote_endpoint().address().to_string() 
                      << ":" << socket.remote_endpoint().port() << std::endl;

            // Передаем сокет в пул потоков на обработку
            std::thread(&HttpServer::handle_client, this, std::move(socket)).detach();
        } else {
            std::cerr << "[HttpServer] [ACCEPT ERROR]: " << ec.message() << std::endl;
        }
        do_accept();
    });
}

void HttpServer::handle_client(tcp::socket socket) {
    std::cout << "[Worker] [START] Handling client in thread: " << std::this_thread::get_id() << std::endl;
    
    beast::error_code ec;
    beast::flat_buffer buffer;
    http::request<http::string_body> req;

    std::cout << "[Worker] [READ] Reading HTTP request..." << std::endl;
    http::read(socket, buffer, req, ec);

    if (ec) {
        std::cerr << "[Worker] [READ ERROR]: " << ec.message() << std::endl;
        return;
    }

    std::cout << "[Worker] [READ SUCCESS] Method: " << req.method_string() 
              << " | Target: " << req.target() << std::endl;
    std::cout << "[Worker] [BODY]: " << req.body() << std::endl;

    int seat_id = -1;
    int user_id = -1;

    if (req.method() == http::verb::post) {
        std::string body = req.body();
        std::stringstream ss(body);
        std::string param;
        while (std::getline(ss, param, '&')) {
            size_t eq = param.find('=');
            if (eq != std::string::npos) {
                std::string key = param.substr(0, eq);
                std::string val = param.substr(eq + 1);
                if (key == "seat_id") {
                    try { seat_id = std::stoi(val); } catch (...) {}
                }
                if (key == "user_id") {
                    try { user_id = std::stoi(val); } catch (...) {}
                }
            }
        }
    }

    std::cout << "[Worker] [PARSED] seat_id: " << seat_id << ", user_id: " << user_id << std::endl;

    http::response<http::string_body> res;
    res.version(req.version());
    res.keep_alive(false);

    if (seat_id != -1 && user_id != -1) {
        std::cout << "[Worker] [DB CALL] Invoking BookingManager..." << std::endl;
        
        auto [success, message] = booking_manager_->processBooking(seat_id, user_id);

        std::cout << "[Worker] [DB RETURN] Success: " << (success ? "YES" : "NO") 
                  << " | Message: " << message << std::endl;

        std::string json_response = "{\"success\":" + std::string(success ? "true" : "false") + 
                                    ",\"message\":\"" + message + "\"}";

        res.result(success ? http::status::ok : http::status::bad_request);
        res.set(http::field::content_type, "application/json");
        res.body() = json_response;
    } else {
        std::cout << "[Worker] [INVALID PARAMS] Sending bad request..." << std::endl;
        std::string err_json = "{\"error\":\"Invalid parameters. Use POST with body: seat_id=X&user_id=Y\"}";
        res.result(http::status::bad_request);
        res.set(http::field::content_type, "application/json");
        res.body() = err_json;
    }

    res.prepare_payload();
    
    std::cout << "[Worker] [WRITE] Sending response..." << std::endl;
    http::write(socket, res, ec);
    
    if (ec) {
        std::cerr << "[Worker] [WRITE ERROR]: " << ec.message() << std::endl;
    } else {
        std::cout << "[Worker] [SUCCESS] Response sent, closing socket." << std::endl;
    }
    
    socket.shutdown(tcp::socket::shutdown_both, ec);
}