//
// Created by warnap on 13.06.2026.
//
#include <client/game.h>


Game::Game(std::vector<std::reference_wrapper<player>>& arrayOfPlayers, sf::Vector2i sizeOfWindow) : map(), arrayOfPlayers_(arrayOfPlayers),
                                                                          miniMapRender(map, arrayOfPlayers),
                                                                          cameraRender(miniMapRender.getArrOfSizeOfRays(), sizeOfWindow) {
}


void Game::MovePlayer(sf::Vector2f vector, unsigned int idOfPlayer) {
    arrayOfPlayers_.at(idOfPlayer).get().movePlayer(vector, this->map);
}

void Game::draw(sf::RenderWindow& window) {
    window.clear();
    miniMapRender.calculatePlayers();
    cameraRender.draw(window);
    miniMapRender.draw(window);
    window.display();
}

void Game::RotatePlayer(sf::Angle angle, unsigned int idOfPlayer) {
    arrayOfPlayers_.at(idOfPlayer).get().rotatePlayer(angle);
}

