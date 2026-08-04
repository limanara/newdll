#pragma once
#include "Config.hpp"
#include <atomic>
#include <thread>
#include <winsock2.h>
namespace CPM { class Client { public: bool Start(const ConnectionConfig&);void Stop(); private:void Run(ConnectionConfig);std::atomic_bool running_{false};std::thread worker_;SOCKET socket_{INVALID_SOCKET};}; }
