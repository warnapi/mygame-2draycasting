//
// Created by warnap on 15.07.2026.
//

#ifndef PERSON_GAMES_CAMERARENDER_H
#define PERSON_GAMES_CAMERARENDER_H

#include "SFML/Graphics.hpp"
#include "../../../../../../../games/mingw64/ucrt64/include/c++/16.1.0/vector"
#include <shared/game_const.h>
#include <shared/rayInfo.h>
#include "../../../../../../../games/mingw64/ucrt64/include/c++/16.1.0/cstdint"

class CameraRender {
private:
    sf::Vector2i sizeofWindow_;
    std::vector<RayInfo>& arrOfSizeOfRays_;
    std::vector<sf::RectangleShape> arrOfLineShapes_;
    void initLines();
    sf::Vector2f calculateLineSize(float distance);
    sf::Vector2f calculatePosition(sf::Vector2f sizeOfLine, int index);
    sf::Color calculateDarkness(RayInfo distance, sf::Color baseColor);
    void updateShapes();
public:
    void draw(sf::RenderWindow& window);
    CameraRender(std::vector<RayInfo>&  arrOfSizeOfRays, sf::Vector2i sizeofWindow);
};


#endif //PERSON_GAMES_CAMERARENDER_H
