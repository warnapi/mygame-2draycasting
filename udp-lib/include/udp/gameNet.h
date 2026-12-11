//
// Created by warnap on 11.12.2026.
//

#ifndef PERSON_GAMES_GAMENET_H
#define PERSON_GAMES_GAMENET_H

#pragma once
#include "incomingPacket.h"
#include "message.h"
#include <cstring>
#include <stdexcept>
#include "player.h"
using MsgId = uint8_t;

void feedData(std::span<const uint8_t> data, sockaddr_in targetSockaddr, std::function<void(IncomingPacket packet)> queuePush) {
    if (data.size() < sizeof(MsgId)) return;

    MsgId id;
    memcpy(&id, data.data(), sizeof(MsgId));
    std::span<const uint8_t> payload = data.subspan(sizeof(MsgId));

    switch (id) {
        case(1): {
            player player1;
            memcpy(&player1, payload.data(), sizeof(player));
            queuePush(IncomingPacket{ player1, targetSockaddr });
            break;
        }
        default: {
            break;
        }
    }
}

template<typename T>
struct CorMap;

template<> struct CorMap<player> { static constexpr MsgId id = 1; };

// third layer Parser&Serialize Layer — MessageSerializer
template<typename T>
message serializeData(T structure, sockaddr_in targetSockaddr) {
    std::vector<uint8_t> buffer(sizeof(structure) + sizeof(MsgId));
    MsgId id = CorMap<T>::id;
    switch (id) {
        case(1): {
            memcpy(buffer.data(), &id, sizeof(MsgId));
            memcpy(buffer.data() + sizeof(MsgId), &structure, sizeof(structure));
            return message(buffer, targetSockaddr);
        }
        default: {
            throw std::invalid_argument("Invalid structure");
        }
    }
}

#endif //PERSON_GAMES_GAMENET_H
