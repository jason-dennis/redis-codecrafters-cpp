cmake_minimum_required(VERSION 3.13)

project(redis-starter-cpp)

file(GLOB_RECURSE SOURCE_FILES src/*.cpp)

set(CMAKE_CXX_STANDARD 23) # Enable the C++23 standard
set(THREADS_PREFER_PTHREAD_FLAG ON)

find_package(Threads REQUIRED)
find_package(asio CONFIG REQUIRED)

add_executable(redis ${SOURCE_FILES}
        include/redis/network/socket.hpp
        src/network/socket.cpp
        include/redis/network/tcp_server.hpp
        src/network/tcp_server.cpp
        include/redis/network/client_connection.hpp
        src/network/client_connection.cpp
        src/main.cpp
        include/redis/resp/resp_protocol.h
        src/resp/resp_protocol.cpp
        include/redis/commands/command_dispatcher.h
        include/redis/storage/kv_store.h
        src/commands/command_dispatcher.cpp
        include/redis/network/poller.h
        src/network/poller.cpp
        include/redis/network/event_loop.h
        src/network/event_loop.cpp
        src/storage/kv_store.cpp
        include/redis/storage/list_store.h
        src/storage/list_store.cpp
        include/redis/storage/string_hash.h)

target_include_directories(redis PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(redis PRIVATE asio asio::asio)
target_link_libraries(redis PRIVATE Threads::Threads)