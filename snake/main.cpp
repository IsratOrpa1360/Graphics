
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

/* ── Grid & window ── */
#define COLS       20
#define ROWS       20
#define CELL       30
#define HEADER     60
#define WIN_W      (COLS * CELL)
#define WIN_H      (ROWS * CELL + HEADER)

/* ── Game constants ── */
#define MAX_LEN    (COLS * ROWS)
#define BASE_SPEED 200   /* ms per tick at level 1 */
#define MIN_SPEED  60    /* ms per tick at max level */

/* ── Direction ── */
typedef enum { UP, DOWN, LEFT, RIGHT } Dir;

/* ── Snake segment ── */
typedef struct { int x, y; } Point;

/* ── State ── */
typedef enum { STATE_MENU, STATE_PLAY, STATE_PAUSE, STATE_OVER } State;

/* ── Globals ── */
static Point  snake[MAX_LEN];
static int    snake_len;
static Dir    dir, next_dir;
static Point  food;
static int    score, best_score;
static State  state;
static int    level, speed_ms;

/* ═══════════════════════════════════════════
   Helpers
═══════════════════════════════════════════ */
static int rnd(int max) { return rand() % max; }

static void spawn_food(void) {
    int ok;
    do {
        food.x = rnd(COLS);
        food.y = rnd(ROWS);
        ok = 1;
        for (int i = 0; i < snake_len; i++)
            if (snake[i].x == food.x && snake[i].y == food.y) { ok = 0; break; }
    } while (!ok);
}

static void update_speed(void) {
    level = 1 + score / 5;
    if (level > 10) level = 10;
    speed_ms = BASE_SPEED - (level - 1) * (BASE_SPEED - MIN_SPEED) / 9;
    glutTimerFunc(speed_ms, NULL, 0); /* reschedule handled in tick */
}

static void init_game(void) {
    snake_len = 3;
    snake[0] = (Point){10, 10};
    snake[1] = (Point){ 9, 10};
    snake[2] = (Point){ 8, 10};
    dir = next_dir = RIGHT;
    score = 0;
    level = 1;
    speed_ms = BASE_SPEED;
    state = STATE_PLAY;
    spawn_food();
}

/* ═══════════════════════════════════════════
   Drawing utilities
═══════════════════════════════════════════ */

/* Convert grid → window coords (bottom-left OpenGL origin) */
static float gx(int col) { return col * CELL; }
static float gy(int row) { return HEADER + row * CELL; }

static void draw_rect(float x, float y, float w, float h) {
    glBegin(GL_QUADS);
        glVertex2f(x,     y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x,     y + h);
    glEnd();
}

static void draw_rect_outline(float x, float y, float w, float h, float lw) {
    glLineWidth(lw);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x,     y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x,     y + h);
    glEnd();
}

/* Simple circle via triangle fan */
static void draw_circle(float cx, float cy, float r, int segs) {
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segs; i++) {
            float a = 2.0f * 3.14159265f * i / segs;
            glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
        }
    glEnd();
}

/* Render a string with GLUT bitmap font */
static void draw_text(float x, float y, void *font, const char *str) {
    glRasterPos2f(x, y);
    for (const char *c = str; *c; c++)
        glutBitmapCharacter(font, *c);
}

/* ═══════════════════════════════════════════
   Draw grid background
═══════════════════════════════════════════ */
static void draw_grid(void) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if ((r + c) % 2 == 0)
                glColor3f(0.13f, 0.15f, 0.20f);
            else
                glColor3f(0.11f, 0.13f, 0.18f);
            draw_rect(gx(c), gy(r), CELL, CELL);
        }
    }
}

/* ═══════════════════════════════════════════
   Draw snake
═══════════════════════════════════════════ */
static void draw_snake(void) {
    for (int i = 0; i < snake_len; i++) {
        float t = (float)i / snake_len;
        /* Gradient: head bright green → tail dark green */
        float gr = 0.24f - t * 0.08f;
        float gg = 0.85f - t * 0.35f;
        float gb = 0.51f - t * 0.20f;
        glColor3f(gr, gg, gb);

        float px = gx(snake[i].x) + 2;
        float py = gy(snake[i].y) + 2;
        float sz = CELL - 4;
        draw_rect(px, py, sz, sz);

        /* Dark border */
        glColor3f(0.0f, 0.25f, 0.12f);
        draw_rect_outline(px, py, sz, sz, 1.0f);
    }

    /* Eyes on the head */
    float hcx = gx(snake[0].x) + CELL / 2.0f;
    float hcy = gy(snake[0].y) + CELL / 2.0f;
    glColor3f(0.05f, 0.05f, 0.05f);
    float ex = (dir == LEFT || dir == RIGHT) ? 3.0f : 0.0f;
    float ey = (dir == UP   || dir == DOWN)  ? 3.0f : 0.0f;
    draw_circle(hcx - ex + (dir == RIGHT ? 2 : -2),
                hcy - ey + (dir == UP    ? 2 : (dir == DOWN ? -2 : 0)),
                2.2f, 12);
    draw_circle(hcx + ex + (dir == RIGHT ? 2 : -2),
                hcy + ey + (dir == UP    ? 2 : (dir == DOWN ? -2 : 0)),
                2.2f, 12);
}

