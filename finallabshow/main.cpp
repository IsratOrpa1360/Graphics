#include<windows.h>
#include<GL/freeglut.h>
#include<math.h>
#include<stdlib.h>
#include<stdio.h>
#include<time.h>

#define MAX_STARS 55
#define MAX_SNOW 120
#define PI 3.14159265f

float Angle = 0.0f;
float Angle_tree = 0.0f;
float Angle_rock = 0.5f;
float speed_cloud = 0.005f;
float speed_Tree = 0.015f;
float speed_rock = 0.005f;
float car = 0.0f;
float enemy_y = 0.01f;
float enemy_x = 0.0f;
float score = 0;
float sunY = 1.5f;
float moonY = -1.5f;
float speed_sun_moon = 0.005f;
float enemy_speed = 0.009f;

int isGameOver = 0;
int gameStarted = 0;

// সিন টাইপের জন্য ভেরিয়েবল
int sceneType = 0;          // 0 = Green Field, 1 = Desert, 2 = City, 3 = Village, 4 = Snow Night
float sceneTimer = 0.0f;
float desertTimer = 15.0f;

// সিটি ও ভিলেজ সিনের জন্য ভেরিয়েবল
float cloudX = -0.2f;
float sideMove = 0.0f;

// স্নো নাইট সিনের জন্য ভেরিয়েবল
float snowX[MAX_SNOW];
float snowY[MAX_SNOW];
float snowSpeed[MAX_SNOW];
float cloudAnim = 0.0f;
float starX[MAX_STARS], starY[MAX_STARS], starBright[MAX_STARS];

void circle(float cx, float cy, float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++){
        float angle = 2 * 3.1416f * i / 100;
        float x = r * cos(angle);
        float y = r * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void halfCircle(float cx, float cy, float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 50; i++){
        float angle = 3.1416f * i / 50;
        float x = r * cos(angle);
        float y = r * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// ==================== ডেজার্ট সিন (Rock + Cactus) ====================
void drawRock(float x, float y){
    glBegin(GL_POLYGON);
    glColor3f(0.5f,0.5f,0.5f);
    glVertex2f(x, y);
    glVertex2f(x+0.08, y+0.02);
    glVertex2f(x+0.06, y+0.08);
    glVertex2f(x-0.02, y+0.06);
    glVertex2f(x-0.04, y+0.02);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.3f,0.3f,0.3f);
    glVertex2f(x, y);
    glVertex2f(x+0.04, y+0.01);
    glVertex2f(x+0.02, y+0.04);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.7f,0.7f,0.7f);
    glVertex2f(x+0.02, y+0.05);
    glVertex2f(x+0.06, y+0.07);
    glVertex2f(x+0.04, y+0.03);
    glEnd();
}

void drawCactus(float x, float y){
    glBegin(GL_QUADS);
    glColor3f(0.0f,0.6f,0.25f);
    glVertex2f(x, y);
    glVertex2f(x+0.05, y);
    glVertex2f(x+0.05, y+0.25);
    glVertex2f(x, y+0.25);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f,0.4f,0.15f);
    glVertex2f(x+0.025, y);
    glVertex2f(x+0.05, y);
    glVertex2f(x+0.05, y+0.25);
    glVertex2f(x+0.025, y+0.25);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f,0.6f,0.25f);
    glVertex2f(x-0.03, y+0.12);
    glVertex2f(x, y+0.12);
    glVertex2f(x, y+0.17);
    glVertex2f(x-0.03, y+0.17);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f,0.6f,0.25f);
    glVertex2f(x+0.05, y+0.15);
    glVertex2f(x+0.08, y+0.15);
    glVertex2f(x+0.08, y+0.20);
    glVertex2f(x+0.05, y+0.20);
    glEnd();

    glColor3f(0.0f,0.7f,0.3f);
    halfCircle(x+0.025, y+0.25, 0.03);

    glColor3f(0.0f,0.5f,0.2f);
    halfCircle(x+0.03, y+0.25, 0.02);
}

