//
// Created by warnap on 11.12.2026.
//

#ifndef PERSON_GAMES_INCOMINGPACKET_H
#define PERSON_GAMES_INCOMINGPACKET_H


#pragma once
#include <variant>
#include <winsock2.h>
#include "player.h"

// Теперь компилятор знает размер player, и variant собирается без ошибок
using ParsedData = std::variant<player>;

struct IncomingPacket {
    ParsedData structure_;
    sockaddr_in sender_;
};

#endif //PERSON_GAMES_INCOMINGPACKET_H
