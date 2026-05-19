#include<windows.h>
#include<GL/freeglut.h>
#include<math.h>
float Horijontal=0.0f;
float speed=0.002;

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

void halfCircle(float cx , float cy , float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 20; i++){
        float angle = 3.1416 * i / 20;
        float x = r * cos(angle);
        float y = r * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// Rock
void drawRock(float x, float y){
    glBegin(GL_POLYGON);
    glColor3f(0.25f,0.25f,0.3f);
    glVertex2f(x, y);
    glVertex2f(x+0.04, y+0.02);
    glVertex2f(x+0.02, y+0.04);
    glVertex2f(x-0.02, y+0.04);
    glVertex2f(x-0.04, y+0.02);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.15f,0.15f,0.2f);
    glVertex2f(x, y);
    glVertex2f(x+0.02, y+0.01);
    glVertex2f(x+0.01, y+0.02);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.4f,0.4f,0.5f);
    glVertex2f(x+0.02, y+0.05);
    glVertex2f(x+0.06, y+0.07);
    glVertex2f(x+0.04, y+0.03);
    glEnd();
}

// Cactus


// Mountain
void drawMountain(float x, float y, float w, float h){
    // main body
    glBegin(GL_TRIANGLES);
    glColor3f(0.15f,0.16f,0.22f);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w/2, y + h);
    glEnd();

    // left dark side
    glBegin(GL_TRIANGLES);
    glColor3f(0.08f,0.09f,0.13f);
    glVertex2f(x + w/2, y + h);
    glVertex2f(x, y);
    glVertex2f(x + w*0.38f, y);
    glEnd();

    // snow cap
    glBegin(GL_TRIANGLES);
    glColor3f(0.75f,0.78f,0.85f);
    glVertex2f(x + w*0.35f, y + h*0.65f);
    glVertex2f(x + w*0.65f, y + h*0.65f);
    glVertex2f(x + w/2, y + h);
    glEnd();

    // snow shadow
    glBegin(GL_TRIANGLES);
    glColor3f(0.5f,0.53f,0.62f);
    glVertex2f(x + w/2, y + h);
    glVertex2f(x + w*0.35f, y + h*0.65f);
    glVertex2f(x + w*0.45f, y + h*0.65f);
    glEnd();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    // SKY
    glBegin(GL_QUADS);
    glColor3f(0.01f, 0.01f, 0.05f);
    glVertex2f(-1, 0.5);
    glColor3f(0.05f, 0.05f, 0.12f);
    glVertex2f(1, 0.5);
    glVertex2f(1, 1);
    glVertex2f(-1, 1);
    glEnd();

    // Scorebar
    glBegin(GL_QUADS);
    glColor3f(0.02f,0.02f,0.02f);
    glVertex2f(-1,0.8);
    glVertex2f(1,0.8);
    glVertex2f(1,1);
    glVertex2f(-1,1);
    glEnd();

    // MOON (draw before clouds so clouds pass over it)
    glColor3f(0.9f,0.9f,1.0f);
    circle(0.8,0.65,0.1);

    // Moving clouds (at same y=0.65 as moon so they pass over it)
    glPushMatrix();
    glTranslatef(Horijontal , 0, 0);
    glColor3f(0.2f,0.22f,0.3f);
    circle(-0.7,0.65,0.11);
    circle(-0.8,0.65,0.09);
    circle(-0.6,0.65,0.08);

    circle(-0.3,0.65,0.1);
    circle(-0.2,0.65,0.09);
    circle(-0.1,0.65,0.08);
    glPopMatrix();

    // Desert sides
    glBegin(GL_QUADS);
    glColor3f(0.06f, 0.07f, 0.12f);
    glVertex2f(0.8, -1);
    glVertex2f(1, -1);
    glVertex2f(1, 0.5);
    glVertex2f(0.8, 0.5);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.06f, 0.07f, 0.12f);
    glVertex2f(-0.8, -1);
    glVertex2f(-1, -1);
    glVertex2f(-1,  0.5);
    glVertex2f(-0.8, 0.5);
    glEnd();

    // Mountains drawn AFTER desert sides so they appear on top
    // Right side mountains
    drawMountain(0.78f, -0.1f, 0.28f, 0.45f);
    drawMountain(0.88f, -0.1f, 0.18f, 0.30f);
    // Left side mountains
    drawMountain(-1.06f, -0.1f, 0.28f, 0.45f);
    drawMountain(-1.06f, -0.1f, 0.18f, 0.30f);

    // ROAD
    glBegin(GL_QUADS);
    glColor3f(0.12f,0.12f,0.15f);
    glVertex2f(-0.8, -1);
    glVertex2f( 0.8, -1);
    glVertex2f( 0.8, 0.5);
    glVertex2f(-0.8,  0.5);
    glEnd();

    // Road lines
    glBegin(GL_LINES);
    glColor3f(0.7f,0.7f,0.7f);
    glVertex2f(-0.6,-1); glVertex2f(-0.6,0.5);
    glVertex2f(0.6,-1);  glVertex2f(0.6,0.5);
    glVertex2f(0.0,-1);  glVertex2f(0.0,0.5);
    glEnd();

    // Rocks
    drawRock(0.85,-0.6);
    drawRock(0.9,-0.8);
    drawRock(-0.95,-0.7);
    drawRock(-0.9,-0.9);


    glFlush();
}

void update(int value){
    Horijontal+=speed;
    if(Horijontal>1.5){
        Horijontal=-1.5;
    }
    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

int main(int argc , char **argv){
    glutInit(&argc , argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("Desert Night Scene");

    glClearColor(0,0,0,1);
    glutTimerFunc(16,update,0);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
