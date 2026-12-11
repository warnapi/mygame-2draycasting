//
// Created by warnap on 12.08.2026.
//

#ifndef PERSON_GAMES_UDPTRANSPORT_H
#define PERSON_GAMES_UDPTRANSPORT_H

#pragma once
#include "ITransport.h"
#include <thread>
#include <atomic>

class UDPTransport : public ITransport {
private:
    WSADATA data{};
    sockaddr_in currentSockaddr_{};
    SOCKET currentSocket_ = INVALID_SOCKET;
    std::thread readerThread;
    std::atomic<bool> running = true;

    void createAndBindSock();

public:
    UDPTransport(int port);
    UDPTransport();

    ~UDPTransport();

    void startReceive(DataCallback cb, QueuePush qp) override;

    void send(message msg) override;

    void stopReceive() override;
};

#endif //PERSON_GAMES_UDPTRANSPORT_H
