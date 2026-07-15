cmake_minimum_required(VERSION 3.20)
project(BookingService CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS system thread)
find_package(Threads REQUIRED)
find_library(PQXX_LIB pqxx REQUIRED)
find_path(PQXX_INCLUDE_DIR pqxx/pqxx REQUIRED)
file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE src ${PQXX_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} 
    PRIVATE 
        Boost::system 
        Boost::thread
        ${PQXX_LIB}
        Threads::Threads
)