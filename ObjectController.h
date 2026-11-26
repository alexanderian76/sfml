#pragma once

#ifndef OBJECT_CONTROLLER_H
#define OBJECT_CONTROLLER_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include <stdio.h>
#include <string>
#include "utils/utils.h"
#include "consts.h"

using namespace sf;
using namespace std;

class ObjectController
{
public:
    ObjectController(int x, int y)
    {
        this->x = x;
        this->y = y;
        this->rect = IntRect(Vector2i(x, y), Vector2i(width, height));
        
        this->color = Color::Blue;
        // Use a colored rectangle instead of sprite
        this->shape.setSize(Vector2f(width, height));
        this->shape.setPosition(Vector2f(x, y));
        this->shape.setFillColor(this->color);
    }
    int checkCollision(Sprite *, int xPadding, int yPadding, int ySpeed, int xSpeed);
    RectangleShape drawObject();
    int check = 0;
    Color color;
    RectangleShape shape;
    static void wall(int startX, int startY, int length, bool isVertical, std::vector<ObjectController> &items)
    {

        int posX = startX;
        int posY = startY;

        for (int i = 0; i < length; i++)
        {

            items.emplace_back(posX, posY);
            if (isVertical)
            {
                posY += 10 * scale;
            }
            else
            {
                posX += 10 * scale;
            }
        }

    }

    ~ObjectController()
    {
     //   cout << "DELETE OBJECT_CONTROLLER" << endl;
        //  delete sprite;
    }

private:
    IntRect rect;
    int x, y, width = 10 * scale, height = 10 * scale;
};

#endif