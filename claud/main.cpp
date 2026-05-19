#include <windows.h>
#include <GL/freeglut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENEMIES 5
#define MAX_STARS   55
#define PI 3.14159265f

/* ---- Game State ---- */
int   score     = 0;
int   lives     = 3;
int   gameOver  = 0;
int   crashTimer = 0;
float crashX = 0, crashY = 0;

/* ---- Player ---- */
float px = -0.35f, py = -0.70f;

/* ---- Animation counters ---- */
float roadAnim  = 0.0f;
float cloudAnim = 0.0f;
float lampAnim  = 0.0f;

/* ---- Stars ---- */
float starX[MAX_STARS], starY[MAX_STARS], starBright[MAX_STARS];

/* ---- Enemy cars ---- */
typedef struct { float x,y,speed,r,g,b; int active; } EnemyCar;
EnemyCar enemies[MAX_ENEMIES];

int spawnClock = 0, spawnDelay = 90;

/* ========================================================
   UTILITIES
   ======================================================== */
void circle(float cx, float cy, float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i=0;i<=50;i++){
        float a = 2*PI*i/50;
        glVertex2f(cx + r*cosf(a), cy + r*sinf(a));
    }
    glEnd();
}

void drawStr(float x, float y, void* font, const char* s){
    glRasterPos2f(x,y);
    while(*s) glutBitmapCharacter(font,*s++);
}

/* ========================================================
   SCENE ELEMENTS
   ======================================================== */
void drawMountain(float x, float y, float w, float h){
    /* main body */
    glBegin(GL_TRIANGLES);
    glColor3f(0.14f,0.15f,0.21f);
    glVertex2f(x,y); glVertex2f(x+w,y); glVertex2f(x+w/2,y+h);
    glEnd();
    /* dark left face */
    glBegin(GL_TRIANGLES);
    glColor3f(0.07f,0.08f,0.12f);
    glVertex2f(x+w/2,y+h); glVertex2f(x,y); glVertex2f(x+w*0.37f,y);
    glEnd();
    /* snow cap */
    glBegin(GL_TRIANGLES);
    glColor3f(0.78f,0.80f,0.88f);
    glVertex2f(x+w*0.34f,y+h*0.64f); glVertex2f(x+w*0.66f,y+h*0.64f); glVertex2f(x+w/2,y+h);
    glEnd();
    /* snow shadow */
    glBegin(GL_TRIANGLES);
    glColor3f(0.52f,0.55f,0.65f);
    glVertex2f(x+w/2,y+h); glVertex2f(x+w*0.34f,y+h*0.64f); glVertex2f(x+w*0.46f,y+h*0.64f);
    glEnd();
}

void drawTree(float x, float y, float s){
    /* trunk */
    glColor3f(0.32f,0.20f,0.09f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.016f*s,y);          glVertex2f(x+0.016f*s,y);
    glVertex2f(x+0.016f*s,y+0.07f*s);  glVertex2f(x-0.016f*s,y+0.07f*s);
    glEnd();
    /* 3 foliage layers */
    float gr[3][3] = {{0.0f,0.20f,0.05f},{0.0f,0.27f,0.07f},{0.0f,0.33f,0.10f}};
    float base[3]  = {0.065f, 0.125f, 0.180f};
    float top[3]   = {0.190f, 0.248f, 0.298f};
    float hw[3]    = {0.078f, 0.062f, 0.043f};
    for(int i=0;i<3;i++){
        glColor3f(gr[i][0],gr[i][1],gr[i][2]);
        glBegin(GL_TRIANGLES);
        glVertex2f(x-hw[i]*s, y+base[i]*s);
        glVertex2f(x+hw[i]*s, y+base[i]*s);
        glVertex2f(x,          y+top[i]*s);
        glEnd();
    }
}

