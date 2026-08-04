#include "Client.hpp"
#include "Logger.hpp"
#include "Protocol.hpp"
#include <chrono>
#include <format>
#include <random>
#include <ws2tcpip.h>
namespace CPM {
bool Client::Start(const ConnectionConfig& c){if(running_.exchange(true))return false;worker_=std::thread(&Client::Run,this,c);return true;}
void Client::Stop(){running_=false;if(socket_!=INVALID_SOCKET){closesocket(socket_);socket_=INVALID_SOCKET;}if(worker_.joinable())worker_.join();WSACleanup();Logger::Get().Info("CPM Client finalizado.");}
void Client::Run(ConnectionConfig c){WSADATA d{};if(WSAStartup(MAKEWORD(2,2),&d)!=0){Logger::Get().Error("WSAStartup falhou.");running_=false;return;}socket_=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);if(socket_==INVALID_SOCKET){Logger::Get().Error("Não foi possível criar o socket UDP.");running_=false;return;}DWORD timeout=3000;setsockopt(socket_,SOL_SOCKET,SO_RCVTIMEO,reinterpret_cast<const char*>(&timeout),sizeof(timeout));sockaddr_in server{};server.sin_family=AF_INET;server.sin_port=htons(c.port);if(inet_pton(AF_INET,c.address.c_str(),&server.sin_addr)!=1){addrinfo hints{};hints.ai_family=AF_INET;hints.ai_socktype=SOCK_DGRAM;addrinfo* r{};if(getaddrinfo(c.address.c_str(),nullptr,&hints,&r)!=0||!r){Logger::Get().Error("Endereço do servidor inválido.");running_=false;return;}server.sin_addr=reinterpret_cast<sockaddr_in*>(r->ai_addr)->sin_addr;freeaddrinfo(r);}Logger::Get().Info(std::format("Conectando a {}:{}...",c.address,c.port));const auto nonce=(static_cast<std::uint64_t>(std::random_device{}())<<32)|std::random_device{}();const auto hello=Protocol::Make(Protocol::Type::Hello,Protocol::Hello{nonce});sendto(socket_,reinterpret_cast<const char*>(&hello),sizeof(hello),0,reinterpret_cast<sockaddr*>(&server),sizeof(server));Protocol::Packet<Protocol::Welcome> welcome{};sockaddr_in source{};int size=sizeof(source);const int received=recvfrom(socket_,reinterpret_cast<char*>(&welcome),sizeof(welcome),0,reinterpret_cast<sockaddr*>(&source),&size);if(received!=sizeof(welcome)||!Protocol::Valid(welcome.header,received)||welcome.header.type!=Protocol::Type::Welcome){Logger::Get().Error("Servidor não respondeu ao handshake CPM.");running_=false;return;}Logger::Get().Info(std::format("Conectado. Player ID: {}",welcome.payload.playerId));while(running_)std::this_thread::sleep_for(std::chrono::milliseconds(100));}
}