/* ═══════════════════════════════════════════
   Draw food (pulsing apple)
═══════════════════════════════════════════ */
static void draw_food(void) {
    float cx = gx(food.x) + CELL / 2.0f;
    float cy = gy(food.y) + CELL / 2.0f;
    float r  = CELL / 2.0f - 5;

    /* Outer glow */
    glColor4f(1.0f, 0.37f, 0.37f, 0.20f);
    draw_circle(cx, cy, r + 4, 24);

    /* Apple body */
    glColor3f(0.98f, 0.37f, 0.37f);
    draw_circle(cx, cy, r, 24);

    /* Highlight */
    glColor4f(1.0f, 1.0f, 1.0f, 0.45f);
    draw_circle(cx - r * 0.3f, cy + r * 0.3f, r * 0.28f, 16);
}

/* ═══════════════════════════════════════════
   Header bar
═══════════════════════════════════════════ */
static void draw_header(void) {
    /* Background */
    glColor3f(0.07f, 0.09f, 0.13f);
    draw_rect(0, WIN_H - HEADER, WIN_W, HEADER);

    /* Bottom border */
    glColor3f(0.17f, 0.22f, 0.30f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(0,     WIN_H - HEADER);
        glVertex2f(WIN_W, WIN_H - HEADER);
    glEnd();

    char buf[64];

    /* Title */
    glColor3f(0.24f, 0.87f, 0.52f);
    draw_text(14, WIN_H - 22, GLUT_BITMAP_HELVETICA_18, "SNAKE");

    /* Score */
    glColor3f(0.85f, 0.90f, 0.95f);
    snprintf(buf, sizeof(buf), "SCORE: %d", score);
    draw_text(WIN_W / 2.0f - 44, WIN_H - 22, GLUT_BITMAP_HELVETICA_18, buf);

    /* Best */
    snprintf(buf, sizeof(buf), "BEST: %d", best_score);
    draw_text(WIN_W / 2.0f - 40, WIN_H - 42, GLUT_BITMAP_HELVETICA_12, buf);

    /* Level */
    snprintf(buf, sizeof(buf), "LVL %d", level);
    glColor3f(0.24f, 0.87f, 0.52f);
    draw_text(WIN_W - 60, WIN_H - 22, GLUT_BITMAP_HELVETICA_18, buf);

    /* Pause indicator */
    if (state == STATE_PAUSE) {
        glColor3f(1.0f, 0.80f, 0.20f);
        draw_text(WIN_W - 60, WIN_H - 42, GLUT_BITMAP_HELVETICA_12, "PAUSED");
    }
}

/* ═══════════════════════════════════════════
   Overlay screens (menu / game over)
═══════════════════════════════════════════ */
static void draw_overlay(const char *title, const char *sub1, const char *sub2) {
    /* Dim background */
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.05f, 0.07f, 0.10f, 0.82f);
    draw_rect(0, 0, WIN_W, WIN_H - HEADER);
    glDisable(GL_BLEND);

    /* Panel */
    float pw = 280, ph = 140;
    float px = (WIN_W - pw) / 2.0f;
    float py = (WIN_H - HEADER - ph) / 2.0f;

    glColor3f(0.12f, 0.16f, 0.22f);
    draw_rect(px, py, pw, ph);
    glColor3f(0.24f, 0.87f, 0.52f);
    draw_rect_outline(px, py, pw, ph, 1.5f);

    /* Title */
    glColor3f(0.24f, 0.87f, 0.52f);
    draw_text(px + pw / 2.0f - strlen(title) * 5.5f, py + ph - 30,
              GLUT_BITMAP_HELVETICA_18, title);

    /* Sub-lines */
    glColor3f(0.70f, 0.75f, 0.85f);
    draw_text(px + pw / 2.0f - strlen(sub1) * 3.5f, py + ph - 60,
              GLUT_BITMAP_HELVETICA_12, sub1);
    draw_text(px + pw / 2.0f - strlen(sub2) * 3.5f, py + ph - 82,
              GLUT_BITMAP_HELVETICA_12, sub2);

    /* Button */
    float bw = 140, bh = 30;
    float bx = px + (pw - bw) / 2.0f;
    float by = py + 16;
    glColor3f(0.24f, 0.87f, 0.52f);
    draw_rect_outline(bx, by, bw, bh, 1.5f);
    glColor3f(0.24f, 0.87f, 0.52f);
    draw_text(bx + bw / 2.0f - 30, by + 10,
              GLUT_BITMAP_HELVETICA_12,
              state == STATE_MENU ? "ENTER to Start" : "ENTER to Retry");
}