void drawLampPost(float x, float y, int mir){
    float m = mir ? -1.0f : 1.0f;
    /* pole */
    glColor3f(0.55f,0.55f,0.62f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.009f,y);      glVertex2f(x+0.009f,y);
    glVertex2f(x+0.009f,y+0.30f);glVertex2f(x-0.009f,y+0.30f);
    glEnd();
    /* horizontal arm */
    glBegin(GL_QUADS);
    glVertex2f(x,          y+0.28f); glVertex2f(x+m*0.055f,y+0.28f);
    glVertex2f(x+m*0.055f,y+0.30f); glVertex2f(x,          y+0.30f);
    glEnd();
    /* lamp head */
    glColor3f(0.70f,0.65f,0.10f);
    glBegin(GL_QUADS);
    glVertex2f(x+m*0.035f,y+0.27f); glVertex2f(x+m*0.075f,y+0.27f);
    glVertex2f(x+m*0.075f,y+0.305f);glVertex2f(x+m*0.035f,y+0.305f);
    glEnd();
    /* glow circle */
    glColor3f(1.0f,0.95f,0.50f);
    circle(x+m*0.055f, y+0.287f, 0.016f);
    /* light cone */
    glColor3f(0.50f,0.45f,0.05f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x+m*0.035f,y+0.27f);
    glVertex2f(x+m*0.075f,y+0.27f);
    glVertex2f(x+m*0.055f,y+0.21f);
    glEnd();
}

/* ========================================================
   CARS
   ======================================================== */
void drawPlayerCar(float x, float y){
    /* body */
    glColor3f(0.10f,0.35f,0.85f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.065f,y);     glVertex2f(x+0.065f,y);
    glVertex2f(x+0.060f,y+0.14f);glVertex2f(x-0.060f,y+0.14f);
    glEnd();
    /* cabin */
    glColor3f(0.07f,0.27f,0.70f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.045f,y+0.085f);glVertex2f(x+0.045f,y+0.085f);
    glVertex2f(x+0.040f,y+0.185f);glVertex2f(x-0.040f,y+0.185f);
    glEnd();
    /* front windshield */
    glColor3f(0.50f,0.78f,0.95f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.034f,y+0.125f);glVertex2f(x+0.034f,y+0.125f);
    glVertex2f(x+0.030f,y+0.180f);glVertex2f(x-0.030f,y+0.180f);
    glEnd();
    /* rear windshield */
    glColor3f(0.40f,0.65f,0.85f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.034f,y+0.085f);glVertex2f(x+0.034f,y+0.085f);
    glVertex2f(x+0.038f,y+0.108f);glVertex2f(x-0.038f,y+0.108f);
    glEnd();
    /* wheels */
    glColor3f(0.08f,0.08f,0.10f);
    circle(x-0.052f,y+0.022f,0.023f); circle(x+0.052f,y+0.022f,0.023f);
    circle(x-0.052f,y+0.118f,0.023f); circle(x+0.052f,y+0.118f,0.023f);
    glColor3f(0.72f,0.72f,0.78f);
    circle(x-0.052f,y+0.022f,0.011f); circle(x+0.052f,y+0.022f,0.011f);
    circle(x-0.052f,y+0.118f,0.011f); circle(x+0.052f,y+0.118f,0.011f);
    /* headlights (front = top, car goes up) */
    glColor3f(1.0f,1.0f,0.55f);
    circle(x-0.038f,y+0.148f,0.014f); circle(x+0.038f,y+0.148f,0.014f);
    /* beams */
    glColor3f(0.90f,0.85f,0.25f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x-0.052f,y+0.148f);glVertex2f(x-0.024f,y+0.148f);glVertex2f(x-0.038f,y+0.215f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x+0.024f,y+0.148f);glVertex2f(x+0.052f,y+0.148f);glVertex2f(x+0.038f,y+0.215f);
    glEnd();
    /* tail lights */
    glColor3f(0.88f,0.05f,0.05f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.060f,y);glVertex2f(x-0.032f,y);glVertex2f(x-0.032f,y+0.020f);glVertex2f(x-0.060f,y+0.020f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x+0.032f,y);glVertex2f(x+0.060f,y);glVertex2f(x+0.060f,y+0.020f);glVertex2f(x+0.032f,y+0.020f);
    glEnd();
}

