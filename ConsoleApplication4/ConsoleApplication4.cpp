
#include <GL/freeglut.h>

const float WIN_W = 900.0f;
const float WIN_H = 600.0f;
const float SAND = 200.0f;   
const float HORIZON = 380.0f;   


float boatX = 300.0f;   
float boatBob = 0.0f;    
int   bobDir = 1;


float crabX = 320.0f;
float crabY = 95.0f;
float crabStep = 0.0f;
int   crabDir = 1;
int   stepDir = 1;

float jumpT = 0.0f;      
int   jumping = 0;         
int   jumpWait = 0;        

void drawCircle(int cx, int cy, int r)
{
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    glBegin(GL_LINES);
    while (y >= x) {
        glVertex2i(cx - y, cy + x); glVertex2i(cx + y, cy + x);
        glVertex2i(cx - y, cy - x); glVertex2i(cx + y, cy - x);
        glVertex2i(cx - x, cy + y); glVertex2i(cx + x, cy + y);
        glVertex2i(cx - x, cy - y); glVertex2i(cx + x, cy - y);

        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        }
        else {
            d = d + 4 * x + 6;
        }
    }
    glEnd();
}


void drawRect(float x, float y, float w, float h)
{
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}


void drawSky()
{
    glBegin(GL_POLYGON);
    glColor3f(0.16f, 0.14f, 0.36f); glVertex2f(0.0f, WIN_H);
    glColor3f(0.16f, 0.14f, 0.36f); glVertex2f(WIN_W, WIN_H);
    glColor3f(0.48f, 0.26f, 0.52f); glVertex2f(WIN_W, 500.0f);
    glColor3f(0.48f, 0.26f, 0.52f); glVertex2f(0.0f, 500.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.48f, 0.26f, 0.52f); glVertex2f(0.0f, 500.0f);
    glColor3f(0.48f, 0.26f, 0.52f); glVertex2f(WIN_W, 500.0f);
    glColor3f(0.98f, 0.45f, 0.34f); glVertex2f(WIN_W, 440.0f);
    glColor3f(0.98f, 0.45f, 0.34f); glVertex2f(0.0f, 440.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.98f, 0.45f, 0.34f); glVertex2f(0.0f, 440.0f);
    glColor3f(0.98f, 0.45f, 0.34f); glVertex2f(WIN_W, 440.0f);
    glColor3f(1.00f, 0.68f, 0.30f); glVertex2f(WIN_W, HORIZON);
    glColor3f(1.00f, 0.68f, 0.30f); glVertex2f(0.0f, HORIZON);
    glEnd();
}


void drawSun()
{
    glColor3f(1.00f, 0.62f, 0.25f);
    drawCircle(660, 462, 58);

    glColor3f(1.00f, 0.82f, 0.42f);
    drawCircle(660, 462, 44);

    glColor3f(1.00f, 0.95f, 0.70f);
    drawCircle(660, 462, 30);
}


void drawSea()
{
    glBegin(GL_POLYGON);
    glColor3f(0.50f, 0.64f, 0.82f); glVertex2f(0.0f, SAND);
    glColor3f(0.50f, 0.64f, 0.82f); glVertex2f(WIN_W, SAND);
    glColor3f(0.12f, 0.25f, 0.45f); glVertex2f(WIN_W, HORIZON);
    glColor3f(0.12f, 0.25f, 0.45f); glVertex2f(0.0f, HORIZON);
    glEnd();
}


void drawSand()
{

    glColor3f(0.87f, 0.73f, 0.51f);
    drawRect(0.0f, 0.0f, WIN_W, SAND);
}




void drawBoatHull(float x, float y)
{
    glColor3f(0.55f, 0.28f, 0.15f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 60.0f, y);
    glVertex2f(x + 60.0f, y);
    glVertex2f(x + 42.0f, y - 26.0f);
    glVertex2f(x - 42.0f, y - 26.0f);
    glEnd();
}


