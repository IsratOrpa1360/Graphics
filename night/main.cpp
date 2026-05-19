#include <windows.h>
#include <GL/freeglut.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#define MAX_STARS 55
#define PI 3.14159265f
#define MAX_SNOW 120

float snowX[MAX_SNOW];
float snowY[MAX_SNOW];
float snowSpeed[MAX_SNOW];
float cloudAnim = 0.0f;
float lampAnim  = 0.0f;
float treeAnim = 0.0f;

//stars
float starX[MAX_STARS], starY[MAX_STARS], starBright[MAX_STARS];

//what components i need
void circle(float cx, float cy, float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i=0;i<=50;i++){
        float a = 2*PI*i/50;
        glVertex2f(cx + r*cosf(a), cy + r*sinf(a));
    }
    glEnd();
}

void drawText(float x, float y, const char* s){
    glRasterPos2f(x,y);
    while(*s){
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *s++);
    }
}

void initSnow(){
    for(int i=0;i<MAX_SNOW;i++){
        snowX[i] = -1.0f + (float)rand()/RAND_MAX*2.0f;
        snowY[i] = -1.0f + (float)rand()/RAND_MAX*2.0f;
        snowSpeed[i] = 0.002f + (float)rand()/RAND_MAX*0.004f;
    }
}
void drawSnow(){
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    glColor3f(1.0f,1.0f,1.0f);

    for(int i=0;i<MAX_SNOW;i++){
        glVertex2f(snowX[i], snowY[i]);
    }

    glEnd();
}

//scene element
void drawMountain(float x, float y, float w, float h){
    glBegin(GL_TRIANGLES);
    glColor3f(0.14f,0.15f,0.21f);
    glVertex2f(x,y);
    glVertex2f(x+w,y);
    glVertex2f(x+w/2,y+h);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.07f,0.08f,0.12f);
    glVertex2f(x+w/2,y+h);
    glVertex2f(x,y);
    glVertex2f(x+w*0.37f,y);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.78f,0.80f,0.88f);
    glVertex2f(x+w*0.34f,y+h*0.64f);
    glVertex2f(x+w*0.66f,y+h*0.64f);
    glVertex2f(x+w/2,y+h);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.52f,0.55f,0.65f);
    glVertex2f(x+w/2,y+h);
    glVertex2f(x+w*0.34f,y+h*0.64f);
    glVertex2f(x+w*0.46f,y+h*0.64f);
    glEnd();
}

void drawTree(float x, float y, float s){
    glColor3f(0.32f,0.20f,0.09f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.016f*s,y);
    glVertex2f(x+0.016f*s,y);
    glVertex2f(x+0.016f*s,y+0.07f*s);
    glVertex2f(x-0.016f*s,y+0.07f*s);
    glEnd();
    float gr[3][3] = {{0.0f,0.20f,0.05f},{0.0f,0.27f,0.07f},{0.0f,0.33f,0.10f}};
    float base[3] = {0.065f, 0.125f, 0.180f};
    float top[3] = {0.190f, 0.248f, 0.298f};
    float hw[3] ={0.078f, 0.062f, 0.043f};
    for(int i=0;i<3;i++){
        glColor3f(gr[i][0],gr[i][1],gr[i][2]);
        glBegin(GL_TRIANGLES);
        glVertex2f(x-hw[i]*s, y+base[i]*s);
        glVertex2f(x+hw[i]*s, y+base[i]*s);
        glVertex2f(x,y+top[i]*s);
        glEnd();
    }
}