void drawEnemyCar(float x, float y, float r, float g, float b){
    /* body */
    glColor3f(r,g,b);
    glBegin(GL_QUADS);
    glVertex2f(x-0.060f,y);      glVertex2f(x+0.060f,y);
    glVertex2f(x+0.055f,y+0.135f);glVertex2f(x-0.055f,y+0.135f);
    glEnd();
    /* cabin */
    glColor3f(r*0.72f,g*0.72f,b*0.72f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.040f,y+0.022f);glVertex2f(x+0.040f,y+0.022f);
    glVertex2f(x+0.036f,y+0.100f);glVertex2f(x-0.036f,y+0.100f);
    glEnd();
    /* windshield (bottom = front since car goes down) */
    glColor3f(0.45f,0.72f,0.92f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.030f,y+0.025f);glVertex2f(x+0.030f,y+0.025f);
    glVertex2f(x+0.034f,y+0.095f);glVertex2f(x-0.034f,y+0.095f);
    glEnd();
    /* wheels */
    glColor3f(0.08f,0.08f,0.10f);
    circle(x-0.048f,y+0.020f,0.022f); circle(x+0.048f,y+0.020f,0.022f);
    circle(x-0.048f,y+0.113f,0.022f); circle(x+0.048f,y+0.113f,0.022f);
    glColor3f(0.70f,0.70f,0.76f);
    circle(x-0.048f,y+0.020f,0.010f); circle(x+0.048f,y+0.020f,0.010f);
    circle(x-0.048f,y+0.113f,0.010f); circle(x+0.048f,y+0.113f,0.010f);
    /* headlights at bottom */
    glColor3f(1.0f,1.0f,0.50f);
    circle(x-0.034f,y+0.015f,0.013f); circle(x+0.034f,y+0.015f,0.013f);
    /* tail lights (red) at top */
    glColor3f(0.88f,0.08f,0.08f);
    glBegin(GL_QUADS);
    glVertex2f(x-0.055f,y+0.115f);glVertex2f(x-0.030f,y+0.115f);glVertex2f(x-0.030f,y+0.135f);glVertex2f(x-0.055f,y+0.135f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x+0.030f,y+0.115f);glVertex2f(x+0.055f,y+0.115f);glVertex2f(x+0.055f,y+0.135f);glVertex2f(x+0.030f,y+0.135f);
    glEnd();
}

void drawExplosion(float x, float y, int t){
    float p   = (float)t / 32.0f;
    float rad = 0.04f + p * 0.18f;
    glColor3f(1.0f, 0.40f*(1-p), 0.0f); circle(x,y,rad);
    glColor3f(1.0f, 0.75f,       0.0f); circle(x,y,rad*0.65f);
    glColor3f(1.0f, 1.00f,       0.8f); circle(x,y,rad*0.30f);
    for(int i=0;i<8;i++){
        float a = 2*PI*i/8;
        glColor3f(1.0f,0.5f*(1-p),0.0f);
        glBegin(GL_LINES);
        glVertex2f(x,y);
        glVertex2f(x+rad*1.6f*cosf(a), y+rad*1.6f*sinf(a));
        glEnd();
    }
}

/* ========================================================
   GAME LOGIC
   ======================================================== */
void initGame(){
    score=0; lives=3; gameOver=0; crashTimer=0;
    px=-0.35f; py=-0.70f;
    roadAnim=cloudAnim=lampAnim=0.0f;
    spawnClock=0; spawnDelay=90;
    for(int i=0;i<MAX_ENEMIES;i++) enemies[i].active=0;
}

void spawnEnemy(){
    for(int i=0;i<MAX_ENEMIES;i++){
        if(!enemies[i].active){
            /* two sub-lanes on the RIGHT side of road */
            float lanes[2] = {0.18f, 0.48f};
            enemies[i].x = lanes[rand()%2];
            enemies[i].y = 0.50f + (float)rand()/RAND_MAX*0.15f;
            enemies[i].speed = 0.010f + (float)rand()/RAND_MAX*0.007f;
            float palette[5][3] = {
                {0.85f,0.10f,0.10f},
                {0.10f,0.75f,0.10f},
                {0.85f,0.52f,0.00f},
                {0.72f,0.72f,0.72f},
                {0.55f,0.05f,0.55f}
            };
            int c = rand()%5;
            enemies[i].r = palette[c][0];
            enemies[i].g = palette[c][1];
            enemies[i].b = palette[c][2];
            enemies[i].active = 1;
            return;
        }
    }
}

