#include<windows.h>
#include<GL/freeglut.h>
#include<math.h>

void circle(float cx , float cy , float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 50; i++){
        float angle = 2 * 3.1416 * i / 50;
        float x = r * cos(angle);
        float y = r * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// 🌵 Half circle (cactus head)
void halfCircle(float cx , float cy , float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 20; i++){ // half
        float angle = 3.1416 * i / 20;
        float x = r * cos(angle);
        float y = r * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// 🪨 Rock with better shading
void drawRock(float x, float y){
    // base
    glBegin(GL_POLYGON);
    glColor3f(0.5f,0.5f,0.5f);
    glVertex2f(x, y);
    glVertex2f(x+0.04, y+0.02);
    glVertex2f(x+0.02, y+0.04);
    glVertex2f(x-0.02, y+0.04);
    glVertex2f(x-0.04, y+0.02);
    glEnd();

    // shadow
    glBegin(GL_POLYGON);
    glColor3f(0.3f,0.3f,0.3f);
    glVertex2f(x, y);
    glVertex2f(x+0.02, y+0.01);
    glVertex2f(x+0.01, y+0.02);
    glEnd();

    // highlight
    glBegin(GL_POLYGON);
    glColor3f(0.7f,0.7f,0.7f);
    glVertex2f(x+0.02, y+0.05);
    glVertex2f(x+0.06, y+0.07);
    glVertex2f(x+0.04, y+0.03);
    glEnd();
}

// 🌵 Cactus with shading + head
void drawCactus(float x, float y){

    // body main
    glBegin(GL_QUADS);
    glColor3f(0.0f,0.6f,0.25f);
    glVertex2f(x, y);
    glVertex2f(x+0.05, y);
    glVertex2f(x+0.05, y+0.25);
    glVertex2f(x, y+0.25);
    glEnd();

    // body shade
    glBegin(GL_QUADS);
    glColor3f(0.0f,0.4f,0.15f);
    glVertex2f(x+0.025, y);
    glVertex2f(x+0.05, y);
    glVertex2f(x+0.05, y+0.25);
    glVertex2f(x+0.025, y+0.25);
    glEnd();

    // left arm
    glBegin(GL_QUADS);
    glColor3f(0.0f,0.6f,0.25f);
    glVertex2f(x-0.03, y+0.12);
    glVertex2f(x, y+0.12);
    glVertex2f(x, y+0.17);
    glVertex2f(x-0.03, y+0.17);
    glEnd();

    // right arm
    glBegin(GL_QUADS);
    glVertex2f(x+0.05, y+0.15);
    glVertex2f(x+0.08, y+0.15);
    glVertex2f(x+0.08, y+0.20);
    glVertex2f(x+0.05, y+0.20);
    glEnd();

    // 🌵 head (half circle)
    glColor3f(0.0f,0.7f,0.3f);
    halfCircle(x+0.025, y+0.25, 0.03);

    // head shade
    glColor3f(0.0f,0.5f,0.2f);
    halfCircle(x+0.03, y+0.25, 0.02);
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    // SKY
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.6f, 0.7f);
    glVertex2f(-1, 0.5);
    glVertex2f( 1, 0.5);
    glVertex2f(1,  1);
    glVertex2f( -1, 1);
    glEnd();

    // Score bar
    glBegin(GL_QUADS);
    glColor3f(0,0,0);
    glVertex2f(-1,0.8);
    glVertex2f(1,0.8);
    glVertex2f(1,1);
    glVertex2f(-1,1);
    glEnd();

    // Cloud
    glColor3f(0.5,0.4,0.3);
    circle(-0.7,0.65,0.11);
    circle(-0.8,0.65,0.09);
    circle(-0.6,0.65,0.08);

    circle(-0.3,0.65,0.1);
    circle(-0.2,0.65,0.09);
    circle(-0.1,0.65,0.08);

    // Desert sides
   glBegin(GL_QUADS);
glColor3f(0.05f, 0.08f, 0.15f);  // night desert color
glVertex2f(0.8, -1);
glVertex2f(1, -1);
glVertex2f(1, 0.5);
glVertex2f(0.8, 0.5);
glEnd();

    glBegin(GL_QUADS);
    glVertex2f(-0.8, -1);
    glVertex2f(-1, -1);
    glVertex2f(-1,  0.5);
    glVertex2f(-0.8, 0.5);
    glEnd();

    // ROAD
    glBegin(GL_QUADS);
    glColor3f(0.18f,0.18f,0.20f);
    glVertex2f(-0.8, -1);
    glVertex2f( 0.8, -1);
    glVertex2f( 0.8, 0.5);
    glVertex2f(-0.8,  0.5);
    glEnd();

    // Road lines
    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2f(-0.6,-1); glVertex2f(-0.6,0.5);
    glVertex2f(0.6,-1);  glVertex2f(0.6,0.5);
    glVertex2f(0.0,-1);  glVertex2f(0.0,0.5);
    glEnd();

    // SUN
    glColor3f(1.0f,1.0f,1.0f);
    circle(0.8,0.65,0.1);
     drawRock(0.85,-0.6);
    drawRock(0.9,-0.8);
    drawRock(-0.95,-0.7); // fixed (moved left)
    drawRock(-0.9,-0.9);

    // 🌵 Cactus
    drawCactus(0.9,0.1);
    drawCactus(-0.95,0.1);

    glFlush();
}

int main(int argc , char **argv){
    glutInit(&argc , argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("Desert Scene Improved");

    glClearColor(1,1,1,1);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
