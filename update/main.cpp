#include<windows.h>

#include<GL/freeglut.h>

#include<math.h>

float speed = 0.01;

float Angle=0;

void circle(float cx, float cy, float r){

    glBegin(GL_TRIANGLE_FAN);

    glVertex2d(cx,cy);

    for(int i=0;i<=50;i++){

        float angle=2*3.1416*i/50;

        float x=r*sin(angle);

        float y=r*cos(angle);

        glVertex2d(cx+x , cy+y);

    }


    glEnd();


}

void sun(){

    glColor3f(1.0f,0.8f,0.0f);

    circle(0.5,0.6,0.15);

}

void sky(){

     glColor3f(0.5,0.6,0.7);

     glBegin(GL_QUADS);

     glVertex2d(-1.0,1.0);

     glVertex2d(1.0,1.0);

     glVertex2d(1.0,0.3);

     glVertex2d(-1.0,0.3);

     glEnd();



}

void ground(){

     glColor3f(0.1,0.6,0.0);

     glBegin(GL_QUADS);

     glVertex2d(-1.0,0.3);

     glVertex2d(1.0,0.3);

     glVertex2d(1.0,-1.0);

     glVertex2d(-1.0,-1.0);

     glEnd();


}

void display(){

    glClear(GL_COLOR_BUFFER_BIT);

    sky();

    glPushMatrix();
    glTranslatef(0,Angle,0);
    sun();
    glPopMatrix();

    ground();







    glFlush();

}

void update(int value){

    Angle+=speed;

    if(Angle>1.2){

        speed=-0.02f;

    }if(Angle<-0.7){
     speed+=0.02f;
    }

    glutPostRedisplay();

    glutTimerFunc(16,update,0);

}


int main(int argc , char **argv){

    glutInit(&argc , argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(800,600);

    glutCreateWindow("Rain Scene");

    glClearColor(1, 1, 1, 1);

     glutTimerFunc(16,update,0);


    glutDisplayFunc(display);


    glutMainLoop();

    return 0;

}