void drawLampPost(float x, float y, int mir){
    float m;
    if(mir)
        m = -1.0f;
    else
        m = 1.0f;

    glColor3f(0.55f,0.55f,0.62f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.009f,y);
    glVertex2f(x+0.009f,y);
    glVertex2f(x+0.009f,y+0.30f);
    glVertex2f(x-0.009f,y+0.30f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x,y+0.28f);
    glVertex2f(x+m*0.055f,y+0.28f);
    glVertex2f(x+m*0.055f,y+0.30f);
    glVertex2f(x,y+0.30f);
    glEnd();

    glColor3f(0.70f,0.65f,0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x+m*0.035f,y+0.27f);
    glVertex2f(x+m*0.075f,y+0.27f);
    glVertex2f(x+m*0.075f,y+0.305f);
    glVertex2f(x+m*0.035f,y+0.305f);
    glEnd();

    glColor3f(1.0f,0.95f,0.50f);
    circle(x+m*0.055f, y+0.287f, 0.016f);
    glColor3f(0.50f,0.45f,0.05f);

    glBegin(GL_TRIANGLES);
    glVertex2f(x+m*0.035f,y+0.27f);
    glVertex2f(x+m*0.075f,y+0.27f);
    glVertex2f(x+m*0.055f,y+0.21f);
    glEnd();
}
//game
void initGame(){

    cloudAnim=lampAnim=0.0f;

}