/* ═══════════════════════════════════════════
   GLUT callbacks
═══════════════════════════════════════════ */
static void tick(int value);

static void schedule_tick(void) {
    glutTimerFunc(speed_ms, tick, 0);
}

static void tick(int value) {
    (void)value;
    if (state != STATE_PLAY) return;

    dir = next_dir;

    /* New head with wrapping */
    Point head = snake[0];
    head.x = (head.x + (dir == RIGHT ? 1 : dir == LEFT ? -1 : 0) + COLS) % COLS;
    head.y = (head.y + (dir == UP    ? 1 : dir == DOWN  ? -1 : 0) + ROWS) % ROWS;

    /* Self-collision */
    for (int i = 0; i < snake_len; i++) {
        if (snake[i].x == head.x && snake[i].y == head.y) {
            state = STATE_OVER;
            glutPostRedisplay();
            return;
        }
    }

    /* Shift body */
    memmove(&snake[1], &snake[0], snake_len * sizeof(Point));
    snake[0] = head;

    /* Eat food */
    if (head.x == food.x && head.y == food.y) {
        score++;
        if (score > best_score) best_score = score;
        snake_len++;
        update_speed();
        spawn_food();
    }

    glutPostRedisplay();
    schedule_tick();
}

static void display(void) {
    glClearColor(0.09f, 0.11f, 0.16f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    draw_grid();
    draw_food();
    draw_snake();
    draw_header();

    if (state == STATE_MENU) {
        draw_overlay("SNAKE",
                     "Arrow Keys / WASD to move",
                     "P = Pause  |  ESC = Quit");
    } else if (state == STATE_OVER) {
        char s1[40], s2[40];
        snprintf(s1, sizeof(s1), "Score: %d", score);
        snprintf(s2, sizeof(s2), "Best:  %d", best_score);
        draw_overlay("GAME OVER", s1, s2);
    }

    glutSwapBuffers();
}

static void reshape(int w, int h) {
    glViewport(0, 0, w, h);
}

static void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    switch (key) {
        case 27: exit(0); break;          /* ESC */
        case 'p': case 'P':
            if (state == STATE_PLAY)  { state = STATE_PAUSE; }
            else if (state == STATE_PAUSE) { state = STATE_PLAY; schedule_tick(); }
            glutPostRedisplay();
            break;
        case '\r': case '\n':             /* ENTER */
            if (state == STATE_MENU || state == STATE_OVER) {
                init_game();
                schedule_tick();
            }
            break;
        case 'w': case 'W': if (dir != DOWN)  next_dir = UP;    break;
        case 's': case 'S': if (dir != UP)    next_dir = DOWN;  break;
        case 'a': case 'A': if (dir != RIGHT) next_dir = LEFT;  break;
        case 'd': case 'D': if (dir != LEFT)  next_dir = RIGHT; break;
    }
    glutPostRedisplay();
}

static void special(int key, int x, int y) {
    (void)x; (void)y;
    switch (key) {
        case GLUT_KEY_UP:    if (dir != DOWN)  next_dir = UP;    break;
        case GLUT_KEY_DOWN:  if (dir != UP)    next_dir = DOWN;  break;
        case GLUT_KEY_LEFT:  if (dir != RIGHT) next_dir = LEFT;  break;
        case GLUT_KEY_RIGHT: if (dir != LEFT)  next_dir = RIGHT; break;
    }
    glutPostRedisplay();
}

/* ═══════════════════════════════════════════
   main
═══════════════════════════════════════════ */
int main(int argc, char *argv[]) {
    srand((unsigned)time(NULL));
    best_score = 0;
    state = STATE_MENU;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(200, 100);
    glutCreateWindow("Snake — OpenGL/GLUT");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutMainLoop();
    return 0;
}
