#include <lessons.h>


void drawTexture(int id , int w,int h){
    glBindTexture(GL_TEXTURE_2D,id);
    glBegin(GL_QUADS);

    glTexCoord2d(0, 0);
     glVertex2d(-w/2., -h/2.); // Левый нижний угол
    glTexCoord2d(1, 0);
     glVertex2d(+w/2., -h/2.); // Правый нижний угол
    glTexCoord2d(1, 1);
     glVertex2d(+w/2., +h/2.); // Правый верхний угол
    glTexCoord2d(0, 1);
     glVertex2d(-w/2., +h/2.); // Левый верхний угол

    glEnd();
    glBindTexture(GL_TEXTURE_2D,0);
}