// ==================== সিটি সিন (Building + Tree) ====================
void drawCircleCity(float cx, float cy, float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++){
        float angle = 2.0f * 3.1416f * i / 100;
        float x = r * cos(angle);
        float y = r * sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void drawCloudCity(float x, float y){
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircleCity(x, y, 0.05f);
    drawCircleCity(x + 0.05f, y + 0.02f, 0.06f);
    drawCircleCity(x + 0.10f, y, 0.05f);
    drawCircleCity(x + 0.04f, y - 0.02f, 0.045f);
}

void drawBuilding(float x, float y, float w, float h){
    glColor3f(0.35f, 0.35f, 0.45f);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
    glEnd();

    glColor3f(0.95f, 0.95f, 0.4f);
    float winW = w / 5.0f;
    float winH = h / 8.0f;

    for (float i = x + 0.01f; i < x + w - 0.015f; i += winW + 0.01f){
        for (float j = y + 0.02f; j < y + h - 0.03f; j += winH + 0.02f){
            glBegin(GL_QUADS);
                glVertex2f(i, j);
                glVertex2f(i + winW, j);
                glVertex2f(i + winW, j + winH);
                glVertex2f(i, j + winH);
            glEnd();
        }
    }
}

void drawTreeCity(float x, float y){
    glColor3f(0.55f, 0.30f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(x - 0.02f, y);
        glVertex2f(x + 0.02f, y);
        glVertex2f(x + 0.02f, y + 0.08f);
        glVertex2f(x - 0.02f, y + 0.08f);
    glEnd();

    glColor3f(0.0f, 0.6f, 0.1f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y + 0.18f);
        glVertex2f(x - 0.06f, y + 0.08f);
        glVertex2f(x + 0.06f, y + 0.08f);
    glEnd();

    glColor3f(0.0f, 0.55f, 0.12f);
    drawCircleCity(x, y - 0.03f, 0.025f);
    drawCircleCity(x - 0.05f, y - 0.07f, 0.02f);
    drawCircleCity(x + 0.05f, y - 0.07f, 0.02f);
}

void drawSideObjectsCity(float offset){
    for (int i = 0; i < 4; i++){
        float y = 0.40f - i * 0.55f + offset;

        drawBuilding(-0.98f, y, 0.06f, 0.22f);
        drawTreeCity(-0.90f, y - 0.02f);
        drawBuilding(0.92f, y, 0.06f, 0.22f);
        drawTreeCity(0.90f, y - 0.02f);
    }
}

// ==================== ভিলেজ সিন (Hut + Realistic Tree) ====================
void drawHut(float x, float y){
    glColor3f(0.78f, 0.66f, 0.42f);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + 0.08f, y);
        glVertex2f(x + 0.08f, y + 0.12f);
        glVertex2f(x, y + 0.12f);
    glEnd();

    glColor3f(0.55f, 0.37f, 0.24f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 0.01f, y + 0.12f);
        glVertex2f(x + 0.09f, y + 0.12f);
        glVertex2f(x + 0.04f, y + 0.20f);
    glEnd();

    glColor3f(0.36f, 0.20f, 0.06f);
    glBegin(GL_QUADS);
        glVertex2f(x + 0.025f, y);
        glVertex2f(x + 0.055f, y);
        glVertex2f(x + 0.055f, y + 0.06f);
        glVertex2f(x + 0.025f, y + 0.06f);
    glEnd();
}

void drawTreeVillage(float x, float y){
    glColor3f(0.42f, 0.27f, 0.14f);
    glBegin(GL_QUADS);
        glVertex2f(x - 0.018f, y);
        glVertex2f(x + 0.018f, y);
        glVertex2f(x + 0.010f, y + 0.10f);
        glVertex2f(x - 0.010f, y + 0.10f);
    glEnd();

    glColor3f(0.29f, 0.18f, 0.06f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(x + 0.004f, y);
        glVertex2f(x + 0.003f, y + 0.09f);
    glEnd();

    glColor3f(0.18f, 0.42f, 0.08f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y + 0.20f);
        glVertex2f(x - 0.09f, y + 0.10f);
        glVertex2f(x + 0.09f, y + 0.10f);
    glEnd();

    glColor3f(0.23f, 0.51f, 0.13f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y + 0.26f);
        glVertex2f(x - 0.07f, y + 0.16f);
        glVertex2f(x + 0.07f, y + 0.16f);
    glEnd();

    glColor3f(0.31f, 0.61f, 0.16f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y + 0.31f);
        glVertex2f(x - 0.045f, y + 0.22f);
        glVertex2f(x + 0.045f, y + 0.22f);
    glEnd();

    glColor4f(0.39f, 0.78f, 0.24f, 0.35f);
    circle(x + 0.01f, y + 0.27f, 0.018f);
}

void drawSideObjectsVillage(float offset){
    for (int i = 0; i < 4; i++){
        float y = 0.38f - i * 0.55f + offset;

        drawHut(-0.97f, y + 0.04f);
        drawTreeVillage(-0.89f, y - 0.05f);
        drawHut(0.89f, y + 0.04f);
        drawTreeVillage(0.84f, y - 0.05f);
    }
}

// ==================== গ্রিন ফিল্ড সিন (Tree) ====================
void Left_Tree(){
    glPushMatrix();
    glTranslatef(0.0, Angle_tree, 0);
    glBegin(GL_TRIANGLES);
    glColor3f(0.0f,0.5f,0.2f);
    glVertex2d(-0.8,0.2);
    glVertex2d(-1.0,0.2);
    glVertex2d(-0.9,0.5);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.55f,0.35f,0.18f);
    glVertex2d(-0.85,0.0);
    glVertex2d(-0.95,0.0);
    glVertex2d(-0.95,0.2);
    glVertex2d(-0.85,0.2);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.0f,0.5f,0.2f);
    glVertex2d(-0.8,-0.6);
    glVertex2d(-1.0,-0.6);
    glVertex2d(-0.9,-0.3);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.55f,0.35f,0.18f);
    glVertex2d(-0.85,-0.6);
    glVertex2d(-0.95,-0.6);
    glVertex2d(-0.95,-0.8);
    glVertex2d(-0.85,-0.8);
    glEnd();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,Angle_tree,0);
    glColor3f(0.0f, 0.5f, 0.2f);
    circle(0.9, -0.1, 0.05);
    circle(0.85, -0.2, 0.04);
    circle(0.95,-0.23,0.04);
    circle(-0.9, -0.1, 0.05);
    circle(-0.85, -0.2, 0.04);
    circle(-0.95,-0.23,0.04);
    glPopMatrix();
}

