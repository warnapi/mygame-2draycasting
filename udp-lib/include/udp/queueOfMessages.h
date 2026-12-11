//
// Created by warnap on 11.12.2026.
//

#ifndef PERSON_GAMES_QUEUEOFMESSAGES_H
#define PERSON_GAMES_QUEUEOFMESSAGES_H

#pragma once
#include "incomingPacket.h"
#include <queue>
#include <mutex>

class queueOfMesseges {
    std::queue<IncomingPacket> queue_;
    std::mutex mutex_;
public:
    void push(IncomingPacket packet) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(packet);
    }

    bool pop(IncomingPacket& packet) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.empty()) {
            return false;
        }
        packet = std::move(queue_.front());
        queue_.pop();
        return true;
    }
};



#endif //PERSON_GAMES_QUEUEOFMESSAGES_H
