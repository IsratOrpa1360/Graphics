#include<windows.h>
#include<GL/freeglut.h>
#include<math.h>

/* ---- Bird state ---- */
#define MAX_BIRDS 5
typedef struct {
    float t;
    float speed;
} Bird;
Bird birds[MAX_BIRDS];

/* ---- Boat state ---- */
float boatX = -1.0f;
float boatSpeed = 0.004f;

void pathPos(float t, float *px, float *py){
    *px = -1.0f + t * 2.0f;
    *py = -0.05f + t * 0.90f;
}

void initBirds(){
    for(int i=0;i<MAX_BIRDS;i++){
        birds[i].t = (float)i / MAX_BIRDS;
        birds[i].speed = 0.0018f + i*0.0003f;
    }
}

void drawBird(float cx, float cy, float s){
    glLineWidth(2.5f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(cx - s,     cy + s*0.4f);
    glVertex2f(cx,         cy);
    glVertex2f(cx + s,     cy + s*0.4f);
    glEnd();
    glLineWidth(1.0f);
}

/* --------------------------------------------------------
   BOAT — matches the picture exactly:

   Hull shape (red):
     flat deck top from L to R
     left side goes diagonally down-left to a bottom tip
     right side goes diagonally down-right to same bottom tip
     BUT left and right also have outward-flaring "wings"

   Looking at picture carefully:
     - flat deck: from x-0.28 to x+0.28  at y=deckY
     - left wing tip: x-0.38, y=deckY-0.07  (flares left & slightly down)
     - right wing tip: x+0.38, y=deckY-0.07 (flares right & slightly down)
     - bottom point: x+0.00, y=deckY-0.28   (pointed keel at center)

   Hull polygon vertices (clockwise from top-left):
     top-left of deck, top-right of deck,
     right-wing-tip, bottom-point, left-wing-tip
-------------------------------------------------------- */
void drawBoat(float bx){
    float dy = -0.30f;   /* deck Y level */

    /* --- Red hull --- */
    glColor3f(0.88f,0.05f,0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(bx-0.28f, dy);           /* deck top-left */
    glVertex2f(bx+0.28f, dy);           /* deck top-right */
    glVertex2f(bx+0.40f, dy-0.08f);     /* right wing flare */
    glVertex2f(bx+0.08f, dy-0.28f);     /* lower right toward keel */
    glVertex2f(bx+0.00f, dy-0.32f);     /* bottom keel point */
    glVertex2f(bx-0.08f, dy-0.28f);     /* lower left toward keel */
    glVertex2f(bx-0.40f, dy-0.08f);     /* left wing flare */
    glEnd();

    /* --- Yellow box (left on deck) --- */
    glColor3f(0.95f,0.90f,0.05f);
    glBegin(GL_QUADS);
    glVertex2f(bx-0.25f, dy);
    glVertex2f(bx-0.08f, dy);
    glVertex2f(bx-0.08f, dy+0.14f);
    glVertex2f(bx-0.25f, dy+0.14f);
    glEnd();

    /* --- Red box (tall, centre) --- */
    glColor3f(0.88f,0.05f,0.05f);
    glBegin(GL_QUADS);
    glVertex2f(bx-0.08f, dy);
    glVertex2f(bx+0.08f, dy);
    glVertex2f(bx+0.08f, dy+0.22f);
    glVertex2f(bx-0.08f, dy+0.22f);
    glEnd();

    /* --- Green box (right on deck) --- */
    glColor3f(0.05f,0.60f,0.10f);
    glBegin(GL_QUADS);
    glVertex2f(bx+0.08f, dy);
    glVertex2f(bx+0.24f, dy);
    glVertex2f(bx+0.24f, dy+0.12f);
    glVertex2f(bx+0.08f, dy+0.12f);
    glEnd();
}

/* ========================================================
   DISPLAY
   ======================================================== */
void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    /* Sky — light sky blue */
    glColor3f(0.53f,0.81f,0.92f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, 0.30f); glVertex2f(1.0f, 0.30f);
    glVertex2f(1.0f,  1.0f);  glVertex2f(-1.0f, 1.0f);
    glEnd();

    /* Black night band */
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f,-0.10f); glVertex2f(1.0f,-0.10f);
    glVertex2f(1.0f,  0.30f); glVertex2f(-1.0f, 0.30f);
    glEnd();

    /* Sea: light blue top -> deep blue bottom */
    glBegin(GL_QUADS);
    glColor3f(0.30f,0.60f,0.90f); glVertex2f(-1.0f,-0.10f);
    glColor3f(0.30f,0.60f,0.90f); glVertex2f( 1.0f,-0.10f);
    glColor3f(0.00f,0.20f,0.55f); glVertex2f( 1.0f,-1.0f);
    glColor3f(0.00f,0.20f,0.55f); glVertex2f(-1.0f,-1.0f);
    glEnd();

    /* Birds */
    glColor3f(0.0f,0.0f,0.0f);
    for(int i=0;i<MAX_BIRDS;i++){
        float bx, by;
        pathPos(birds[i].t, &bx, &by);
        float s = 0.10f - birds[i].t * 0.078f;
        drawBird(bx, by, s);
    }

    /* Boat */
    drawBoat(boatX);

    glutSwapBuffers();
}

/* ========================================================
   UPDATE
   ======================================================== */
void update(int v){
    (void)v;
    for(int i=0;i<MAX_BIRDS;i++){
        birds[i].t += birds[i].speed;
        if(birds[i].t > 1.0f) birds[i].t = 0.0f;
    }
    boatX += boatSpeed;
    if(boatX > 1., 0);
}

/* ========================================================
   MAIN
   ======================================================== */
int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Boat Scene");
    glClearColor(1,1,1,1);
    initBirds();
    glutDisplayFunc(display);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