void checkCollisions(){
    float pcx = px, pcy = py + 0.09f;
    for(int i=0;i<MAX_ENEMIES;i++){
        if(!enemies[i].active) continue;
        float ecx = enemies[i].x, ecy = enemies[i].y + 0.067f;
        if(fabsf(pcx-ecx)<0.11f && fabsf(pcy-ecy)<0.135f){
            crashX = (pcx+ecx)*0.5f;
            crashY = (pcy+ecy)*0.5f;
            crashTimer = 32;
            enemies[i].active = 0;
            score++;
            lives--;
            if(lives<=0) gameOver=1;
            return;
        }
    }
}

/* ========================================================
   DISPLAY
   ======================================================== */
void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    /* --- SKY gradient --- */
    glBegin(GL_QUADS);
    glColor3f(0.01f,0.01f,0.06f); glVertex2f(-1,0.42f);
    glColor3f(0.01f,0.01f,0.06f); glVertex2f( 1,0.42f);
    glColor3f(0.04f,0.04f,0.13f); glVertex2f( 1,1.0f);
    glColor3f(0.04f,0.04f,0.13f); glVertex2f(-1,1.0f);
    glEnd();

    /* --- Stars --- */
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    for(int i=0;i<MAX_STARS;i++){
        float b = starBright[i]*(0.65f+0.35f*sinf(cloudAnim*3.2f+i*0.73f));
        glColor3f(b,b,b*0.88f);
        glVertex2f(starX[i],starY[i]);
    }
    glEnd();
    glPointSize(1.0f);

    /* --- Moon (crescent) --- */
    glColor3f(0.94f,0.94f,0.99f); circle(0.70f,0.71f,0.090f);
    glColor3f(0.03f,0.03f,0.12f); circle(0.745f,0.725f,0.072f);

    /* --- Clouds --- */
    glPushMatrix();
    glTranslatef(cloudAnim,0,0);
    glColor3f(0.13f,0.15f,0.25f);
    circle(-0.75f,0.67f,0.10f); circle(-0.65f,0.68f,0.085f); circle(-0.84f,0.66f,0.080f);
    circle(-0.25f,0.70f,0.09f); circle(-0.16f,0.71f,0.080f); circle(-0.33f,0.69f,0.074f);
    circle( 0.33f,0.65f,0.08f); circle( 0.42f,0.66f,0.070f);
    glPopMatrix();

    /* --- Side ground --- */
    glColor3f(0.04f,0.06f,0.09f);
    glBegin(GL_QUADS);
    glVertex2f(-1,-1);glVertex2f(-0.8f,-1);glVertex2f(-0.8f,0.42f);glVertex2f(-1,0.42f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(0.8f,-1);glVertex2f(1,-1);glVertex2f(1,0.42f);glVertex2f(0.8f,0.42f);
    glEnd();

    /* --- Mountains --- */
    drawMountain( 0.74f,0.04f,0.36f,0.44f);
    drawMountain( 0.88f,0.04f,0.23f,0.31f);
    drawMountain(-1.10f,0.04f,0.40f,0.46f);
    drawMountain(-0.98f,0.02f,0.26f,0.34f);

    /* --- Trees --- */
    drawTree(-0.90f,-0.60f,1.00f); drawTree(-0.87f,-0.22f,1.10f);
    drawTree(-0.91f, 0.08f,0.92f); drawTree(-0.88f,-0.82f,0.85f);
    drawTree( 0.86f,-0.50f,1.00f); drawTree( 0.88f,-0.14f,1.15f);
    drawTree( 0.85f, 0.12f,0.95f); drawTree( 0.87f,-0.74f,0.82f);

    /* --- Lamp posts (scrolling) --- */
    float lb = fmodf(lampAnim,0.5f);
    for(int i=0;i<5;i++){
        float ly = -1.0f + lb + i*0.5f;
        if(ly>-1.05f && ly<0.5f){
            drawLampPost(-0.79f,ly,0);
            drawLampPost( 0.79f,ly,1);
        }
    }

    /* --- Road surface --- */
    glColor3f(0.11f,0.12f,0.15f);
    glBegin(GL_QUADS);
    glVertex2f(-0.8f,-1);glVertex2f(0.8f,-1);glVertex2f(0.8f,0.42f);glVertex2f(-0.8f,0.42f);
    glEnd();

    /* --- Center divider (double yellow) --- */
    glColor3f(0.86f,0.75f,0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-0.024f,-1);glVertex2f(-0.007f,-1);glVertex2f(-0.007f,0.42f);glVertex2f(-0.024f,0.42f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f( 0.007f,-1);glVertex2f( 0.024f,-1);glVertex2f( 0.024f,0.42f);glVertex2f( 0.007f,0.42f);
    glEnd();

    /* --- Lane dashes LEFT (go up with road) --- */
    float d1 = fmodf(roadAnim,0.18f);
    for(float ry=-1.0f+d1; ry<0.5f; ry+=0.18f){
        glColor3f(0.72f,0.72f,0.76f);
        glBegin(GL_QUADS);
        glVertex2f(-0.42f,ry);glVertex2f(-0.40f,ry);
        glVertex2f(-0.40f,ry+0.10f);glVertex2f(-0.42f,ry+0.10f);
        glEnd();
    }

    /* --- Lane dashes RIGHT (go down = oncoming) --- */
    float d2 = fmodf(0.18f-roadAnim,0.18f);
    if(d2<0) d2+=0.18f;
    for(float ry=-1.0f+d2; ry<0.5f; ry+=0.18f){
        glColor3f(0.72f,0.72f,0.76f);
        glBegin(GL_QUADS);
        glVertex2f(0.40f,ry);glVertex2f(0.42f,ry);
        glVertex2f(0.42f,ry+0.10f);glVertex2f(0.40f,ry+0.10f);
        glEnd();
    }

    /* --- Road edges --- */
    glLineWidth(2.5f);
    glColor3f(0.82f,0.82f,0.86f);
    glBegin(GL_LINES);
    glVertex2f(-0.79f,-1);glVertex2f(-0.79f,0.42f);
    glVertex2f( 0.79f,-1);glVertex2f( 0.79f,0.42f);
    glEnd();
    glLineWidth(1.0f);

    /* --- Enemy cars --- */
    for(int i=0;i<MAX_ENEMIES;i++)
        if(enemies[i].active)
            drawEnemyCar(enemies[i].x,enemies[i].y,enemies[i].r,enemies[i].g,enemies[i].b);

    /* --- Player car --- */
    if(!gameOver) drawPlayerCar(px,py);

    /* --- Crash explosion --- */
    if(crashTimer>0) drawExplosion(crashX,crashY,32-crashTimer);

    /* ======= HUD bar ======= */
    glColor3f(0.02f,0.02f,0.05f);
    glBegin(GL_QUADS);
    glVertex2f(-1,0.85f);glVertex2f(1,0.85f);glVertex2f(1,1.0f);glVertex2f(-1,1.0f);
    glEnd();
    glColor3f(0.35f,0.35f,0.45f);
    glBegin(GL_LINES);
    glVertex2f(-1,0.85f);glVertex2f(1,0.85f);
    glEnd();

    /* Lives */
    glColor3f(0.15f,0.88f,0.25f);
    char lstr[32]; sprintf(lstr,"LIVES: %d",lives);
    drawStr(-0.96f,0.895f,GLUT_BITMAP_HELVETICA_18,lstr);

    /* Score (top-right) */
    char sstr[32]; sprintf(sstr,"CRASHES: %d",score);
    glColor3f(1.0f,0.90f,0.0f);
    drawStr(0.46f,0.895f,GLUT_BITMAP_HELVETICA_18,sstr);

    /* Title hint */
    glColor3f(0.50f,0.50f,0.62f);
    drawStr(-0.28f,0.895f,GLUT_BITMAP_HELVETICA_12,"NIGHT ESCAPE  |  ARROW KEYS");

    /* ======= Game Over overlay ======= */
    if(gameOver){
        glColor3f(0.0f,0.0f,0.0f);
        glBegin(GL_QUADS);
        glVertex2f(-0.62f,-0.22f);glVertex2f(0.62f,-0.22f);
        glVertex2f(0.62f, 0.33f); glVertex2f(-0.62f,0.33f);
        glEnd();

        glColor3f(0.95f,0.12f,0.12f);
        drawStr(-0.30f,0.18f,GLUT_BITMAP_TIMES_ROMAN_24,"GAME OVER!");

        char fs[40]; sprintf(fs,"Total Crashes: %d",score);
        glColor3f(1.0f,0.85f,0.0f);
        drawStr(-0.25f,0.07f,GLUT_BITMAP_HELVETICA_18,fs);

        glColor3f(0.50f,0.95f,0.50f);
        drawStr(-0.25f,-0.04f,GLUT_BITMAP_HELVETICA_18,"Press R to Restart");

        glColor3f(0.50f,0.50f,0.65f);
        drawStr(-0.22f,-0.14f,GLUT_BITMAP_HELVETICA_18,"Press ESC to Quit");
    }

    glutSwapBuffers();
}

/* ========================================================
   INPUT
   ======================================================== */
void keyboard(unsigned char key,int x,int y){
    (void)x;(void)y;
    if(key==27) exit(0);
    if((key=='r'||key=='R')&&gameOver) initGame();
}

void specialKey(int key,int x,int y){
    (void)x;(void)y;
    if(gameOver||crashTimer>0) return;
    float s=0.05f;
    if(key==GLUT_KEY_LEFT) { px-=s; if(px<-0.73f) px=-0.73f; }
    if(key==GLUT_KEY_RIGHT){ px+=s; if(px> 0.73f) px= 0.73f; }
    if(key==GLUT_KEY_UP)   { py+=s; if(py> 0.32f) py= 0.32f; }
    if(key==GLUT_KEY_DOWN) { py-=s; if(py<-0.84f) py=-0.84f; }
}

/* ========================================================
   UPDATE LOOP
   ======================================================== */
void update(int v){
    (void)v;
    if(!gameOver){
        roadAnim  += 0.018f; if(roadAnim >10.0f) roadAnim -=10.0f;
        cloudAnim += 0.003f; if(cloudAnim> 2.6f) cloudAnim-= 2.6f;
        lampAnim  += 0.018f; if(lampAnim >10.0f) lampAnim -=10.0f;

        /* spawn enemies */
        spawnClock++;
        if(spawnClock>=spawnDelay){
            spawnEnemy();
            spawnClock=0;
            if(spawnDelay>42) spawnDelay--;   /* increase difficulty */
        }

        /* move enemies */
        for(int i=0;i<MAX_ENEMIES;i++){
            if(enemies[i].active){
                enemies[i].y -= enemies[i].speed;
                if(enemies[i].y < -1.3f) enemies[i].active=0;
            }
        }

        /* crash timer */
        if(crashTimer>0){
            crashTimer--;
            if(crashTimer==0 && !gameOver){ px=-0.35f; py=-0.70f; }
        } else {
            checkCollisions();
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

/* ========================================================
   MAIN
   ======================================================== */
void initStars(){
    srand((unsigned)time(NULL));
    for(int i=0;i<MAX_STARS;i++){
        starX[i]     = -1.0f + (float)rand()/RAND_MAX*2.0f;
        starY[i]     =  0.45f + (float)rand()/RAND_MAX*0.45f;
        starBright[i]=  0.45f + (float)rand()/RAND_MAX*0.55f;
    }
}

int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(600,700);
    glutInitWindowPosition(150,50);
    glutCreateWindow("Night Escape - Avoid Oncoming Cars!");
    glClearColor(0.01f,0.01f,0.05f,1.0f);

    initStars();
    initGame();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKey);
    glutTimerFunc(16,update,0);
    glutMainLoop();
    return 0;
}
