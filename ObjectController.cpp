#include "ObjectController.h"
using namespace sf;
using namespace std;

int ObjectController::checkCollision(Sprite *sprite, int xPadding, int yPadding, int ySpeed, int xSpeed)
{
    // return 0;
    // cout << rect.left << ", " << rect.width << endl;
    FloatRect spriteBounds = sprite->getGlobalBounds();
    IntRect spriteRect(Vector2i(spriteBounds.position.x + xPadding, spriteBounds.position.y + yPadding), Vector2i(spriteBounds.size.x - 2 * xPadding, spriteBounds.size.y - yPadding));
    IntRect spriteRectNext(Vector2i(spriteBounds.position.x + xPadding + xSpeed + abs(ySpeed), spriteBounds.position.y + yPadding + ySpeed + abs(xSpeed)), Vector2i(spriteBounds.size.x - 2 * xPadding - 2 * abs(ySpeed), spriteBounds.size.y - yPadding - 2 * abs(xSpeed)));
    // cout << spriteRect.left << ", " << spriteRect.width << endl;
    if (this->rect.findIntersection(spriteRect))
    {
        if (this->rect.findIntersection(spriteRectNext))
            return 1;
        else
            return 0;
    }

    else
        return 0;
}

RectangleShape ObjectController::drawObject()
{

    return shape;
}