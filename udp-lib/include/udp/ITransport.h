//
// Created by warnap on 11.12.2026.
//

#ifndef PERSON_GAMES_ITRANSPORT_H
#define PERSON_GAMES_ITRANSPORT_H

#pragma once
#include <functional>
#include <span>
#include "message.h"
#include "incomingPacket.h"

class ITransport {
public:
    virtual ~ITransport() = default;

    using DataCallback = std::function<void(std::span<const uint8_t> data, sockaddr_in targetSockaddr, std::function<void(IncomingPacket packet)> queuePush)>;
    using QueuePush = std::function<void(IncomingPacket packet)>;
    virtual void startReceive(DataCallback cb, QueuePush qp) = 0;

    virtual void send(message msg) = 0;

    virtual void stopReceive() = 0;
};

#endif //PERSON_GAMES_ITRANSPORT_H
