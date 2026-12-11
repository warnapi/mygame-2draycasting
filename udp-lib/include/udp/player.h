//
// Created by warnap on 08.06.2026.
//

#ifndef PLAYER_GAMES_PLAYER_H
#define PLAYER_GAMES_PLAYER_H
#include <shared/map.h>
#include <shared/game_const.h>
#include <cstdint>


class player {
private:
    uint8_t playerId;
    uint8_t hickPoint;
    sf::Vector2f position;
    sf::Angle angle;
public:
    sf::Vector2f getPosition() const;

    sf::Angle getAngle() const;

    player(sf::Vector2f position, uint8_t id);

    void movePlayer(sf::Vector2f vectorOfVelocity, Map& map);

    void rotatePlayer(sf::Angle angle1);

    uint8_t getId() const;
};


#endif

