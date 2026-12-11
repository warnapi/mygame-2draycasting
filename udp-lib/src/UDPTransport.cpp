//
// Created by warnap on 12.08.2026.
//

#include <udp/UDPTransport.h>
#include <stdexcept>


void UDPTransport::createAndBindSock() {
    if (currentSocket_ == INVALID_SOCKET) {
        currentSocket_ = socket(AF_INET, SOCK_DGRAM, 0);
        if (currentSocket_ == INVALID_SOCKET) {
            WSACleanup();
            throw std::runtime_error("socket creation failed");
        }
        if (bind(currentSocket_, (sockaddr*)&currentSockaddr_, sizeof(currentSockaddr_)) == SOCKET_ERROR)
        {
            closesocket(currentSocket_);
            WSACleanup();
            throw std::runtime_error("bind failed");
        }
    }
}

UDPTransport::UDPTransport(int port) {
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        throw std::runtime_error("WSAStartup failed");
    currentSockaddr_.sin_family = AF_INET;
    currentSockaddr_.sin_addr.S_un.S_addr = htonl(INADDR_ANY);
    currentSockaddr_.sin_port = htons(port);
    createAndBindSock();
}

UDPTransport::UDPTransport() {
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        throw std::runtime_error("WSAStartup failed");
    currentSockaddr_.sin_family = AF_INET;
    currentSockaddr_.sin_addr.S_un.S_addr = ADDR_ANY;
    createAndBindSock();
}

UDPTransport::~UDPTransport() {
    stopReceive();
    WSACleanup();
}

void UDPTransport::startReceive(DataCallback cb, ITransport::QueuePush qp) {
    createAndBindSock();

    readerThread = std::thread([this, cb = std::move(cb), qp = std::move(qp)]() {

        sockaddr_in targetSockaddr;
        targetSockaddr.sin_family = AF_INET;
        const int sizeOfBuffer = 4096;
        uint8_t buffer[sizeOfBuffer];

        while (running) {
            int TargetSockaddrLen = sizeof(targetSockaddr);
            int len = recvfrom(currentSocket_, (char*)buffer, sizeOfBuffer, 0, (sockaddr*)&targetSockaddr, &TargetSockaddrLen);
            if (len == SOCKET_ERROR) {
                if (WSAGetLastError() == WSAENOTSOCK || !running) {
                    break;
                }
                continue;
            }
            if (cb) {
                cb(std::span<const uint8_t>(buffer, len), targetSockaddr, qp);
            }
        }
    });
}

void UDPTransport::send(message msg) {
    createAndBindSock();
    sendto(currentSocket_, reinterpret_cast<const char*>(msg.payload.data()), static_cast<int>(msg.payload.size()), 0, (sockaddr*)&msg.targetSockaddr_, sizeof(msg.targetSockaddr_));
}

void UDPTransport::stopReceive() {
    running = false;
    if (currentSocket_ != INVALID_SOCKET) {
        closesocket(currentSocket_);
        currentSocket_ = INVALID_SOCKET;
    }
    if (readerThread.joinable()) {
        readerThread.join();
    }
}
