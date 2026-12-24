#include <lessons.h>
#include <cstdlib>
#include <ctime>
#include "library.h"


int sgdusj = 0;
class GameObject {
protected:
    vec2 pos;
    vec2 size;
    int texture;

public:

    GameObject(
        vec2 pos,
        vec2 size,
        int texture
    ):
        pos(pos),
        size(size),
        texture(texture)
    {
    }

    virtual void draw() {
        glPushMatrix();
        glTranslated(pos.x, pos.y, 0);
        drawTexture(texture, size.x, size.y);
        glPopMatrix();
    }

    virtual bool isTouched(
            const GameObject* ast
    ) {


        bool notTouchedX = this->pos.x + this->size.x / 2 < ast->pos.x - ast->size.x / 2
                        || ast->pos.x + ast->size.x / 2 < this->pos.x - this->size.x / 2;
        bool notTouchedY = this->pos.y + this->size.y / 2 < ast->pos.y - ast->size.y / 2
                        || ast->pos.y + ast->size.y / 2 < this->pos.y - this->size.y / 2;

        bool notTouched = notTouchedX || notTouchedY;
        return !notTouched;
    }

    virtual ~GameObject() {};
};





class Spaceship: public GameObject {
private:
    double speed;

public:
    // RAII
    Spaceship(
        double x,
        double y
    ):
        GameObject(
            { x, y },
            { 100, 142 },
            loadTexture("../lessons/space/images/spaceflot.jpg")
        ),
        speed(5)
    {
    }

    void move() {

        int dir = 0;
        if (isKeyPressed('A')) {
            dir = -1;
        } else if (isKeyPressed('D')) {
            dir = 1;
        }

        double nextX = pos.x + dir * speed;

        if (nextX > 50 && nextX < getViewportWidth() - 50 ){
            pos.x = nextX;
        }
    }

};



class Asteroid: public GameObject {
public:

    Asteroid(
        double x,
        double y
    ):
        GameObject(
            { x, y },
            { 85, 85 },
            loadTexture("../lessons/space/images/asteroid.jpg")
        )
    {  
    }

    void draw() {
        
        pos.y -= 2;

        if (pos.y < -(getViewportHeight()+100)) {
            pos.y = getViewportHeight() + 50;
            pos.x = 50 + rand() % (getViewportWidth() - 100);
        }

        GameObject::draw();
    }

    void del(){
        pos.y = 5000;
    }


};


const int countAsteroid = 5;
Spaceship* spaceship;
Asteroid* asteroid[countAsteroid];

void initGame(){

    spaceship = new Spaceship(
        getViewportWidth() / 2,
        getViewportHeight() / 2
    );


    for (int i = 0; i < countAsteroid; i++) {
        asteroid[i] = new Asteroid(
            50 + rand() % (getViewportWidth() - 100),
            getViewportHeight() + 50 + i * 200  
        );

    }
}



void drawGame2d(){
    spaceship->draw();
    spaceship->move();
    
    for (int i = 0; i < countAsteroid; i++) {
        asteroid[i]->draw();

        if (spaceship->isTouched(asteroid[i])) {
            asteroid[i]->del();
        }
    }
}


