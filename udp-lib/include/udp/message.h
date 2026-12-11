//
// Created by warnap on 11.12.2026.
//

#ifndef PERSON_GAMES_MESSAGE_H
#define PERSON_GAMES_MESSAGE_H

#include <winsock2.h>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

struct message {
    std::vector<uint8_t> payload;
    sockaddr_in targetSockaddr_;
    message(std::vector<uint8_t> vec, sockaddr_in targetSockaddr) : payload(std::move(vec)), targetSockaddr_(targetSockaddr) {};
};



#endif //PERSON_GAMES_MESSAGE_H
