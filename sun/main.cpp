#include<windows.h>
#include<GL/freeglut.h>
#include<math.h>

float speed=0.015;
float sunY=-1.5;
float moonY=-1.5;
int state=0;
void circle(float cx, float cy, float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2d(cx,cy);
    for(int i=0;i<=360;i++){
        float angle=2*3.1416*i/360;
        float x=r*cos(angle);
        float y=r*sin(angle);
        glVertex2d(cx+x , cy+y);
    }
    glEnd();
}

void sun(){
    glColor3f(1.0f,0.8f,0.0f);
    circle(0.5,sunY,0.15);
}

void Moon(){
    glColor3f(0.96f,0.96f,0.98f);
    circle(0.5,moonY,0.15);
}

void sky(){
    if(state==1){
        glColor3f(0.0f,0.0f,0.2f);
    }else{
        glColor3f(0.5,0.6,0.7);
    }
    glBegin(GL_QUADS);
    glVertex2d(-1.0,1.0);
    glVertex2d(1.0,1.0);
    glVertex2d(1.0,0.3);
    glVertex2d(-1.0,0.3);
    glEnd();
}

void ground(){
    if(state==1){
        glColor3f(0.0f,0.3f,0.0f);
    }else{
        glColor3f(0.1,0.6,0.1);
    }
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
    if(state==0){
        sun();
    }else{
        Moon();
    }
    ground();
    glFlush();
}

void update(int value){
    if(state==0){
        sunY+=speed;
        if(sunY>1.5){
            sunY=-1.5;
            state=1;
            moonY=-1.5;
        }
    }else{
        moonY+=speed;
        if(moonY>1.5){
            moonY=-1.5;
            state=0;
            sunY=-1.5;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

int main(int argc , char **argv){
    glutInit(&argc , argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800,600);
    glutCreateWindow("Day Night Scence");
    glClearColor(1, 1, 1, 1);
    glutTimerFunc(16,update,0);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