//display
void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    //sky
    glBegin(GL_QUADS);
    glColor3f(0.01f,0.01f,0.06f);
    glVertex2f(-1,0.42f);
    glColor3f(0.01f,0.01f,0.06f);
    glVertex2f( 1,0.42f);
    glColor3f(0.04f,0.04f,0.13f);
    glVertex2f( 1,1.0f);
    glColor3f(0.04f,0.04f,0.13f);
    glVertex2f(-1,1.0f);
    glEnd();

    //star
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    for(int i=0;i<MAX_STARS;i++){
        float b = starBright[i]*(0.65f+0.35f*sinf(cloudAnim*3.2f+i*0.73f));
        glColor3f(b,b,b*0.88f);
        glVertex2f(starX[i],starY[i]);
    }
    glEnd();
    glPointSize(1.0f);

    //moon
    glColor3f(0.94f,0.94f,0.99f);
    circle(0.70f,0.71f,0.090f);
    glColor3f(0.03f,0.03f,0.12f);
    circle(0.745f,0.725f,0.072f);

    //cloud
    glPushMatrix();
    glTranslatef(cloudAnim,0,0);
    glColor3f(0.13f,0.15f,0.25f);
    circle(-0.75f,0.67f,0.10f);
    circle(-0.65f,0.68f,0.085f);
    circle(-0.84f,0.66f,0.080f);
    circle(-0.25f,0.70f,0.09f);
    circle(-0.16f,0.71f,0.080f);
    circle(-0.33f,0.69f,0.074f);
    circle( 0.33f,0.65f,0.08f);
    circle( 0.42f,0.66f,0.070f);
    circle(0.25f, 0.64f, 0.075f);
    glPopMatrix();

    //side ground

    glColor3f(1.0f, 1.0f, 1.0f);

    // LEFT side
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -1.0f);
    glVertex2f(-0.8f, -1.0f);
    glVertex2f(-0.8f, 0.42f);
    glVertex2f(-1.0f, 0.42f);
    glEnd();

    // RIGHT side
    glBegin(GL_QUADS);
    glVertex2f(0.8f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(1.0f, 0.42f);
    glVertex2f(0.8f, 0.42f);
    glEnd();

    //mountain (scrolling bottom to top at half speed)
    //mountain fixed (only ground area)
float mxs[4] = { 0.74f,  0.88f, -1.10f, -0.98f};
float mys[4] = { 0.04f,  0.04f,  0.04f,  0.02f};
float mws[4] = { 0.36f,  0.23f,  0.40f,  0.26f};
float mhs[4] = { 0.44f,  0.31f,  0.46f,  0.34f};

/* ✅ DEFINE ONLY ONCE */
float GROUND_TOP = 0.42f;
float GROUND_BOTTOM = -1.0f;
float GROUND_HEIGHT = GROUND_TOP - GROUND_BOTTOM;

for(int i=0;i<4;i++){

    float my = mys[i] + treeAnim * 0.5f;

    while(my > GROUND_TOP)
        my -= GROUND_HEIGHT;

    drawMountain(mxs[i], my, mws[i], mhs[i]);
    drawMountain(mxs[i], my - GROUND_HEIGHT, mws[i], mhs[i]);
}
   float txL[4] = {-0.90f,-0.87f,-0.91f,-0.88f};
float tyL[4] = {-0.60f,-0.22f, 0.08f,-0.82f};
float tsL[4] = { 1.00f, 1.10f, 0.92f, 0.85f};

float txR[4] = { 0.86f, 0.88f, 0.85f, 0.87f};
float tyR[4] = {-0.50f,-0.14f, 0.12f,-0.74f};
float tsR[4] = { 1.00f, 1.15f, 0.95f, 0.82f};

/* ---- FIX START ---- */


for(int i=0;i<4;i++){

    float yL = tyL[i] + treeAnim;

    while(yL > GROUND_TOP)
        yL -= GROUND_HEIGHT;

    drawTree(txL[i], yL, tsL[i]);

    float yR = tyR[i] + treeAnim;

    while(yR > GROUND_TOP)
        yR -= GROUND_HEIGHT;

    drawTree(txR[i], yR, tsR[i]);
}

    //lamppost
    float fixedLampY[4] = {-0.85f, -0.38f, 0.09f, 0.42f};
    for(int i=0;i<4;i++){
        drawLampPost(-0.79f, fixedLampY[i], 0);
        drawLampPost( 0.79f, fixedLampY[i], 1);
    }

    //road surface
    glColor3f(0.11f,0.12f,0.15f);
    glBegin(GL_QUADS);
    glVertex2f(-0.8f,-1);
    glVertex2f(0.8f,-1);
    glVertex2f(0.8f,0.42f);
    glVertex2f(-0.8f,0.42f);
    glEnd();

    //center road yellow line
    glColor3f(0.86f,0.75f,0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.024f,-1);
    glVertex2f(-0.007f,-1);
    glVertex2f(-0.007f,0.42f);
    glVertex2f(-0.024f,0.42f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f( 0.007f,-1);
    glVertex2f( 0.024f,-1);
    glVertex2f( 0.024f,0.42f);
    glVertex2f( 0.007f,0.42f);
    glEnd();


    //road edge
    glLineWidth(2.5f);
    glColor3f(0.82f,0.82f,0.86f);
    glBegin(GL_LINES);
    glVertex2f(-0.79f,-1);
    glVertex2f(-0.79f,0.42f);
    glVertex2f( 0.79f,-1);
    glVertex2f( 0.79f,0.42f);
    glEnd();
    glLineWidth(1.0f);


    drawSnow();

    glutSwapBuffers();
}


void update(int v){

    // Cloud animation
    cloudAnim += 0.003f;
    if(cloudAnim > 2.0f) cloudAnim = -2.0f;

    treeAnim += 0.01f;

    if(treeAnim > 1.5f)
    treeAnim = 0.0f;

    // Snow animation
    for(int i=0;i<MAX_SNOW;i++){
        snowY[i] -= snowSpeed[i];

        if(snowY[i] < -1.0f){
            snowY[i] = 1.0f;
            snowX[i] = -1.0f + (float)rand()/RAND_MAX*2.0f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}
void initStars(){
    srand((unsigned)time(NULL));
    for(int i=0;i<MAX_STARS;i++){
        starX[i] = -1.0f +(float)rand()/RAND_MAX*2.0f;
        starY[i] =  0.45f +(float)rand()/RAND_MAX*0.45f;
        starBright[i]= 0.45f +(float)rand()/RAND_MAX*0.55f;
    }
}

int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(600,700);
    glutInitWindowPosition(150,50);
    glutCreateWindow(" Snow Night Game Escape ");
    glClearColor(0.01f,0.01f,0.05f,1.0f);

    initStars();
    initSnow();

    glutDisplayFunc(display);
    glutTimerFunc(16,update,0);
    glutMainLoop();
    return 0;
}
