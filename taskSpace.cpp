#include <lessons.h>
#include <cstdlib>
#include <ctime>
#include "library.h"


class Spaceship;
class Asteroid;

const int countAsteroid = 5;

class Game {
public:
    Spaceship* spaceship;
    Asteroid* asteroid[countAsteroid];

    Game();

    void draw();
    void move();
    
};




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

    virtual void move(const Game*) {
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
    int score;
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
            loadTexture("../lessons/space/images/spaceflot.png")
        ),
        speed(5)
    {
    }

    void draw() override{
        int a = score % 10;
        int b = score / 10 % 10;
        int c = score / 100 % 10;
        drawNumber(50, getViewportHeight() - 50, 20, c);
        drawNumber(100, getViewportHeight() - 50, 20, b);
        drawNumber(150, getViewportHeight() - 50, 20, a);

        GameObject::draw();
    }

    void move(const Game* game) override;

};



class Asteroid: public GameObject {
private:
    int type;

    Asteroid(
        double x,
        double y,
        int type
    ):
        GameObject(
            { x, y },
            { 50. * type, 50. * type },
            loadTexture("../lessons/space/images/asteroid.png")
        ),
        type (type)
    { 
    }


public:

    
    Asteroid(
        double x,
        double y
    ):
        Asteroid(
            x,
            y,
            rand() % 3 + 1
        )
    { 
    }

    void move(const Game* game) override {
        
        if (game->spaceship->isTouched(this)) {
            reset();
        }

        pos.y -= 2;

        if (pos.y < -(getViewportHeight()+100)) {
            pos.y = getViewportHeight() + 50;
            pos.x = 50 + rand() % (getViewportWidth() - 100);
        }

        
    }

    void reset() {
        pos.x = 50 + rand() % (getViewportWidth() - 100);
        pos.y = getViewportHeight() + size.y + rand() % 200;
    }


};


Game::Game() {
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

void Game::draw() {
    spaceship->draw();
    for (int i = 0; i < countAsteroid; i++) {
        asteroid[i]->draw();
    }
}

void Game::move() {
    spaceship->move(this);
    for (int i = 0; i < countAsteroid; i++) {
        asteroid[i]->move(this);
    }
}





void Spaceship::move(const Game* game) {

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

    for (int i = 0; i < countAsteroid; ++i) {
        const Asteroid* a = game->asteroid[i];
        if (isTouched(a)) {
            score += 10;
        }
    }
}









Game* game;

void initGame(){
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    game = new Game();
}

void drawGame2d(){
    game->move();
    game->draw();
}