void drawBoatSail(float x, float y)
{
    glColor3f(0.45f, 0.30f, 0.18f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glVertex2f(x, y);
    glVertex2f(x, y + 90.0f);
    glEnd();

    glColor3f(0.98f, 0.96f, 0.90f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 3.0f, y + 84.0f);
    glVertex2f(x + 3.0f, y + 10.0f);
    glVertex2f(x + 54.0f, y + 12.0f);
    glEnd();
}


void drawBoat()
{
    float y = 262.0f + boatBob;

    drawBoatHull(boatX, y);
    drawBoatSail(boatX, y);
}


void drawJumpFishBody(float x, float y, float tilt)
{
    glColor3f(0.30f, 0.70f, 0.85f);
    drawCircle((int)x, (int)y, 17);

    glBegin(GL_TRIANGLES);
    glVertex2f(x - 11.0f, y);
    glVertex2f(x - 30.0f, y + 12.0f + tilt);
    glVertex2f(x - 30.0f, y - 12.0f + tilt);
    glEnd();
}


void drawJumpFishEye(float x, float y)
{
    glColor3f(1.00f, 1.00f, 1.00f);
    drawCircle((int)(x + 6.0f), (int)(y + 4.0f), 4);

    glColor3f(0.05f, 0.05f, 0.08f);
    drawCircle((int)(x + 7.0f), (int)(y + 4.0f), 2);
}


void drawJumpFish()
{
    if (jumping == 0) return;

    float x = 350.0f + 270.0f * jumpT;


    float y = 350.0f + 300.0f * jumpT * (1.0f - jumpT);


    float tilt = (jumpT < 0.5f) ? -8.0f : 8.0f;

    drawJumpFishBody(x, y, tilt);
    drawJumpFishEye(x, y);
}
void drawCrabBody(float x, float y)
{
    glColor3f(0.88f, 0.32f, 0.22f);
    drawCircle((int)x, (int)y, 16);
}

void drawCrabClaws(float x, float y, float lift)
{
    glColor3f(0.95f, 0.42f, 0.28f);
    drawCircle((int)(x - 24.0f), (int)(y + 4.0f + lift), 8);
    drawCircle((int)(x + 24.0f), (int)(y + 4.0f - lift), 8);
}

void drawCrabLegs(float x, float y, float step)
{
    glColor3f(0.75f, 0.25f, 0.18f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex2f(x - 10.0f, y - 6.0f); glVertex2f(x - 22.0f, y - 16.0f + step);
    glVertex2f(x + 10.0f, y - 6.0f); glVertex2f(x + 22.0f, y - 16.0f - step);
    glVertex2f(x - 12.0f, y - 10.0f); glVertex2f(x - 26.0f, y - 22.0f - step);
    glVertex2f(x + 12.0f, y - 10.0f); glVertex2f(x + 26.0f, y - 22.0f + step);
    glEnd();
}

void drawCrabEyes(float x, float y)
{
    glColor3f(1.00f, 1.00f, 1.00f);
    drawCircle((int)(x - 7.0f), (int)(y + 16.0f), 5);
    drawCircle((int)(x + 7.0f), (int)(y + 16.0f), 5);

    glColor3f(0.05f, 0.05f, 0.08f);
    drawCircle((int)(x - 7.0f), (int)(y + 17.0f), 2);
    drawCircle((int)(x + 7.0f), (int)(y + 17.0f), 2);
}

void drawCrab()
{
    drawCrabLegs(crabX, crabY, crabStep);
    drawCrabBody(crabX, crabY);
    drawCrabClaws(crabX, crabY, crabStep);
    drawCrabEyes(crabX, crabY);
}


void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawSun();
    drawSea();
    drawSand();
    drawCrab();
    drawBoat();
    drawJumpFish();

    glutSwapBuffers();
}


void updateBoat()
{
    boatX += 0.35f;
    if (boatX > WIN_W + 90.0f) boatX = -90.0f;

    boatBob += 0.25f * bobDir;
    if (boatBob > 6.0f)  bobDir = -1;
    if (boatBob < -6.0f) bobDir = 1;
}


void updateJump()
{
    if (jumping == 1) {
        jumpT += 0.035f;
        if (jumpT >= 1.0f) {
            jumpT = 0.0f;
            jumping = 0;
            jumpWait = 0;
        }
    }
    else {
        jumpWait++;
        if (jumpWait > 90) {
            jumping = 1;
            jumpT = 0.0f;
        }
    }
}

void updateCrab()
{
    crabX += 0.7f * crabDir;
    if (crabX > 600.0f) crabDir = -1;
    if (crabX < 260.0f) crabDir = 1;

    crabStep += 2.0f * stepDir;
    if (crabStep > 6.0f)  stepDir = -1;
    if (crabStep < -6.0f) stepDir = 1;
}

void update()
{
    updateBoat();
    updateJump();
    updateCrab();
}


void TimerFunction(int value)
{
    update();

    glutPostRedisplay();
    glutTimerFunc(1000 / 60, TimerFunction, 0);
}


void init()
{
    glClearColor(0.90f, 0.95f, 1.00f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WIN_W, 0.0, WIN_H);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize((int)WIN_W, (int)WIN_H);
    glutCreateWindow("The beach: a sunset, waves and a boat");

    init();

    glutDisplayFunc(display);
    glutTimerFunc(1000 / 60, TimerFunction, 0);

    glutMainLoop();
    return 0;
}