void Right_Tree(){
    glPushMatrix();
    glTranslatef(0.0,Angle_tree,0);
    glBegin(GL_TRIANGLES);
    glColor3f(0.0f,0.5f,0.2f);
    glVertex2d(0.8,0.2);
    glVertex2d(1,0.2);
    glVertex2d(0.9,0.5);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.55f,0.35f,0.18f);
    glVertex2d(0.85,0.0);
    glVertex2d(0.95,0.0);
    glVertex2d(0.95,0.2);
    glVertex2d(0.85,0.2);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.0f,0.5f,0.2f);
    glVertex2d(0.8,-0.6);
    glVertex2d(1,-0.6);
    glVertex2d(0.9,-0.3);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.55f,0.35f,0.18f);
    glVertex2d(0.85,-0.6);
    glVertex2d(0.95,-0.6);
    glVertex2d(0.95,-0.8);
    glVertex2d(0.85,-0.8);
    glEnd();
    glPopMatrix();
}

// ==================== স্নো নাইট সিন (Snow, Mountain, Stars) ====================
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

void drawTreeSnow(float x, float y, float s){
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
    float m = (mir) ? -1.0f : 1.0f;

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

void drawSnow(){
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    glColor3f(1.0f,1.0f,1.0f);
    for(int i=0;i<MAX_SNOW;i++){
        glVertex2f(snowX[i], snowY[i]);
    }
    glEnd();
}

void initSnowNight(){
    srand((unsigned)time(NULL));
    for(int i=0;i<MAX_STARS;i++){
        starX[i] = -1.0f + (float)rand()/RAND_MAX*2.0f;
        starY[i] = 0.45f + (float)rand()/RAND_MAX*0.45f;
        starBright[i] = 0.45f + (float)rand()/RAND_MAX*0.55f;
    }
    for(int i=0;i<MAX_SNOW;i++){
        snowX[i] = -1.0f + (float)rand()/RAND_MAX*2.0f;
        snowY[i] = -1.0f + (float)rand()/RAND_MAX*2.0f;
        snowSpeed[i] = 0.002f + (float)rand()/RAND_MAX*0.004f;
    }
}

void SnowNightScene(){
    // Sky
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

    // Stars
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    for(int i=0;i<MAX_STARS;i++){
        float b = starBright[i]*(0.65f+0.35f*sinf(cloudAnim*3.2f+i*0.73f));
        glColor3f(b,b,b*0.88f);
        glVertex2f(starX[i],starY[i]);
    }
    glEnd();
    glPointSize(1.0f);

    // Moon
    glColor3f(0.94f,0.94f,0.99f);
    circle(0.70f,0.71f,0.090f);
    glColor3f(0.03f,0.03f,0.12f);
    circle(0.745f,0.725f,0.072f);

    // Clouds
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

    // Mountains
    drawMountain( 0.74f,0.04f,0.36f,0.44f);
    drawMountain( 0.88f,0.04f,0.23f,0.31f);
    drawMountain(-1.10f,0.04f,0.40f,0.46f);
    drawMountain(-0.98f,0.02f,0.26f,0.34f);

    // Trees
    drawTreeSnow(-0.90f,-0.60f,1.00f);
    drawTreeSnow(-0.87f,-0.22f,1.10f);
    drawTreeSnow(-0.91f, 0.08f,0.92f);
    drawTreeSnow(-0.88f,-0.82f,0.85f);
    drawTreeSnow( 0.86f,-0.50f,1.00f);
    drawTreeSnow( 0.88f,-0.14f,1.15f);
    drawTreeSnow( 0.85f, 0.12f,0.95f);
    drawTreeSnow( 0.87f,-0.74f,0.82f);

    // Lamp posts
    float fixedLampY[4] = {-0.85f, -0.38f, 0.09f, 0.42f};
    for(int i=0;i<4;i++){
        drawLampPost(-0.79f, fixedLampY[i], 0);
        drawLampPost( 0.79f, fixedLampY[i], 1);
    }

    drawSnow();
}

// ==================== সাধারণ ফাংশন ====================
void update(int value){
    if (isGameOver || !gameStarted) return;

    Angle += speed_cloud;
    if(Angle > 1.5f) Angle = -1.5f;

    Angle_tree -= speed_Tree;
    if(Angle_tree < -1.6f) Angle_tree = 0.001f;

    Angle_rock -= speed_rock;
    if(Angle_rock < -1.0f) Angle_rock = 0.01f;

    // সিটি ও ভিলেজ সিনের এনিমেশন
    cloudX += 0.003f;
    if(cloudX > 1.2f) cloudX = -1.2f;

    sideMove -= 0.003f;
    if(sideMove < -0.55f) sideMove = 0.0f;

    // স্নো নাইট সিনের এনিমেশন
    cloudAnim += 0.003f;
    if(cloudAnim > 2.0f) cloudAnim = -2.0f;

    for(int i=0;i<MAX_SNOW;i++){
        snowY[i] -= snowSpeed[i];
        if(snowY[i] < -1.0f){
            snowY[i] = 1.0f;
            snowX[i] = -1.0f + (float)rand()/RAND_MAX*2.0f;
        }
    }

    sunY -= speed_sun_moon;
    if(sunY < -1.5f) sunY = 1.5f;

    moonY += speed_sun_moon;
    if(moonY > 1.5f) moonY = -1.5f;

    enemy_y -= enemy_speed;

    if (enemy_y < -0.6f && enemy_y > -0.9f && fabs(car - enemy_x) < 0.2f) {
        isGameOver = 1;
    }

    if(enemy_y < -1.5){
        enemy_y = 0.8;
        score++;
        int rand_val = rand() % 3;
        if(rand_val == 1){
             enemy_x = -0.4f;
        }
        else if(rand_val == 0){
            enemy_x = 0.0f;
        }
        else enemy_x = 0.4f;
    }

    // সিন টাইমার আপডেট (প্রতি ফ্রেমে)
    sceneTimer += 0.016f;

    if (sceneTimer >= desertTimer) {
        sceneType = (sceneType + 1) % 5;  // 0 -> 1 -> 2 -> 3 -> 4 -> 0...
        sceneTimer = 0.0f;
        desertTimer = 15.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void moon(){
    glColor3f(0.98f,0.96f,0.98f);
    circle(moonY * 0.4f, moonY, 0.1f);
}

void enemy_car(){
    glColor3f(1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(enemy_x, enemy_y, 0);
   glBegin(GL_QUADS);
    glColor3f(1.0f, 0.0f, 0.0f);  // Red color
    glVertex2d(-0.1, -0.9);
    glVertex2d(0.1, -0.9);
    glVertex2d(0.1, -0.6);
    glVertex2d(-0.1, -0.6);
glEnd();

glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(-0.08, -0.7);
    glVertex2d(0.08, -0.7);
    glVertex2d(0.08, -0.62);
    glVertex2d(-0.08, -0.62);
glEnd();

glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2d(-0.08, -0.88);
    glVertex2d(0.08, -0.88);
    glVertex2d(0.08, -0.82);
    glVertex2d(-0.08, -0.82);
glEnd();

glPointSize(5.0);
glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2d(-0.06, -0.61);
    glVertex2d(0.06, -0.61);
glEnd();

glColor3f(0.0f, 0.0f, 0.0f);
glBegin(GL_QUADS);
    glVertex2d(-0.12, -0.7);
    glVertex2d(-0.1, -0.7);
    glVertex2d(-0.1, -0.65);
    glVertex2d(-0.12, -0.65);

    glVertex2d(0.1, -0.7);
    glVertex2d(0.12, -0.7);
    glVertex2d(0.12, -0.65);
    glVertex2d(0.1, -0.65);

    glVertex2d(-0.12, -0.85);
    glVertex2d(-0.1, -0.85);
    glVertex2d(-0.1, -0.8);
    glVertex2d(-0.12, -0.8);

    glVertex2d(0.1, -0.85);
    glVertex2d(0.12, -0.85);
    glVertex2d(0.12, -0.8);
    glVertex2d(0.1, -0.8);

    glEnd();
    glPopMatrix();
}

void Player_car(){
    glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 0.0f);
        glVertex2d(-0.1, -0.9);
        glVertex2d(0.1, -0.9);
        glVertex2d(0.1, -0.6);
        glVertex2d(-0.1, -0.6);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0.0f, 0.0f, 0.0f);
        glVertex2d(-0.08, -0.7);
        glVertex2d(0.08, -0.7);
        glVertex2d(0.08, -0.62);
        glVertex2d(-0.08, -0.62);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0.0f, 0.0f, 0.0f);
        glVertex2d(-0.08, -0.88);
        glVertex2d(0.08, -0.88);
        glVertex2d(0.08, -0.82);
        glVertex2d(-0.08, -0.82);
    glEnd();

    glPointSize(5.0);
    glBegin(GL_POINTS);
        glColor3f(1.0f, 1.0f, 1.0f);
        glVertex2d(-0.06, -0.61);
        glVertex2d(0.06, -0.61);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2d(-0.12, -0.7);
        glVertex2d(-0.1, -0.7);
        glVertex2d(-0.1, -0.65);
        glVertex2d(-0.12, -0.65);

        glVertex2d(0.1, -0.7);
        glVertex2d(0.12, -0.7);
        glVertex2d(0.12, -0.65);
        glVertex2d(0.1, -0.65);

        glVertex2d(-0.12, -0.85);
        glVertex2d(-0.1, -0.85);
        glVertex2d(-0.1, -0.8);
        glVertex2d(-0.12, -0.8);

        glVertex2d(0.1, -0.85);
        glVertex2d(0.12, -0.85);
        glVertex2d(0.12, -0.8);
        glVertex2d(0.1, -0.8);
    glEnd();
}

void cloud(){
    glPushMatrix();
    if(moonY > 0.5){
        glColor3f(0.0,0.0,0.2);
    }else{
        glColor3f(1.0f,1.0f,1.0f);
    }
    glTranslatef(Angle, 0, 0);
    circle(-0.7f,0.65f,0.11f);
    circle(-0.8f,0.65f,0.09f);
    circle(-0.6f,0.65f,0.08f);
    circle(0.3f,0.65f,0.11f);
    circle(0.4f,0.65f,0.09f);
    circle(0.2f,0.65f,0.08f);
    glPopMatrix();
}

void Sky(){
    glBegin(GL_QUADS);
    glColor3f(0.5f,0.81f,0.92f);
    glVertex2d(1,1);
    glVertex2d(-1,1);
    glColor3f(1.0,1.0,1.0);
    glVertex2d(-1,0.2);
    glVertex2d(1,0.2);
    glEnd();
}

void Sun(){
    glColor3f(1.0f,0.8f,0.0f);
    circle(-sunY * 0.4f, sunY, 0.1f);
}

void Road_Environment(){
    // সিন অনুযায়ী সাইডের রং পরিবর্তন
    if (sceneType == 0) {
        glColor3f(0.0f, 0.6f, 0.2f);  // গ্রিন ফিল্ড
    } else if (sceneType == 1) {
        glColor3f(0.9f, 0.75f, 0.4f); // ডেজার্ট
    } else if (sceneType == 4) {
        glColor3f(0.55f, 0.45f, 0.3f); // স্নো নাইটের জন্য মাটির রং
    } else {
        glColor3f(0.55f, 0.45f, 0.3f); // সিটি ও ভিলেজ
    }

    // বাম পাশের জায়গা
    glBegin(GL_QUADS);
        glVertex2f(0.82f, -1);
        glVertex2f(1.0f, -1);
        glVertex2f(1.0f, 0.55f);
        glVertex2f(0.82f, 0.55f);
    glEnd();

    // ডান পাশের জায়গা
    glBegin(GL_QUADS);
        glVertex2f(-0.82f, -1);
        glVertex2f(-1.0f, -1);
        glVertex2f(-1.0f, 0.55f);
        glVertex2f(-0.82f, 0.55f);
    glEnd();

    // সড়ক
    glBegin(GL_QUADS);
        glColor3f(0.11f,0.12f,0.15f);
        glVertex2f(-0.82f, -1);
        glVertex2f(0.82f, -1.0f);
        glVertex2f(0.82f, 0.55f);
        glVertex2f(-0.82f, 0.55f);
    glEnd();

    // লেন মার্কিং
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glColor3f(0.85f, 0.85f, 0.85f);
        glVertex2d(-0.6f, -1);
        glVertex2d(-0.6f, 0.55);
        glVertex2d(0.6f, -1);
        glVertex2d(0.6f, 0.55);
    glEnd();

    // সেন্টার ইয়েলো লাইন
    glColor3f(0.86f,0.75f,0.0f);
    glBegin(GL_QUADS);
        glVertex2f(-0.024f,-1);
        glVertex2f(-0.007f,-1);
        glVertex2f(-0.007f,0.55f);
        glVertex2f(-0.024f,0.55f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f( 0.007f,-1);
        glVertex2f( 0.024f,-1);
        glVertex2f( 0.024f,0.55f);
        glVertex2f( 0.007f,0.55f);
    glEnd();

    glLineWidth(1.0f);
}

void drawText(const char* text, float x, float y) {
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

void DesertVegetation() {
    glPushMatrix();
    glTranslatef(0.0, Angle_tree, 0);

    drawRock(0.85, -0.6);
    drawRock(0.9, -0.8);
    drawRock(-0.95, -0.7);
    drawRock(-0.9, -0.9);

    drawCactus(0.9, 0.1);
    drawCactus(-0.95, 0.1);

    glPopMatrix();
}

void CityVegetation() {
    drawSideObjectsCity(sideMove);
}

void VillageVegetation() {
    drawSideObjectsVillage(sideMove);
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    if(sceneType != 4){
        Sky();
        Sun();
        moon();
        cloud();
        Road_Environment();
    } else {
        // স্নো নাইট সিনের জন্য আলাদা স্কাই ও পরিবেশ
        SnowNightScene();
        // স্নো নাইটের জন্য রোডের সাইড এনভায়রনমেন্ট
        glColor3f(0.11f,0.12f,0.15f);
        glBegin(GL_QUADS);
            glVertex2f(-0.82f, -1);
            glVertex2f(0.82f, -1);
            glVertex2f(0.82f, 0.55f);
            glVertex2f(-0.82f, 0.55f);
        glEnd();

        glColor3f(0.86f,0.75f,0.0f);
        glBegin(GL_QUADS);
            glVertex2f(-0.024f,-1);
            glVertex2f(-0.007f,-1);
            glVertex2f(-0.007f,0.55f);
            glVertex2f(-0.024f,0.55f);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f( 0.007f,-1);
            glVertex2f( 0.024f,-1);
            glVertex2f( 0.024f,0.55f);
            glVertex2f( 0.007f,0.55f);
        glEnd();
    }

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 0.0f);
    glVertex2f(-1, 0.9);
    glVertex2f(1, 0.9);
    glVertex2f(1, 1);
    glVertex2f(-1, 1);
    glEnd();

    // ========== সিন অনুযায়ী ভেজিটেশন ==========
    if (sceneType == 0) {
        Left_Tree();
        Right_Tree();
    } else if (sceneType == 1) {
        DesertVegetation();
    } else if (sceneType == 2) {
        CityVegetation();
        drawCloudCity(cloudX, 0.84f);
        drawCloudCity(cloudX - 0.45f, 0.78f);
    } else if (sceneType == 3) {
        VillageVegetation();
        drawCloudCity(cloudX, 0.84f);
        drawCloudCity(cloudX - 0.45f, 0.78f);
    }
    // স্নো নাইটের ভেজিটেশন ইতিমধ্যেই SnowNightScene() এ আছে

    if(moonY > 0.5f && sceneType != 4){
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.1f, 0.6f);
        glBegin(GL_QUADS);
            glVertex2f(-1, -1);
            glVertex2f(1, -1);
            glVertex2f(1, 1);
            glVertex2f(-1, 1);
        glEnd();
        glDisable(GL_BLEND);
    }

    glPushMatrix();
    glTranslatef(car, 0, 0);
    Player_car();
    glPopMatrix();
    enemy_car();

    char scoreStr[20];
    sprintf(scoreStr, "Score: %d", (int)score);
    glColor3f(1, 1, 1);
    drawText(scoreStr, -0.1f, 0.93f);

    // সিন টাইপ দেখানো
    if (sceneType == 0) {
        glColor3f(0, 1, 0);
        drawText("GREEN FIELD", -0.22f, 0.85f);
    } else if (sceneType == 1) {
        glColor3f(1, 0.8f, 0);
        drawText("DESERT AREA", -0.2f, 0.85f);
    } else if (sceneType == 2) {
        glColor3f(0.5f, 0.7f, 1.0f);
        drawText("CITY AREA", -0.18f, 0.85f);
    } else if (sceneType == 3) {
        glColor3f(0.2f, 0.8f, 0.2f);
        drawText("VILLAGE AREA", -0.2f, 0.85f);
    } else {
        glColor3f(0.7f, 0.8f, 1.0f);
        drawText("SNOW NIGHT", -0.18f, 0.85f);
    }

    if(!gameStarted){
        glColor3f(1.0f, 0.0f, 0.0f);
        drawText("Press 'Space' to start", -0.25f, -0.3f);
    }

    if(isGameOver){
        glColor3f(1.0f, 0.0f, 0.0f);
        drawText("GAME OVER!", -0.15f, 0.0f);
        drawText("Press 'r' to Restart", -0.25f, -0.1f);
    }

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y){
    if (isGameOver && key != 'r' && key != ' ')
        return;

    switch (key) {
        case 'a':
            if (car > -0.65 && gameStarted && !isGameOver) car -= 0.1f;
            break;
        case 'd':
            if (car < 0.65 && gameStarted && !isGameOver) car += 0.1f;
            break;
        case ' ':
            if(!gameStarted || isGameOver){
                gameStarted = 1;
                isGameOver = 0;
                score = 0;
                enemy_y = 1.0f;
                car = 0.0f;
                sceneType = 0;
                sceneTimer = 0.0f;
                desertTimer = 15.0f;
                glutTimerFunc(16, update, 0);
            }
            break;
        case 'r':
            isGameOver = 0;
            gameStarted = 1;
            score = 0;
            enemy_y = 1.0f;
            car = 0.0f;
            sceneType = 0;
            sceneTimer = 0.0f;
            desertTimer = 15.0f;
            glutTimerFunc(16, update, 0);
            break;
        case 27:
            exit(0);
            break;
    }
    glutPostRedisplay();
}

int main(int argc, char **argv){
    srand(time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("Final Scene - Green Field, Desert, City, Village & Snow Night");

    glClearColor(0.01f, 0.01f, 0.05f, 1.0f);

    initSnowNight();

    glutKeyboardFunc(keyboard);
    glutDisplayFunc(display);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}
