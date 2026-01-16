#include <iostream>
#include<GL/gl.h>
#include <GL/glut.h>
#include <math.h>

float cloudTranslationX = 0.0f;
bool moveClouds = false;
float initialAirplaneX = -55.0f;
float airplaneTranslationX = 0.0f;
bool moveAirplaneRight = false;
float sunTranslationY = 0.0f;
bool moveSunDown = false;
float rotateAngle = 0.0f;
float rotationSpeed = 3.0f;
bool startRotation = false;
bool carsMoving = false;
bool isNightMode = false;

float circleRotateAngle=0.0f;
float carSpeed= 0.0f;
bool isRaining = false;
const int numRaindrops = 500;
float raindropX[numRaindrops];
float raindropY[numRaindrops];
float raindropY2[numRaindrops];

float X = 0.0f;
float Y = 0.0f;
float xrigth=0.0f;
float yright=0.0f;
float shipspeed=0.0f;
int rotatingBridge=0;
int rotateBridge=0;
int isShipMoved=0;
int isBridgeRotateStopped=0;
int isBridgeReversed=0;
bool BridgeRotate=false;
bool isTrafficLightRed = false;
bool carTimerActive = false;
int isShipMoving = 0; // 1 for moving, 0 for stopped
void circle(float radius, float xc, float yc, float r, float g, float b)
{
    glBegin(GL_POLYGON);
for(int i=0;i<200;i++)
        {
            glColor3ub(r,g,b);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=radius;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x+xc,y+yc);
        }
glEnd();
}
void circleL(float radius, float xc, float yc, float r, float g, float b, float angle)
{
    glPushMatrix();
    glRotatef(angle, 0.0f, 0.0f, 1.0f);

    glBegin(GL_LINES);
    for (int i = 0; i < 200; i++)
    {
        glColor3ub(r, g, b);
        float pi = 3.1416;
        float A = (i * 2 * pi) / 200;
        float x = radius * cos(A);
        float y = radius * sin(A);
        glVertex2f(x + xc, y + yc);
    }
    glEnd();

    glPopMatrix();
}
void updateRain(int value) {
    if (isRaining) {
        for (int i = 0; i < numRaindrops; ++i) {
            raindropY[i] -= 0.5f;
            if (raindropY[i] < -30.0f) {
                raindropY[i] = 30.0f;
            }
        }
        glutPostRedisplay();
        glutTimerFunc(16, updateRain, 0);
    }
}
void raindrops() {
    if (!isRaining) {
        return; // Skip drawing raindrops when it's not raining
    }
    glColor3ub(135, 206, 250);
    for (int i = 0; i < numRaindrops; ++i) {
        glBegin(GL_LINE_STRIP);
        glVertex2f(raindropX[i], raindropY[i]);
        glVertex2f(raindropX[i], raindropY[i] - 0.5f); // Length of raindrop line
        glEnd();
    }
}

void resetRain() {
    isRaining = false;
    for (int i = 0; i < numRaindrops; ++i) {
        raindropX[i] = 100.0f;
        raindropY[i] = 100.0f;
    }
}

void skyEvening(){
    glBegin(GL_POLYGON);
    glColor3ub(209, 128, 84);
    glVertex2f(50.0f, 40.0f);
    glColor3ub(122, 212, 240);
    glVertex2f(-50.0f, 40.0f);
    glColor3ub(245, 202, 166);
    glVertex2f(-50.0f, 25.0f);
    glColor3ub(160, 186, 222);
    glVertex2f(50.0f, 25.0f);
    glEnd();
}

void skyNight(){
    glBegin(GL_POLYGON);
    glColor3ub(8, 32, 64);
    glVertex2f(50.0f, 40.0f);
    glColor3ub(50, 54, 59);
    glVertex2f(-50.0f, 40.0f);
    glColor3ub(3, 30, 64);
    glVertex2f(-50.0f, 25.0f);
    glColor3ub(2, 19, 41);
    glVertex2f(50.0f, 25.0f);
    glEnd();
}

void skyMorning(){
    glBegin(GL_POLYGON);
    glColor3ub(216,232,240);
    glVertex2f(50.0f, 40.0f);
    glColor3ub(204,228,240);
    glVertex2f(-50.0f, 40.0f);
    glColor3ub(192,224,240);
    glVertex2f(-50.0f, 25.0f);
    glColor3ub(125,193,227);
    glVertex2f(50.0f, 25.0f);
    glEnd();
}

void skyRain() {
    glBegin(GL_POLYGON);
    glColor3ub(180, 180, 180);  // Light gray color for a rainy sky
    glVertex2f(50.0f, 40.0f);
    glVertex2f(-50.0f, 40.0f);
    glVertex2f(-50.0f, 25.0f);
    glVertex2f(50.0f, 25.0f);
    glEnd();
}

void treeTriangle(float translationX, float translationY) {
    // Trunk (a quadrilateral with gradient colors)
    glBegin(GL_POLYGON);
        if (isNightMode) {
            glColor3ub(35, 25, 20); // Darker version of (71, 50, 41)
        } else {
            glColor3ub(71, 50, 41);
        }
        glVertex2f(-48.0f + translationX, 30.0f + translationY);

        if (isNightMode) {
            glColor3ub(41, 30, 26); // Darker version of (82, 61, 52)
        } else {
            glColor3ub(82, 61, 52);
        }
        glVertex2f(-48.0f + translationX, 31.5f + translationY);

        if (isNightMode) {
            glColor3ub(84, 52, 38); // Darker version of (168, 105, 77)
        } else {
            glColor3ub(168, 105, 77);
        }
        glVertex2f(-48.3f + translationX, 31.5f + translationY);

        if (isNightMode) {
            glColor3ub(95, 58, 42); // Darker version of (191, 117, 84)
        } else {
            glColor3ub(191, 117, 84);
        }
        glVertex2f(-48.3f + translationX, 30.0f + translationY);
    glEnd();

    // Lower triangle (first set of leaves)
    glBegin(GL_TRIANGLES);
        if (isNightMode) {
            glColor3ub(3, 121, 71); // Darker version of (7, 242, 142)
        } else {
            glColor3ub(7, 242, 142);
        }
        glVertex2f(-47.3f + translationX, 31.2f + translationY);

        if (isNightMode) {
            glColor3ub(2, 93, 54); // Darker version of (4, 186, 108)
        } else {
            glColor3ub(4, 186, 108);
        }
        glVertex2f(-48.1f + translationX, 32.5f + translationY);

        if (isNightMode) {
            glColor3ub(2, 67, 39); // Darker version of (5, 135, 79)
        } else {
            glColor3ub(5, 135, 79);
        }
        glVertex2f(-49.0f + translationX, 31.2f + translationY);
    glEnd();

    // Upper triangle (second set of leaves)
    glBegin(GL_TRIANGLES);
        if (isNightMode) {
            glColor3ub(3, 121, 71); // Darker version of (7, 242, 142)
        } else {
            glColor3ub(7, 242, 142);
        }
        glVertex2f(-47.5f + translationX, 32.0f + translationY);

        if (isNightMode) {
            glColor3ub(2, 93, 54); // Darker version of (4, 186, 108)
        } else {
            glColor3ub(4, 186, 108);
        }
        glVertex2f(-48.1f + translationX, 33.3f + translationY);

        if (isNightMode) {
            glColor3ub(2, 67, 39); // Darker version of (5, 135, 79)
        } else {
            glColor3ub(5, 135, 79);
        }
        glVertex2f(-48.8f + translationX, 32.0f + translationY);
    glEnd();
}

void treeCircle(float translationX, float translationY) {
    // Trunk (a quadrilateral with gradient colors)
    glBegin(GL_POLYGON);
        if (isNightMode) {
            glColor3ub(35, 25, 20); // Darker version of (71, 50, 41)
        } else {
            glColor3ub(71, 50, 41);
        }
        glVertex2f(-44.0f + translationX, 30.0f + translationY);

        if (isNightMode) {
            glColor3ub(41, 30, 26); // Darker version of (82, 61, 52)
        } else {
            glColor3ub(82, 61, 52);
        }
        glVertex2f(-44.0f + translationX, 31.5f + translationY);

        if (isNightMode) {
            glColor3ub(84, 52, 38); // Darker version of (168, 105, 77)
        } else {
            glColor3ub(168, 105, 77);
        }
        glVertex2f(-44.3f + translationX, 31.5f + translationY);

        if (isNightMode) {
            glColor3ub(95, 58, 42); // Darker version of (191, 117, 84)
        } else {
            glColor3ub(191, 117, 84);
        }
        glVertex2f(-44.3f + translationX, 30.0f + translationY);
    glEnd();

    // Foliage circles:
    // For the circles, we assume the colors are passed as parameters.
    // Here we choose darker leaf colors if night mode is on.
    if (isNightMode) {
        circle(0.8, -44.15f + translationX, 32.1f + translationY, 2, 123, 73); // Darker version of (5,247,146)
        circle(0.8, -44.25f + translationX, 32.1f + translationY, 2, 116, 68); // Darker version of (5,232,137)
        circle(0.5, -44.15f + translationX, 32.9f + translationY, 2, 123, 73); // Darker version
        circle(0.5, -44.25f + translationX, 32.9f + translationY, 2, 116, 68); // Darker version
    } else {
        circle(0.8, -44.15f + translationX, 32.1f + translationY, 5, 247, 146);
        circle(0.8, -44.25f + translationX, 32.1f + translationY, 5, 232, 137);
        circle(0.5, -44.15f + translationX, 32.9f + translationY, 5, 247, 146);
        circle(0.5, -44.25f + translationX, 32.9f + translationY, 5, 232, 137);
    }
}

void land(){
    // First polygon of land
    glBegin(GL_POLYGON);
        if (isNightMode) {
            glColor3ub(44, 83, 53); // Darker version of (88,166,106)
        } else {
            glColor3ub(88, 166, 106);
        }
        glVertex2f(-45.0f, 25.0f);

        if (isNightMode) {
            glColor3ub(44, 83, 53); // Use same darkened color for uniformity
        } else {
            glColor3ub(88, 166, 106);
        }
        glVertex2f(-45.0f, 27.0f);

        if (isNightMode) {
            glColor3ub(44, 83, 53);
        } else {
            glColor3ub(88, 166, 106);
        }
        glVertex2f(50.0f, 27.0f);

        if (isNightMode) {
            glColor3ub(44, 83, 53);
        } else {
            glColor3ub(88, 166, 106);
        }
        glVertex2f(50.0f, 25.0f);
    glEnd();

    // Second polygon of land (with gradient)
    glBegin(GL_POLYGON);
        if (isNightMode) {
            glColor3ub(44, 83, 53); // Darker version of (88,166,106)
        } else {
            glColor3ub(88, 166, 106);
        }
        glVertex2f(-50.0f, 30.0f);

        if (isNightMode) {
            glColor3ub(1, 125, 29); // Darker version of (2,250,59)
        } else {
            glColor3ub(2, 250, 59);
        }
        glVertex2f(-40.0f, 30.0f);

        if (isNightMode) {
            glColor3ub(50, 79, 57); // Darker version of (101,158,114)
        } else {
            glColor3ub(101, 158, 114);
        }
        glVertex2f(-35.0f, 25.0f);

        if (isNightMode) {
            glColor3ub(22, 58, 31); // Darker version of (45,117,62)
        } else {
            glColor3ub(45, 117, 62);
        }
        glVertex2f(-50.0f, 25.0f);
    glEnd();
}

void river(){
    glBegin(GL_POLYGON);
    if (isNightMode) {
        // Darker colors for night mode
        glColor3ub(10, 70, 90);    // Darker shade for first vertex
        glVertex2f(-50.0f, 25.0f);
        glColor3ub(20, 80, 100);   // Darker shade for second vertex
        glVertex2f(50.0f, 25.0f);
        glColor3ub(50, 100, 120);  // Darker shade for third vertex
        glVertex2f(50.0f, -40.0f);
        glColor3ub(70, 110, 130);  // Darker shade for fourth vertex
        glVertex2f(-50.0f, -40.0f);
    } else {
        // Original colors for day mode
        glColor3ub(17, 109, 130);
        glVertex2f(-50.0f, 25.0f);
        glColor3ub(38, 136, 158);
        glVertex2f(50.0f, 25.0f);
        glColor3ub(101, 181, 199);
        glVertex2f(50.0f, -40.0f);
        glColor3ub(129, 198, 214);
        glVertex2f(-50.0f, -40.0f);
    }
    glEnd();
}

void bridge(){
    //pillar
    glBegin(GL_QUADS);
    glColor3ub(143, 143, 142);
    glVertex2f(-27.0f, -18.0f);
    glVertex2f(-23.0f, -18.0f);
    glVertex2f(-23.0f, -32.0f);
    glVertex2f(-27.0f, -32.0f);
glEnd();
    glBegin(GL_QUADS);
    glColor3ub(106, 108, 109);
    glVertex2f(-27.0f, -18.0f);
    glVertex2f(-30.0f, -18.0f);
    glVertex2f(-30.0f, -31.0f);
    glVertex2f(-27.0f, -32.0f);
glEnd();
    glBegin(GL_QUADS);
    glColor3ub(106, 108, 109);
    glVertex2f(-23.0f, -18.0f);
    glVertex2f(-20.0f, -18.0f);
    glVertex2f(-20.0f, -31.0f);
    glVertex2f(-23.0f, -32.0f);
glEnd();

    glBegin(GL_POLYGON);//road_left
    glColor3ub(71, 71, 71);
    glVertex2f(-50.0f, 0.0f);
    glVertex2f(-20.0f, 0.f);
    glVertex2f(-20.0f, -18.0f);
    glVertex2f(-50.0f, -18.0f);
    glEnd();
    glBegin(GL_POLYGON);//black_left
    glColor3ub(0,0,0);
    glVertex2f(-50.0f, 0.0f);
    glVertex2f(-20.0f, 0.0f);
    glVertex2f(-20.0f, 2.0f);
    glVertex2f(-50.0f, 2.0f);
    glEnd();
    glBegin(GL_POLYGON);//black_left
    glColor3ub(0,0,0);
    glVertex2f(-50.0f, -20.0f);
    glVertex2f(-20.0f, -20.0f);
    glVertex2f(-20.0f, -18.0f);
    glVertex2f(-50.0f, -18.0f);
    glEnd();
    glBegin(GL_LINES);//whiteLine_left
    glColor3ub(255,255,255);
    glVertex2f(-50.0f, -8.25f);
    glVertex2f(-20.0f, -8.25f);
    glEnd();
    glBegin(GL_LINES);//whiteLine_left
    glColor3ub(255,255,255);
    glVertex2f(-50.0f, -8.75f);
    glVertex2f(-20.0f, -8.75f);
    glEnd();
    glBegin(GL_LINES);//yellowLine_left
    glColor3ub(255,255,0);
    glVertex2f(-50.0f, -0.5f);
    glVertex2f(-20.1f, -0.5f);
    glEnd();
    glBegin(GL_LINES);//yellowLine_left
    glColor3ub(255,255,0);
    glVertex2f(-50.0f, -17.4f);
    glVertex2f(-20.1f, -17.4f);
    glEnd();

    // Mirrored code for the right side
    //pillar
    glBegin(GL_QUADS); // Pillar
    glColor3ub(143, 143, 142);
    glVertex2f(27.0f, -18.0f);
    glVertex2f(23.0f, -18.0f);
    glVertex2f(23.0f, -32.0f);
    glVertex2f(27.0f, -32.0f);
glEnd();
    glBegin(GL_QUADS);
    glColor3ub(106, 108, 109);
    glVertex2f(27.0f, -18.0f);
    glVertex2f(30.0f, -18.0f);
    glVertex2f(30.0f, -31.0f);
    glVertex2f(27.0f, -32.0f);
glEnd();
    glBegin(GL_QUADS);
    glColor3ub(106, 108, 109);
    glVertex2f(23.0f, -18.0f);
    glVertex2f(20.0f, -18.0f);
    glVertex2f(20.0f, -31.0f);
    glVertex2f(23.0f, -32.0f);
glEnd();

glBegin(GL_POLYGON); // road_right
    glColor3ub(71, 71, 71);
    glVertex2f(20.0f, 0.0f);
    glVertex2f(50.0f, 0.0f);
    glVertex2f(50.0f, -18.0f);
    glVertex2f(20.0f, -18.0f);
glEnd();

glBegin(GL_POLYGON); // black_right
    glColor3ub(0, 0, 0);
    glVertex2f(20.0f, 0.0f);
    glVertex2f(50.0f, 0.0f);
    glVertex2f(50.0f, 2.0f);
    glVertex2f(20.0f, 2.0f);
glEnd();

glBegin(GL_POLYGON); // black_right
    glColor3ub(0, 0, 0);
    glVertex2f(20.0f, -20.0f);
    glVertex2f(50.0f, -20.0f);
    glVertex2f(50.0f, -18.0f);
    glVertex2f(20.0f, -18.0f);
glEnd();

glBegin(GL_LINES); // whiteLine_right
    glColor3ub(255, 255, 255);
    glVertex2f(20.0f, -8.25f);
    glVertex2f(50.0f, -8.25f);
glEnd();

glBegin(GL_LINES); // whiteLine_right
    glColor3ub(255, 255, 255);
    glVertex2f(20.0f, -8.75f);
    glVertex2f(50.0f, -8.75f);
glEnd();

glBegin(GL_LINES); // yellowLine_right
    glColor3ub(255, 255, 0);
    glVertex2f(20.1f, -0.5f);
    glVertex2f(50.0f, -0.5f);
glEnd();

glBegin(GL_LINES); // yellowLine_right
    glColor3ub(255, 255, 0);
    glVertex2f(20.1f, -17.4f);
    glVertex2f(50.0f, -17.4f);
glEnd();
}

void rotationBridgeRight(){
    //Bridge line(down)....
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(82, 55, 43);
    glVertex2f(0.0f+xrigth, -19.9f+yright);
    glVertex2f(0.0f+xrigth, -21.0f+yright);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(82, 55, 43);
    glVertex2f(22.0f+xrigth, -23.0f+yright);
    glVertex2f(0.0f+xrigth, -21.0f+yright);
    glEnd();
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(0.0f+xrigth, -19.9f+yright);
    glVertex2f(3.0f+xrigth, -21.2f+yright);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(6.0f+xrigth, -19.9f+yright);
    glVertex2f(9.0f+xrigth, -21.6f+yright);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(12.0f+xrigth, -19.9f+yright);
    glVertex2f(9.0f+xrigth, -21.6f+yright);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(12.0f+xrigth, -19.9f+yright);
    glVertex2f(15.0f+xrigth, -22.1f+yright);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(18.0f+xrigth, -19.9f+yright);
    glVertex2f(15.0f+xrigth, -22.1f+yright);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(18.0f+xrigth, -19.9f+yright);
    glVertex2f(21.0f+xrigth, -22.5f+yright);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(6.0f+xrigth, -19.9f+yright);
    glVertex2f(3.0f+xrigth, -21.2f+yright);
    glEnd();
    glLineWidth(1.0f);

    glBegin(GL_POLYGON);//road Right
    glColor3ub(71, 71, 71);
    glVertex2f(0.0f+xrigth, 0.0f+yright);
    glVertex2f(20.0f, 0.0f);
    glVertex2f(20.0f, -18.0f);
    glVertex2f(0.0f+xrigth, -18.0f+yright);
    glEnd();

    glBegin(GL_POLYGON);//black Right
    glColor3ub(0,0,0);
    glVertex2f(0.0f+xrigth, 0.0f+yright);
    glVertex2f(0.0f+xrigth, 2.0f+yright);
    glVertex2f(20.0f, 2.0f);
    glVertex2f(20.0f, 0.0f);
    glEnd();

    glBegin(GL_POLYGON);//black Right
    glColor3ub(0,0,0);
    glVertex2f(0.0f+xrigth, -18.0f+yright);
    glVertex2f(0.0f+xrigth, -20.0f+yright);
    glVertex2f(20.0f, -20.0f);
    glVertex2f(20.0f, -18.0f);
    glEnd();

    glBegin(GL_LINES);//whiteLine Right
    glColor3ub(255,255,255);
    glVertex2f(0.0f+xrigth, -8.75f+yright);
    glVertex2f(20.0f, -8.75f);
    glEnd();

    glBegin(GL_LINES);//whiteLine Right
    glColor3ub(255,255,255);
    glVertex2f(0.0f+xrigth, -8.25f+yright);
    glVertex2f(20.0f, -8.25f);
    glEnd();

    glBegin(GL_LINES);//yellowLine Right
    glColor3ub(255,255,0);
    glVertex2f(0.1f+xrigth, -0.5f+yright);
    glVertex2f(20.1f, -0.5f);
    glEnd();

    glBegin(GL_LINES);//yellowLine Right
    glColor3ub(255,255,0);
    glVertex2f(0.1f+xrigth, -17.4f+yright);
    glVertex2f(20.1f, -17.4f);
    glEnd();
}

void rotatingBridgeLeft(){
//All ARe for pilar Stand..........
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(82, 55, 43);
    glVertex2f(0.0f+X, -19.9f+Y);
    glVertex2f(0.0f+X, -21.0f+Y);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(82, 55, 43);
    glVertex2f(-22.0f+X, -23.0f+Y);
    glVertex2f(0.0f+X, -21.0f+Y);
    glEnd();

    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(0.0f+X, -19.9f+Y);
    glVertex2f(-3.0f+X, -21.2f+Y);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(-6.0f+X, -19.9f+Y);
    glVertex2f(-3.0f+X, -21.2f+Y);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(-6.0f+X, -19.9f+Y);
    glVertex2f(-9.0f+X, -21.6f+Y);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(-12.0f+X, -19.9f+Y);
    glVertex2f(-9.0f+X, -21.6f+Y);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(-12.0f+X, -19.9f+Y);
    glVertex2f(-15.0f+X, -22.1f+Y);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(-18.0f+X, -19.9f+Y);
    glVertex2f(-15.0f+X,-22.1f+Y);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(102, 68, 53);
    glVertex2f(-18.0f+X, -19.9f+Y);
    glVertex2f(-21.0f+X, -22.5f+Y);
    glEnd();
    glLineWidth(1.0f);

    glBegin(GL_POLYGON);//road left
    glColor3ub(71, 71, 71);
    glVertex2f(-20.0f, 0.0f);
    glVertex2f(-20.0f, -18.0f);
    glVertex2f(0.0f+X, -18.0f+Y);
    glVertex2f(0.0f+X, 0.0f+Y);
    glEnd();

    glBegin(GL_POLYGON);//black left
    glColor3ub(0,0,0);
    glVertex2f(-20.0f, 0.0f);
    glVertex2f(-20.0f, 2.0f);
    glVertex2f(0.0f+X, 2.0f+Y);
    glVertex2f(0.0f+X, 0.0f+Y);
    glEnd();

    glBegin(GL_POLYGON);//black left
    glColor3ub(0,0,0);
    glVertex2f(-20.0f, -18.0f);
    glVertex2f(-20.0f, -20.0f);
    glVertex2f(0.0f+X, -20.0f+Y);
    glVertex2f(0.0f+X, -18.0f+Y);
    glEnd();

    glBegin(GL_LINES);//whiteLine left
    glColor3ub(255,255,255);
    glVertex2f(-20.0f, -8.75f);
    glVertex2f(0.0f+X, -8.75f+Y);
    glEnd();

    glBegin(GL_LINES);//whiteLine left
    glColor3ub(255,255,255);
    glVertex2f(-20.0f, -8.25f);
    glVertex2f(0.0f+X, -8.25f+Y);
    glEnd();

    glBegin(GL_LINES);//yellowLine left
    glColor3ub(255,255,0);
    glVertex2f(-20.1f, -0.5f);
    glVertex2f(0.1f+X, -0.5f+Y);
    glEnd();

    glBegin(GL_LINES);//yellowLine left
    glColor3ub(255,255,0);
    glVertex2f(-20.1f, -17.4f);
    glVertex2f(0.1f+X, -17.4f+Y);
    glEnd();
}

// Sample Mountain Function
void mountain(float translationX, float translationY) {
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(50, 50, 50);   // Darker mountain color for night
    } else {
        glColor3ub(120, 120, 120); // Lighter mountain color for day
    }
    glVertex2f(-22.0f + translationX, 25.0f + translationY);
    glVertex2f(-29.0f + translationX, 35.0f + translationY);
    glVertex2f(-35.0f + translationX, 25.0f + translationY);
    glEnd();
}

void windmillBlades(float translationX, float translationY)
{
    glPushMatrix();
    // Translate to the rotation point.
    glTranslatef(-14.9f + translationX, 34.0f + translationY, 0.0f);

    if (startRotation)
    {
        glRotatef(rotateAngle, 0.0f, 0.0f, 1.0f);
    }

    // Translate back.
    glTranslatef(14.9f - translationX, -34.0f - translationY, 0.0f);

    // Choose color based on mode.
    GLuint bladeR, bladeG, bladeB;
    if (isNightMode) {
        bladeR = 80; bladeG = 80; bladeB = 80; // Darker shade
    } else {
        bladeR = 151; bladeG = 153; bladeB = 151;
    }

    glBegin(GL_TRIANGLES);
      glColor3ub(bladeR, bladeG, bladeB);
      glVertex2f(-14.9f + translationX, 34.0f + translationY);
      glVertex2f(-17.0f + translationX, 37.0f + translationY);
      glVertex2f(-17.5f + translationX, 36.2f + translationY);
    glEnd();

    glBegin(GL_TRIANGLES);
      glColor3ub(bladeR, bladeG, bladeB);
      glVertex2f(-14.9f + translationX, 34.0f + translationY);
      glVertex2f(-12.0f + translationX, 37.0f + translationY);
      glVertex2f(-12.5f + translationX, 37.5f + translationY);
    glEnd();

    glBegin(GL_TRIANGLES);
      glColor3ub(bladeR, bladeG, bladeB);
      glVertex2f(-14.9f + translationX, 34.0f + translationY);
      glVertex2f(-14.1f + translationX, 30.0f + translationY);
      glVertex2f(-13.7f + translationX, 30.5f + translationY);
    glEnd();

    glPopMatrix();
}

void windmill(float translationX, float translationY){
    GLuint millR, millG, millB;
    if (isNightMode) {
        millR = 80; millG = 80; millB = 80;
    } else {
        millR = 151; millG = 153; millB = 151;
    }

    // Windmill stand
    glBegin(GL_POLYGON);
      glColor3ub(millR, millG, millB);
      glVertex2f(-15.0f + translationX, 25.0f + translationY);
      glVertex2f(-15.0f + translationX, 34.0f + translationY);
      glVertex2f(-14.8f + translationX, 34.0f + translationY);
      glVertex2f(-14.8f + translationX, 25.0f + translationY);
    glEnd();

    // Windmill center (circle)
    if (isNightMode) {
        circle(0.3, -14.9f + translationX, 34.0f + translationY, 120, 120, 120);
    } else {
        circle(0.3, -14.9f + translationX, 34.0f + translationY, 184, 186, 184);
    }

    // Draw the blades. They use the same translation values as before.
    windmillBlades(0.0f, 0.0f);
    windmillBlades(20.0f, 0.0f);
}

void grass(float translationX, float translationY){
    // For grass, we use a darker green at night.
    if (isNightMode) {
        circle(2.0, 45.0f + translationX, 28.0f + translationY, 20, 40, 20);
        circle(1.5, 42.5f + translationX, 27.5f + translationY, 20, 40, 20);
        circle(1.5, 47.5f + translationX, 27.5f + translationY, 20, 40, 20);
        circle(1.0, 41.0f + translationX, 27.0f + translationY, 20, 40, 20);
        circle(1.0, 49.0f + translationX, 27.0f + translationY, 20, 40, 20);
    } else {
        circle(2.0, 45.0f + translationX, 28.0f + translationY, 35, 69, 35);
        circle(1.5, 42.5f + translationX, 27.5f + translationY, 35, 69, 35);
        circle(1.5, 47.5f + translationX, 27.5f + translationY, 35, 69, 35);
        circle(1.0, 41.0f + translationX, 27.0f + translationY, 35, 69, 35);
        circle(1.0, 49.0f + translationX, 27.0f + translationY, 35, 69, 35);
    }
}

void cloud(float translationX, float translationY){
    // For clouds, we use a slightly darker (grayer) white in night mode.
    if (isNightMode) {
        circle(0.6, 45.0f + translationX, 35.0f + translationY, 200, 200, 200);
        circle(0.6, 45.0f + translationX, 34.2f + translationY, 200, 200, 200);
        circle(0.6, 43.8f + translationX, 35.0f + translationY, 200, 200, 200);
        circle(0.6, 43.8f + translationX, 34.2f + translationY, 200, 200, 200);
        circle(0.6, 43.0f + translationX, 34.6f + translationY, 200, 200, 200);
        circle(0.6, 46.0f + translationX, 34.6f + translationY, 200, 200, 200);
        circle(0.6, 44.0f + translationX, 34.6f + translationY, 200, 200, 200);
    } else {
        circle(0.6, 45.0f + translationX, 35.0f + translationY, 255, 255, 255);
        circle(0.6, 45.0f + translationX, 34.2f + translationY, 255, 255, 255);
        circle(0.6, 43.8f + translationX, 35.0f + translationY, 255, 255, 255);
        circle(0.6, 43.8f + translationX, 34.2f + translationY, 255, 255, 255);
        circle(0.6, 43.0f + translationX, 34.6f + translationY, 255, 255, 255);
        circle(0.6, 46.0f + translationX, 34.6f + translationY, 255, 255, 255);
        circle(0.6, 44.0f + translationX, 34.6f + translationY, 255, 255, 255);
    }
}

void sun(float translationX, float translationY)
{
    circle(1.5, 43.7 + translationX, 36.0f + translationY, 252, 252, 3);
}

void airplane(float translationX, float translationY) {
    // First triangle (nose or top detail)
    glBegin(GL_TRIANGLES);
        if (isNightMode)
            glColor3ub(70, 90, 90);       // Darker version of (112,144,145)
        else
            glColor3ub(112, 144, 145);
        glVertex2f(22.8f + translationX, 38.0f + translationY);
        glVertex2f(22.0f + translationX, 38.0f + translationY);
        glVertex2f(20.5f + translationX, 40.0f + translationY);
    glEnd();

    // Main body (Polygon with gradient colors)
    glBegin(GL_POLYGON);
        // Vertex 1
        if (isNightMode)
            glColor3ub(70, 90, 90);        // Darker version of (112,144,145)
        else
            glColor3ub(112, 144, 145);
        glVertex2f(20.0f + translationX, 37.0f + translationY);

        // Vertex 2
        if (isNightMode)
            glColor3ub(110, 130, 130);      // Darker version of (147,173,173)
        else
            glColor3ub(147, 173, 173);
        glVertex2f(20.0f + translationX, 38.5f + translationY);

        // Vertex 3
        if (isNightMode)
            glColor3ub(130, 160, 160);      // Darker version of (169,196,196)
        else
            glColor3ub(169, 196, 196);
        glVertex2f(23.0f + translationX, 38.5f + translationY);

        // Vertex 4
        if (isNightMode)
            glColor3ub(140, 170, 170);      // Darker version of (186,212,212)
        else
            glColor3ub(186, 212, 212);
        glVertex2f(23.0f + translationX, 37.0f + translationY);
    glEnd();

    // Right wing (Triangle)
    glBegin(GL_TRIANGLES);
        if (isNightMode)
            glColor3ub(130, 160, 160);      // Darker version of (169,196,196)
        else
            glColor3ub(169, 196, 196);
        glVertex2f(23.0f + translationX, 37.0f + translationY);

        if (isNightMode)
            glColor3ub(140, 170, 170);      // Darker version of (186,212,212)
        else
            glColor3ub(186, 212, 212);
        glVertex2f(23.0f + translationX, 38.5f + translationY);

        if (isNightMode)
            glColor3ub(130, 160, 160);
        else
            glColor3ub(169, 196, 196);
        glVertex2f(24.7f + translationX, 37.0f + translationY);
    glEnd();

    // Horizontal line detail across the fuselage
    glBegin(GL_LINES);
        if (isNightMode)
            glColor3ub(140, 50, 45);       // Darker version of (196,76,65)
        else
            glColor3ub(196, 76, 65);
        glVertex2f(20.0f + translationX, 37.35f + translationY);
        glVertex2f(24.2f + translationX, 37.35f + translationY);
    glEnd();

    // Left wing or lower detail (Triangle)
    glBegin(GL_TRIANGLES);
        if (isNightMode)
            glColor3ub(70, 90, 90);       // Darker version of (112,144,145)
        else
            glColor3ub(112, 144, 145);
        glVertex2f(22.8f + translationX, 37.2f + translationY);
        glVertex2f(22.3f + translationX, 37.7f + translationY);
        glVertex2f(20.3f + translationX, 35.2f + translationY);
    glEnd();

    // Small triangle detail (originally white, becomes yellow at night)
    glBegin(GL_TRIANGLES);
        if (isNightMode)
            glColor3ub(255, 255, 0);       // Yellow instead of white
        else
            glColor3ub(255, 255, 255);
        glVertex2f(23.0f + translationX, 37.5f + translationY);
        glVertex2f(23.0f + translationX, 38.2f + translationY);
        glVertex2f(23.7f + translationX, 37.5f + translationY);
    glEnd();

    // Left wing (Triangle)
    glBegin(GL_TRIANGLES);
        if (isNightMode)
            glColor3ub(70, 90, 90);
        else
            glColor3ub(112, 144, 145);
        glVertex2f(20.0f + translationX, 37.0f + translationY);
        glVertex2f(20.0f + translationX, 38.5f + translationY);
        glVertex2f(18.8f + translationX, 39.5f + translationY);
    glEnd();
}

void ship(float translationX, float translationY) {
    // Hull, main body (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(150, 120, 80);  // Darker version of (204, 157, 110)
      } else {
          glColor3ub(204, 157, 110);
      }
      glVertex2f(-13.5f + translationX, 21.0f + translationY);
      glVertex2f(-12.0f + translationX, 10.0f + translationY);
      glVertex2f(-6.3f + translationX, 11.5f + translationY);
      glVertex2f(-9.0f + translationX, 21.0f + translationY);
    glEnd();

    // Lower hull (Triangle)
    glBegin(GL_TRIANGLES);
      if (isNightMode) {
          glColor3ub(150, 120, 80);
      } else {
          glColor3ub(204, 157, 110);
      }
      glVertex2f(-12.0f + translationX, 10.0f + translationY);
      glVertex2f(-6.3f + translationX, 11.5f + translationY);
      glVertex2f(-7.0f + translationX, 7.0f + translationY);
    glEnd();

    // Upper deck or cabin (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(180, 140, 100);  // Darker version of (232, 181, 130)
      } else {
          glColor3ub(232, 181, 130);
      }
      glVertex2f(-12.8f + translationX, 21.7f + translationY);
      glVertex2f(-12.3f + translationX, 14.0f + translationY);
      glVertex2f(-7.0f + translationX, 15.0f + translationY);
      glVertex2f(-9.0f + translationX, 21.7f + translationY);
    glEnd();

    // Superstructure (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(180, 140, 100);
      } else {
          glColor3ub(232, 181, 130);
      }
      glVertex2f(-12.0f + translationX, 23.0f + translationY);
      glVertex2f(-9.0f + translationX, 23.5f + translationY);
      glVertex2f(-8.0f + translationX, 18.5f + translationY);
      glVertex2f(-11.0f + translationX, 18.0f + translationY);
    glEnd();

    // Detail on the superstructure (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(150, 120, 80);  // Darker version of (204, 157, 110)
      } else {
          glColor3ub(204, 157, 110);
      }
      glVertex2f(-8.0f + translationX, 18.5f + translationY);
      glVertex2f(-11.0f + translationX, 18.0f + translationY);
      glVertex2f(-11.0f + translationX, 17.2f + translationY);
      glVertex2f(-8.0f + translationX, 17.7f + translationY);
    glEnd();

    // Metal panel detail (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(160, 160, 160);  // Darker version of (219, 218, 217)
      } else {
          glColor3ub(219, 218, 217);
      }
      glVertex2f(-11.8f + translationX, 22.4f + translationY);
      glVertex2f(-12.0f + translationX, 20.0f + translationY);
      glVertex2f(-11.5f + translationX, 15.5f + translationY);
      glVertex2f(-10.9f + translationX, 18.2f + translationY);
    glEnd();

    // Windows (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(200, 200, 200);  // Dimmed white instead of pure white
      } else {
          glColor3ub(255, 255, 255);
      }
      glVertex2f(-11.2f + translationX, 17.2f + translationY);
      glVertex2f(-11.5f + translationX, 15.5f + translationY);
      glVertex2f(-7.8f + translationX, 16.0f + translationY);
      glVertex2f(-8.0f + translationX, 17.7f + translationY);
    glEnd();

    // Window frames or accents (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(255, 215, 0);  // Darker version of (30, 42, 87)
      } else {
          glColor3ub(30, 42, 87);
      }
      glVertex2f(-8.0f + translationX, 17.7f + translationY);
      glVertex2f(-11.0f + translationX, 17.2f + translationY);
      glVertex2f(-10.9f + translationX, 16.2f + translationY);
      glVertex2f(-8.3f + translationX, 16.6f + translationY);
    glEnd();

    // Additional white detail (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(200, 200, 200);
      } else {
          glColor3ub(255, 255, 255);
      }
      glVertex2f(-6.9f + translationX, 13.4f + translationY);
      glVertex2f(-6.5f + translationX, 12.0f + translationY);
      glVertex2f(-12.0f + translationX, 11.0f + translationY);
      glVertex2f(-12.0f + translationX, 12.3f + translationY);
    glEnd();

    // More metal panel detail (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(160, 160, 160);
      } else {
          glColor3ub(219, 218, 217);
      }
      glVertex2f(-7.5f + translationX, 14.8f + translationY);
      glVertex2f(-7.0f + translationX, 13.4f + translationY);
      glVertex2f(-12.0f + translationX, 12.3f + translationY);
      glVertex2f(-11.8f + translationX, 13.9f + translationY);
    glEnd();

    // Additional window accent (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(255,215,0);
      } else {
          glColor3ub(30, 42, 87);
      }
      glVertex2f(-7.4f + translationX, 14.7f + translationY);
      glVertex2f(-7.2f + translationX, 13.5f + translationY);
      glVertex2f(-11.7f + translationX, 12.5f + translationY);
      glVertex2f(-11.7f + translationX, 13.8f + translationY);
    glEnd();

    // Front lower detail, hull extension (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(100, 70, 40);  // Darker version of (138, 102, 66)
      } else {
          glColor3ub(138, 102, 66);
      }
      glVertex2f(-13.5f + translationX, 21.0f + translationY);
      glVertex2f(-12.0f + translationX, 10.0f + translationY);
      glVertex2f(-12.5f + translationX, 9.0f + translationY);
      glVertex2f(-13.2f + translationX, 12.5f + translationY);
    glEnd();

    // Mid-hull extension (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(100, 70, 40);
      } else {
          glColor3ub(138, 102, 66);
      }
      glVertex2f(-12.0f + translationX, 10.0f + translationY);
      glVertex2f(-12.5f + translationX, 9.0f + translationY);
      glVertex2f(-6.8f + translationX, 5.9f + translationY);
      glVertex2f(-7.0f + translationX, 7.0f + translationY);
    glEnd();

    // Front bow extension (Polygon)
    glBegin(GL_POLYGON);
      if (isNightMode) {
          glColor3ub(100, 70, 40);
      } else {
          glColor3ub(138, 102, 66);
      }
      glVertex2f(-6.8f + translationX, 5.9f + translationY);
      glVertex2f(-7.0f + translationX, 7.0f + translationY);
      glVertex2f(-6.4f + translationX, 11.0f + translationY);
      glVertex2f(-6.3f + translationX, 11.5f + translationY);
    glEnd();

    // Decorative white lines (Line segments)
    glBegin(GL_LINES);
      if (isNightMode) {
          glColor3ub(200, 200, 200);
      } else {
          glColor3ub(255, 255, 255);
      }
      glVertex2f(-7.0f + translationX, 7.0f + translationY);
      glVertex2f(-7.2f + translationX, 7.8f + translationY);
    glEnd();

    glBegin(GL_LINES);
      if (isNightMode) {
          glColor3ub(200, 200, 200);
      } else {
          glColor3ub(255, 255, 255);
      }
      glVertex2f(-12.0f + translationX, 10.0f + translationY);
      glVertex2f(-12.0f + translationX, 10.8f + translationY);
    glEnd();

    glBegin(GL_LINES);
      if (isNightMode) {
          glColor3ub(200, 200, 200);
      } else {
          glColor3ub(255, 255, 255);
      }
      glVertex2f(-7.2f + translationX, 7.8f + translationY);
      glVertex2f(-12.0f + translationX, 10.8f + translationY);
    glEnd();

    glBegin(GL_LINES);
      if (isNightMode) {
          glColor3ub(200, 200, 200);
      } else {
          glColor3ub(255, 255, 255);
      }
      glVertex2f(-7.2f + translationX, 7.8f + translationY);
      glVertex2f(-6.3f + translationX, 11.5f + translationY);
    glEnd();
}

void trafficLight(float translationX, float translationY){
    glBegin(GL_POLYGON);
    glColor3ub(33, 30, 27);
    glVertex2f(-20.0f + translationX, 0.0f + translationY);
    glVertex2f(-21.0f + translationX, 0.0f + translationY);
    glColor3ub(54, 49, 45);
    glVertex2f(-21.0f + translationX, 10.0f + translationY);
    glVertex2f(-20.0f + translationX, 10.0f + translationY);
    glEnd();
    circle(0.3, -20.5 + translationX, 9.0 + translationY, 255,0,0);
    circle(0.3, -20.5 + translationX, 8.0 + translationY, 0,255,0);
     if (isTrafficLightRed) {
        circle(0.3, -20.5 + translationX, 9.0 + translationY, 0, 0, 0);  // Black circle
        circle(0.3, -20.5 + translationX, 8.0 + translationY, 255, 0, 0);  // Red circle
    } else {
        circle(0.3, -20.5 + translationX, 9.0 + translationY, 0, 255, 0);  // Green circle
        circle(0.3, -20.5 + translationX, 8.0 + translationY, 0, 0, 0);  // Black circle
    }
}

void streetLamp(float translationX, float translationY){
    glBegin(GL_POLYGON);
    glColor3ub(33, 30, 27);
    glVertex2f(-20.0f + translationX, 0.0f + translationY);
    glVertex2f(-20.5f + translationX, 0.0f + translationY);
    glColor3ub(54, 49, 45);
    glVertex2f(-20.5f + translationX, 11.0f + translationY);
    glVertex2f(-20.0f + translationX, 11.0f + translationY);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(33, 30, 27);
    glVertex2f(-20.0f + translationX, 11.0f + translationY);
    glVertex2f(-20.5f + translationX, 11.0f + translationY);
    glColor3ub(54, 49, 45);
    glVertex2f(-19.2f + translationX, 9.0f + translationY);
    glVertex2f(-18.7f + translationX, 9.3f + translationY);
    glEnd();
    glBegin(GL_LINES);
    glColor3ub(247, 143, 7);
    glVertex2f(-19.2f + translationX, 9.0f + translationY);
    glVertex2f(-20.5f + translationX, 11.0f + translationY);
    glEnd();
}

void car(float translationX, float translationY) {
    // Main body
     glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(81, 36, 52);  // Darker body color for night
    } else {
        glColor3ub(163, 72, 104);
    }
    glVertex2f(19.0f + translationX, 1.5f + translationY);
    glVertex2f(17.0f + translationX, 1.2f + translationY);
    glVertex2f(17.0f + translationX, -2.0f + translationY);
    glVertex2f(27.5f + translationX, -2.0f + translationY);
    glVertex2f(27.25f + translationX, 1.2f + translationY);
    glVertex2f(26.0f + translationX, 1.5f + translationY);
    glEnd();

    // Upper section (e.g., windshield/roof)
    glBegin(GL_POLYGON);
    if (isNightMode) {
        // Change window color to yellow in night mode (light turned on)
        glColor3ub(255, 255, 102);  // A warm yellow
    } else {
        glColor3ub(156, 224, 247);
    }

    glVertex2f(20.0f + translationX, 3.0f + translationY);
    glVertex2f(19.0f + translationX, 1.5f + translationY);
    glVertex2f(19.7f + translationX, -1.9f + translationY);
    glVertex2f(26.8f + translationX, -1.4f + translationY);
    glVertex2f(26.0f + translationX, 1.5f + translationY);
    glEnd();

    // First diagonal line detail
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(81, 32, 49);  // Darker version of (163, 64, 99)
    } else {
        glColor3ub(163, 64, 99);
    }

    glVertex2f(21.0f + translationX, 0.0f + translationY);
    glVertex2f(19.7f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 1
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(81, 32, 49);
    } else {
        glColor3ub(163, 64, 99);
    }
    glVertex2f(23.0f + translationX, 0.0f + translationY);
    glVertex2f(23.0f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 2
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(81, 32, 49);
    } else {
        glColor3ub(163, 64, 99);
    }

    glVertex2f(25.7f + translationX, 0.0f + translationY);
    glVertex2f(25.7f + translationX, -2.0f + translationY);
    glEnd();

    // Second diagonal line detail
    glLineWidth(5.0f);
   if (isNightMode) {
        glColor3ub(81, 32, 49);
    } else {
        glColor3ub(163, 64, 99);
    }

    glVertex2f(25.9f + translationX, 0.0f + translationY);
    glVertex2f(26.8f + translationX, -1.8f + translationY);
    glEnd();

    // Front window (or detail polygon) – becomes yellow in night mode
    glLineWidth(1.0f);
    glBegin(GL_POLYGON);
   if (isNightMode) {
        glColor3ub(81, 36, 52);
    } else {
        glColor3ub(163, 72, 104);
    }

    glVertex2f(21.0f + translationX, 0.0f + translationY);
    glVertex2f(26.0f + translationX, 0.0f + translationY);
    glVertex2f(25.0f + translationX, 3.0f + translationY);
    glVertex2f(20.0f + translationX, 3.0f + translationY);
    glEnd();


    // Base of the car
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(81, 32, 49);  // Darker version of (163, 64, 99)
    } else {
        glColor3ub(163, 64, 99);
    }

    glVertex2f(17.0f + translationX, -2.0f + translationY);
    glVertex2f(27.5f + translationX, -2.0f + translationY);
    glVertex2f(27.5f + translationX, -4.0f + translationY);
    glVertex2f(17.5f + translationX, -4.0f + translationY);
    glEnd();

    // Wheels – remain unchanged (black rims with white highlights)
    circle(1.0, 20.0f + translationX, -4.0f + translationY, 0, 0, 0);
    circle(1.0, 25.3f + translationX, -4.0f + translationY, 0, 0, 0);
    circleL(0.5, 20.0f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circleL(0.5, 25.3f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circle(0.3, 20.0f + translationX, -4.0f + translationY, 255, 255, 255);
    circle(0.3, 25.3f + translationX, -4.0f + translationY, 255, 255, 255);
}

void car2(float translationX, float translationY) {
    // Main body
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(19, 89, 70);   // Darker green for night
    } else {
        glColor3ub(39, 179, 141);
    }

    glVertex2f(19.0f + translationX, 1.5f + translationY);
    glVertex2f(17.0f + translationX, 1.2f + translationY);
    glVertex2f(17.0f + translationX, -2.0f + translationY);
    glVertex2f(27.5f + translationX, -2.0f + translationY);
    glVertex2f(27.25f + translationX, 1.2f + translationY);
    glVertex2f(26.0f + translationX, 1.5f + translationY);
    glEnd();

    // Upper section (windshield/roof)
    glBegin(GL_POLYGON);
    if (isNightMode) {
        // Change window color to yellow in night mode (light turned on)
        glColor3ub(255, 255, 102);  // A warm yellow
    } else {
        glColor3ub(156, 224, 247);
    }

    glVertex2f(20.0f + translationX, 3.0f + translationY);
    glVertex2f(19.0f + translationX, 1.5f + translationY);
    glVertex2f(19.7f + translationX, -1.9f + translationY);
    glVertex2f(26.8f + translationX, -1.4f + translationY);
    glVertex2f(26.0f + translationX, 1.5f + translationY);
    glEnd();

    // First diagonal line detail
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(19, 89, 70);  // Darker, matching the main body for night
    } else {
        glColor3ub(39, 179, 141);
    }

    glVertex2f(21.0f + translationX, 0.0f + translationY);
    glVertex2f(19.7f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 1
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(23.0f + translationX, 0.0f + translationY);
    glVertex2f(23.0f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 2
    glLineWidth(4.0f);
    glBegin(GL_LINES);
     if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }

    glVertex2f(25.7f + translationX, 0.0f + translationY);
    glVertex2f(25.7f + translationX, -2.0f + translationY);
    glEnd();

    // Second diagonal line detail
    glLineWidth(5.0f);
    glBegin(GL_LINES);
     if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }

    glVertex2f(25.9f + translationX, 0.0f + translationY);
    glVertex2f(26.8f + translationX, -1.8f + translationY);
    glEnd();

    // Front window (or detail polygon) – becomes yellow in night mode
    glLineWidth(1.0f);
    glBegin(GL_POLYGON);
     if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(21.0f + translationX, 0.0f + translationY);
    glVertex2f(26.0f + translationX, 0.0f + translationY);
    glVertex2f(25.0f + translationX, 3.0f + translationY);
    glVertex2f(20.0f + translationX, 3.0f + translationY);
    glEnd();

    // Base of the car
    glBegin(GL_POLYGON);
     if (isNightMode) {
        // Darker version of (113, 201, 177)
        glColor3ub(56, 100, 88);
    } else {
        glColor3ub(113, 201, 177);
    }
    glVertex2f(17.0f + translationX, -2.0f + translationY);
    glVertex2f(27.5f + translationX, -2.0f + translationY);
    glVertex2f(27.5f + translationX, -4.0f + translationY);
    glVertex2f(17.5f + translationX, -4.0f + translationY);
    glEnd();

    // Wheels – remain unchanged
    circle(1.0, 20.0f + translationX, -4.0f + translationY, 0, 0, 0);
    circle(1.0, 25.3f + translationX, -4.0f + translationY, 0, 0, 0);
    circleL(0.5, 20.0f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circleL(0.5, 25.3f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circle(0.3, 20.0f + translationX, -4.0f + translationY, 255, 255, 255);
    circle(0.3, 25.3f + translationX, -4.0f + translationY, 255, 255, 255);
}

void mirrorCar(float translationX, float translationY) {
    // Main body of the car
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(81, 36, 52);  // Darker body color for night
    } else {
        glColor3ub(163, 72, 104);
    }
    glVertex2f(-19.0f + translationX, 1.5f + translationY);
    glVertex2f(-17.0f + translationX, 1.2f + translationY);
    glVertex2f(-17.0f + translationX, -2.0f + translationY);
    glVertex2f(-27.5f + translationX, -2.0f + translationY);
    glVertex2f(-27.25f + translationX, 1.2f + translationY);
    glVertex2f(-26.0f + translationX, 1.5f + translationY);
    glEnd();

    // Upper section (e.g., windshield/roof)
    glBegin(GL_POLYGON);
    if (isNightMode) {
        // Change window color to yellow in night mode (light turned on)
        glColor3ub(255, 255, 102);  // A warm yellow
    } else {
        glColor3ub(156, 224, 247);
    }
    glVertex2f(-20.0f + translationX, 3.0f + translationY);
    glVertex2f(-19.0f + translationX, 1.5f + translationY);
    glVertex2f(-19.7f + translationX, -1.9f + translationY);
    glVertex2f(-26.8f + translationX, -1.4f + translationY);
    glVertex2f(-26.0f + translationX, 1.5f + translationY);
    glEnd();

    // Diagonal line detail 1
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(81, 32, 49);  // Darker version of (163, 64, 99)
    } else {
        glColor3ub(163, 64, 99);
    }
    glVertex2f(-21.0f + translationX, 0.0f + translationY);
    glVertex2f(-19.7f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 1
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(81, 32, 49);
    } else {
        glColor3ub(163, 64, 99);
    }
    glVertex2f(-23.0f + translationX, 0.0f + translationY);
    glVertex2f(-23.0f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 2
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(81, 32, 49);
    } else {
        glColor3ub(163, 64, 99);
    }
    glVertex2f(-25.7f + translationX, 0.0f + translationY);
    glVertex2f(-25.7f + translationX, -2.0f + translationY);
    glEnd();

    // Diagonal line detail 2
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(81, 32, 49);
    } else {
        glColor3ub(163, 64, 99);
    }
    glVertex2f(-25.9f + translationX, 0.0f + translationY);
    glVertex2f(-26.8f + translationX, -1.8f + translationY);
    glEnd();

    // Front detail polygon (e.g., front window) remains the same
    glLineWidth(1.0f);
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(81, 36, 52);
    } else {
        glColor3ub(163, 72, 104);
    }
    glVertex2f(-21.0f + translationX, 0.0f + translationY);
    glVertex2f(-26.0f + translationX, 0.0f + translationY);
    glVertex2f(-25.0f + translationX, 3.0f + translationY);
    glVertex2f(-20.0f + translationX, 3.0f + translationY);
    glEnd();

    // Base of the car
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(81, 32, 49);  // Darker version of (163, 64, 99)
    } else {
        glColor3ub(163, 64, 99);
    }
    glVertex2f(-17.0f + translationX, -2.0f + translationY);
    glVertex2f(-27.5f + translationX, -2.0f + translationY);
    glVertex2f(-27.5f + translationX, -4.0f + translationY);
    glVertex2f(-17.5f + translationX, -4.0f + translationY);
    glEnd();

    // Wheels (remain unchanged)
    circle(1.0, -20.0f + translationX, -4.0f + translationY, 0, 0, 0);
    circle(1.0, -25.3f + translationX, -4.0f + translationY, 0, 0, 0);
    circleL(0.5, -20.0f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circleL(0.5, -25.3f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circle(0.3, -20.0f + translationX, -4.0f + translationY, 255, 255, 255);
    circle(0.3, -25.3f + translationX, -4.0f + translationY, 255, 255, 255);
}


void mirrorCar2(float translationX, float translationY) {
    // Main body of the car
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(19, 89, 70);   // Darker green for night
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(-19.0f + translationX, 1.5f + translationY);
    glVertex2f(-17.0f + translationX, 1.2f + translationY);
    glVertex2f(-17.0f + translationX, -2.0f + translationY);
    glVertex2f(-27.5f + translationX, -2.0f + translationY);
    glVertex2f(-27.25f + translationX, 1.2f + translationY);
    glVertex2f(-26.0f + translationX, 1.5f + translationY);
    glEnd();

    // Upper section (e.g., windshield/roof)
    glBegin(GL_POLYGON);
    if (isNightMode) {
        // Change window color to yellow in night mode (light turned on)
        glColor3ub(255, 255, 102);  // A warm yellow
    } else {
        glColor3ub(156, 224, 247);
    }
    glVertex2f(-20.0f + translationX, 3.0f + translationY);
    glVertex2f(-19.0f + translationX, 1.5f + translationY);
    glVertex2f(-19.7f + translationX, -1.9f + translationY);
    glVertex2f(-26.8f + translationX, -1.4f + translationY);
    glVertex2f(-26.0f + translationX, 1.5f + translationY);
    glEnd();

    // Diagonal line detail 1
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(19, 89, 70);  // Darker, matching the main body for night
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(-21.0f + translationX, 0.0f + translationY);
    glVertex2f(-19.7f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 1
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(-23.0f + translationX, 0.0f + translationY);
    glVertex2f(-23.0f + translationX, -2.0f + translationY);
    glEnd();

    // Vertical line detail 2
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(-25.7f + translationX, 0.0f + translationY);
    glVertex2f(-25.7f + translationX, -2.0f + translationY);
    glEnd();

    // Diagonal line detail 2
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(-25.9f + translationX, 0.0f + translationY);
    glVertex2f(-26.8f + translationX, -1.8f + translationY);
    glEnd();

    // Front detail polygon (e.g., front window) remains the same
    glLineWidth(1.0f);
    glBegin(GL_POLYGON);
    if (isNightMode) {
        glColor3ub(19, 89, 70);
    } else {
        glColor3ub(39, 179, 141);
    }
    glVertex2f(-21.0f + translationX, 0.0f + translationY);
    glVertex2f(-26.0f + translationX, 0.0f + translationY);
    glVertex2f(-25.0f + translationX, 3.0f + translationY);
    glVertex2f(-20.0f + translationX, 3.0f + translationY);
    glEnd();

    // Base of the car
    glBegin(GL_POLYGON);
    if (isNightMode) {
        // Darker version of (113, 201, 177)
        glColor3ub(56, 100, 88);
    } else {
        glColor3ub(113, 201, 177);
    }
    glVertex2f(-17.0f + translationX, -2.0f + translationY);
    glVertex2f(-27.5f + translationX, -2.0f + translationY);
    glVertex2f(-27.5f + translationX, -4.0f + translationY);
    glVertex2f(-17.5f + translationX, -4.0f + translationY);
    glEnd();

    // Wheels (unchanged)
    circle(1.0, -20.0f + translationX, -4.0f + translationY, 0, 0, 0);
    circle(1.0, -25.3f + translationX, -4.0f + translationY, 0, 0, 0);
    circleL(0.5, -20.0f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circleL(0.5, -25.3f + translationX, -4.0f + translationY, 255, 255, 255, circleRotateAngle);
    circle(0.3, -20.0f + translationX, -4.0f + translationY, 255, 255, 255);
    circle(0.3, -25.3f + translationX, -4.0f + translationY, 255, 255, 255);
}

void moon(float radius, float xc, float yc, float r, float g, float b)
{
    circle(radius, xc, yc, r, g, b);
    glColor3ub(0, 0, 0);
    circle(radius * 0.7, xc + radius * 0.4, yc, 8, 32, 64);
}

void star(float x, float y, float size)
{
    glBegin(GL_TRIANGLES);

    glColor3ub(255, 255, 255);

    for (int i = 0; i < 5; ++i)
    {
        float angle1 = i * 2.0 * 3.14159 / 5;
        float angle2 = (i + 2) * 2.0 * 3.14159 / 5;

        glVertex2f(x, y); // Center of the star

        glVertex2f(x + size * cos(angle1), y + size * sin(angle1));
        glVertex2f(x + size * cos(angle2), y + size * sin(angle2));
    }

    glEnd();
}

void pillar(float X, float Y) {
    // Draw horizontal support lines
    glLineWidth(8.0f);
    glBegin(GL_LINES);
      if (isNightMode)
          glColor3ub(20, 5, 0); // Darker version for night
      else
          glColor3ub(36, 12, 1);
      glVertex2f(-22.0f, 14.0f);
      glVertex2f(22.0f, 14.0f);
    glEnd();

    glLineWidth(5.0f);
    glBegin(GL_LINES);
      if (isNightMode)
          glColor3ub(20, 5, 0);
      else
          glColor3ub(36, 12, 1);
      glVertex2f(-22.0f, 13.2f);
      glVertex2f(22.0f, 13.2f);
    glEnd();

    glLineWidth(8.0f);
    glBegin(GL_LINES);
      if (isNightMode)
          glColor3ub(20, 5, 0);
      else
          glColor3ub(36, 12, 1);
      glVertex2f(-22.0f, 24.0f);
      glVertex2f(22.0f, 24.0f);
    glEnd();

    glLineWidth(5.0f);
    glBegin(GL_LINES);
      if (isNightMode)
          glColor3ub(20, 5, 0);
      else
          glColor3ub(36, 12, 1);
      glVertex2f(-22.0f, 23.2f);
      glVertex2f(22.0f, 23.2f);
    glEnd();

    glLineWidth(1.0f);

    // Left support panel (Quad)
    glBegin(GL_QUADS);
      if (isNightMode)
          glColor3ub(100, 100, 100); // Darker gray
      else
          glColor3ub(143, 143, 142);
      glVertex2f(-26.0f + X, -18.0f + Y);
      glVertex2f(-24.0f + X, -18.0f + Y);
      glVertex2f(-24.0f + X, 15.0f + Y);
      glVertex2f(-26.0f + X, 15.0f + Y);
    glEnd();

    // Middle support panel (Quad)
    glBegin(GL_QUADS);
      if (isNightMode)
          glColor3ub(70, 75, 75); // Darker version of the original gray
      else
          glColor3ub(106, 108, 109);
      glVertex2f(-26.0f + X, -18.0f + Y);
      glVertex2f(-28.0f + X, -18.0f + Y);
      glVertex2f(-28.0f + X, 15.0f + Y);
      glVertex2f(-26.0f + X, 15.0f + Y);
    glEnd();

    // Right support panel (Quad)
    glBegin(GL_QUADS);
      if (isNightMode)
          glColor3ub(70, 75, 75);
      else
          glColor3ub(106, 108, 109);
      glVertex2f(-24.0f + X, -18.0f + Y);
      glVertex2f(-22.0f + X, -18.0f + Y);
      glVertex2f(-22.0f + X, 15.0f + Y);
      glVertex2f(-24.0f + X, 15.0f + Y);
    glEnd();

    // Top three triangles (bridge lights)
    if (isNightMode) {
        // When night mode is active, three different light colors will turn on.
        // First triangle: red light
        glBegin(GL_TRIANGLES);
          glColor3ub(120, 0, 0);
          glVertex2f(-25.0f + X, 22.0f + Y);
          glVertex2f(-27.0f + X, 15.0f + Y);
          glVertex2f(-23.0f + X, 15.0f + Y);
        glEnd();

        // Second triangle: green light
        glBegin(GL_TRIANGLES);
          glColor3ub(0, 120, 0);
          glVertex2f(-27.5f + X, 20.0f + Y);
          glVertex2f(-26.0f + X, 15.0f + Y);
          glVertex2f(-28.0f + X, 15.0f + Y);
        glEnd();

        // Third triangle: blue light
        glBegin(GL_TRIANGLES);
          glColor3ub(0, 0, 120);
          glVertex2f(-22.5f + X, 20.0f + Y);
          glVertex2f(-24.0f + X, 15.0f + Y);
          glVertex2f(-22.0f + X, 15.0f + Y);
        glEnd();
    } else {
        // Day mode: use the original colors for the triangles
        glBegin(GL_TRIANGLES);
          glColor3ub(195, 201, 205);
          glVertex2f(-25.0f + X, 22.0f + Y);
          glVertex2f(-27.0f + X, 15.0f + Y);
          glVertex2f(-23.0f + X, 15.0f + Y);
        glEnd();

        glBegin(GL_TRIANGLES);
          glColor3ub(175, 177, 169);
          glVertex2f(-27.5f + X, 20.0f + Y);
          glVertex2f(-26.0f + X, 15.0f + Y);
          glVertex2f(-28.0f + X, 15.0f + Y);
        glEnd();

        glBegin(GL_TRIANGLES);
          glColor3ub(175, 177, 169);
          glVertex2f(-22.5f + X, 20.0f + Y);
          glVertex2f(-24.0f + X, 15.0f + Y);
          glVertex2f(-22.0f + X, 15.0f + Y);
        glEnd();
    }
}


void cloudsForRain(float translationX, float translationY){
    circle(0.6, 45.0 + translationX, 35.0 + translationY, 82, 74, 70);
    circle(0.6, 45.0 + translationX, 34.2 + translationY, 105, 95, 91);
    circle(0.6, 43.8 + translationX, 35.0 + translationY, 82, 74, 70);
    circle(0.6, 43.8 + translationX, 34.2 + translationY, 105, 95, 91);
    circle(0.6, 43.0 + translationX, 34.6 + translationY, 110, 103, 100);
    circle(0.6, 46.0 + translationX, 34.6 + translationY, 105, 95, 91);
    circle(0.6, 44.0 + translationX, 34.6 + translationY, 110, 103, 100);
}

void updateRotateBridge(int value){
    Y+=0.02f;
    X-=0.02f;
    yright+=0.02f;
    xrigth+=0.02f;

    // Set the traffic light to red as soon as the bridge starts going up
    isTrafficLightRed = true;

    if(Y > 7.0)
    {
        Y=7;
        isBridgeRotateStopped=1;
    }
    if(X<-7){
        X=-7;
    }
    if(yright > 7.0)
    {
        yright=7;
    }
    if(xrigth>7){

        xrigth=7;
    }
    glutPostRedisplay();

}

void bridgeRotate(){
    if(isBridgeRotateStopped==0){
        glutTimerFunc(0.000002, updateRotateBridge, 0);
        }
        rotatingBridge=1;

}


void updateBridgeRotateReverse(int value){
    Y-=0.02f;
    X+=0.02f;
    yright-=0.02f;
    xrigth-=0.02f;
    if(Y < 0.0)
    {
        Y=0.0;
        isBridgeReversed=1;

        // Reset the traffic light to green when the bridge is fully down
        isTrafficLightRed = false;
    }
    if(X>0.0){
        X=0.0;
    }
    if(yright <0.0)
    {
        yright=0.0;
    }
    if(xrigth<0.0){

        xrigth=0.0;
    }
    glutPostRedisplay();
}

void bridgeRotateReverse(){
    if(isBridgeReversed==0){
    glutTimerFunc(200, updateBridgeRotateReverse, 0);
    }
    rotatingBridge=1;
}
//Bridge rotation end.................

//CAR MOVING START.................

void carMove(){

        glPushMatrix();

        glTranslatef(carSpeed,0.0f , 0.0f);
        mirrorCar(-20.0f,-11.0f);
        mirrorCar2(-7.0f,-11.0f);
        glPopMatrix();

}
void carMove2(){

        glPushMatrix();

        glTranslatef(-carSpeed,0.0f , 0.0f);
        car(4.0f,0.0f);
        car2(20.0f,0.0f);
        glPopMatrix();

}
void updateCarMove(int value) {
    if (carsMoving) {
        carSpeed += 0.2;
        if (carSpeed > 90.3) {
            carSpeed = -50.0; // Reset to starting position
        }
        glutPostRedisplay();
        glutTimerFunc(10, updateCarMove, 0); // Ensure consistent updates
    } else {
        carTimerActive = false; // Stop the timer when carsMoving is false
    }
}

void MoveCar() {
    if (!carTimerActive) { // Prevent multiple timers
        carTimerActive = true;
        glutTimerFunc(10, updateCarMove, 0);
    }
}

void stopCar() {
    carsMoving = false;
    carSpeed = 0; // Stop the car and reset speed
}
//Car move ends......................................................

//SHIP MOVING START........................................................

void movingShip(){
    glPushMatrix();
    glTranslatef(0.0f ,-shipspeed, 0.0f); // Move the ship downward
    // Calculate scale factor based on shipspeed (0 to 80 results in 1.0 to 1.2 scale)
    float scaleFactor = 1.0 + (shipspeed / 60.0f) * 0.7;
    // Scale the ship around its original position (8.0, 0.0)
    glTranslatef(16.0f, 0.0f, 0.0f); // Move to ship's original position
    glScalef(scaleFactor, scaleFactor, 1.0f); // Apply scaling
    glTranslatef(-8.0f, 0.0f, 0.0f); // Move back to original coordinate system
    ship(8.0, 0.0); // Draw the scaled ship
    glPopMatrix();
}

void updateShipMOve(int value){
    shipspeed += .1;
        if(shipspeed > 90.0)
        {
        shipspeed = 90.0;
        isShipMoved=1;
        }
        glutPostRedisplay();
}
void shipMOve(){
    rotateBridge=1;

    glutTimerFunc(0.002, updateShipMOve, 0);
}
void shipMoveStop(){
    shipspeed=0;
}

//SHIP MOVING END...............................................................

void prerequisideRotating(){
    movingShip();
    rotatingBridgeLeft();
    rotationBridgeRight();
    bridge();

    carMove();
    carMove2();
}
void Rotating_Moving_CarMoving(int){

    bridgeRotate();

    if(isBridgeRotateStopped==1){
        shipMOve();
    }
    if(isShipMoved==1 && isBridgeRotateStopped==1){
        bridgeRotateReverse();
    }


    if(X<0.0 && Y>0.0){
        stopCar();
    }
    else{
        MoveCar();

    }
    glutTimerFunc(20,Rotating_Moving_CarMoving,0);

}



void displayScene2Morning() {
    glClear(GL_COLOR_BUFFER_BIT);
    isNightMode = false;
    if (isRaining) {
        skyRain();
    } else {
        skyMorning();
        sun(0.0f, sunTranslationY - 0.0f);
    }

    //airplane(airplaneTranslationX-55.0f, 0.0f);

    treeTriangle(0.0f, 0.0f);
    treeTriangle(2.0f, 0.0f);
    treeTriangle(79.0f, -3.0f);
    treeTriangle(75.0f, -3.0f);
    treeTriangle(73.0f, -3.0f);
    treeTriangle(77.0f, -3.0f);
    treeTriangle(81.0f, -3.0f);

    treeCircle(0.0f, 0.0f);
    treeCircle(2.0f, 0.0f);

    mountain(0.0f, 0.0f);
    mountain(9.0f, -2.0f);
    mountain(24.0f, 0.0f);
    mountain(18.0f, -3.0f);
    mountain(28.0f, -1.0f);
    mountain(38.0f, -3.0f);
    mountain(45.0f, -1.0f);
    mountain(50.0f, -4.0f);

    windmill(0.0f,0.0f);
    windmill(20.0f,0.0f);

    land();

    grass(0.0f, -1.5f);
    grass(-5.0f, -1.5f);
    grass(-40.0f, -2.0f);
    grass(-44.0f, -2.0f);
    grass(-60.0f, -2.0f);
    grass(-70.0f, -2.0f);
    grass(-35.0f, -2.0f);
    grass(-80.0f, -2.0f);

    river();

    trafficLight(-12.0f,0.0f);
    trafficLight(53.0f,0.0f);

    streetLamp(-20.0f,0.0f);
    streetLamp(-28.0f,0.0f);
    streetLamp(60.0f,0.0f);
    streetLamp(68.0f,0.0f);

    prerequisideRotating();


    pillar(0.0f,10.0f);
    pillar(50.0f,10.0f);
    pillar(0.0f,0.0f);
    pillar(50.0f,0.0f);


    if(isRaining){

    cloudsForRain(cloudTranslationX, 0.0f);
    cloudsForRain(cloudTranslationX - 3.0f, 0.5f);
    cloudsForRain(cloudTranslationX - 30.0f, 2.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 70.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 90.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 93.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 10.0f, 3.5f);
    cloudsForRain(cloudTranslationX, 2.0f);
    cloudsForRain(cloudTranslationX - 20.0f, 10.0f);
    cloudsForRain(cloudTranslationX - 3.0f, -0.5f);
    cloudsForRain(cloudTranslationX - 30.0f, 12.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 23.0f);
    cloudsForRain(cloudTranslationX - 74.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 80.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 95.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 30.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 5.0f , 2.9f);
    cloudsForRain(cloudTranslationX - 74.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 60.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 45.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 65.0f , 2.9f);
    cloudsForRain(cloudTranslationX - 4.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 8.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 15.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 7.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 6.0f , 2.9f);
    } else {
    cloud(cloudTranslationX, 0.0f);
    cloud(cloudTranslationX - 3.0f, 0.5f);
    cloud(cloudTranslationX - 30.0f, 2.0f);
    cloud(cloudTranslationX - 50.0f, 3.0f);
    cloud(cloudTranslationX - 70.0f, 3.0f);
    cloud(cloudTranslationX - 90.0f, 1.0f);}

    raindrops();


    glFlush();
}

void displayScene2Evening() {
    glClear(GL_COLOR_BUFFER_BIT);

    isNightMode = false;

     if (isRaining) {
              skyRain();

    } else {
         skyEvening();

    sun(0.0f,sunTranslationY - 0.0f);

    }

    if(isRaining){

    cloudsForRain(cloudTranslationX, 0.0f);
    cloudsForRain(cloudTranslationX - 3.0f, 0.5f);
    cloudsForRain(cloudTranslationX - 30.0f, 2.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 70.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 90.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 93.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 10.0f, 3.5f);
    cloudsForRain(cloudTranslationX, 2.0f);
    cloudsForRain(cloudTranslationX - 20.0f, 10.0f);
    cloudsForRain(cloudTranslationX - 3.0f, -0.5f);
    cloudsForRain(cloudTranslationX - 30.0f, 12.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 23.0f);
    cloudsForRain(cloudTranslationX - 74.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 80.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 95.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 30.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 5.0f , 2.9f);
    cloudsForRain(cloudTranslationX - 74.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 60.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 45.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 65.0f , 2.9f);
    cloudsForRain(cloudTranslationX - 4.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 8.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 15.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 7.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 6.0f , 2.9f);
    }
    else{  cloud(cloudTranslationX, 0.0f);
    cloud(cloudTranslationX - 3.0f, 0.5f);
    cloud(cloudTranslationX - 30.0f, 2.0f);
    cloud(cloudTranslationX - 50.0f, 3.0f);
    cloud(cloudTranslationX - 70.0f, 3.0f);
    cloud(cloudTranslationX - 90.0f, 1.0f);
}


    //airplane(airplaneTranslationX-55.0f, 0.0f);

    treeTriangle(0.0f, 0.0f);
    treeTriangle(2.0f, 0.0f);
    treeTriangle(79.0f, -3.0f);
    treeTriangle(75.0f, -3.0f);
    treeTriangle(73.0f, -3.0f);
    treeTriangle(77.0f, -3.0f);
    treeTriangle(81.0f, -3.0f);

    treeCircle(0.0f, 0.0f);
    treeCircle(2.0f, 0.0f);

    mountain(0.0f, 0.0f);
    mountain(9.0f, -2.0f);
    mountain(24.0f, 0.0f);
    mountain(18.0f, -3.0f);
    mountain(28.0f, -1.0f);
    mountain(38.0f, -3.0f);
    mountain(45.0f, -1.0f);
    mountain(50.0f, -4.0f);

    windmill(0.0f,0.0f);
    windmill(20.0f,0.0f);

    land();

    grass(0.0f, -1.5f);
    grass(-5.0f, -1.5f);
    grass(-40.0f, -2.0f);
    grass(-44.0f, -2.0f);
    grass(-60.0f, -2.0f);
    grass(-70.0f, -2.0f);
    grass(-35.0f, -2.0f);
    grass(-80.0f, -2.0f);

    river();

     trafficLight(-12.0f,0.0f);
    trafficLight(53.0f,0.0f);

    streetLamp(-20.0f,0.0f);
    streetLamp(-28.0f,0.0f);
    streetLamp(60.0f,0.0f);
    streetLamp(68.0f,0.0f);

    prerequisideRotating();

    pillar(0.0f,10.0f);
    pillar(50.0f,10.0f);
    pillar(0.0f,0.0f);
    pillar(50.0f,0.0f);

    raindrops();

    glFlush();
}

void displayScene2Night() {
    glClear(GL_COLOR_BUFFER_BIT);

    isNightMode = true;

    skyNight();

    star(-30.0, 38.0, 0.3);
    star(-20.0, 35.0, 0.3);
    star(-25.0, 33.0, 0.3);
    star(30.0, 38.0, 0.3);
    star(20.0, 35.0, 0.3);
    star(25.0, 33.0, 0.3);
    star(0.0, 38.0, 0.3);
    star(10.0, 35.0, 0.3);
    star(15.0, 33.0, 0.3);
    star(-10.0, 38.0, 0.3);
    star(-15.0, 35.0, 0.3);
    star(-22.0, 33.0, 0.3);
    star(50.0, 38.0, 0.3);
    star(40.0, 35.0, 0.3);
    star(35.0, 33.0, 0.3);

    moon(2.0, -40.0, 35.0, 255, 255, 255);

    airplane(airplaneTranslationX-55.0f, 0.0f);

    treeTriangle(0.0f, 0.0f);
    treeTriangle(2.0f, 0.0f);
    treeTriangle(79.0f, -3.0f);
    treeTriangle(75.0f, -3.0f);
    treeTriangle(73.0f, -3.0f);
    treeTriangle(77.0f, -3.0f);
    treeTriangle(81.0f, -3.0f);

    treeCircle(0.0f, 0.0f);
    treeCircle(2.0f, 0.0f);

    mountain(0.0f, 0.0f);
    mountain(9.0f, -2.0f);
    mountain(24.0f, 0.0f);
    mountain(18.0f, -3.0f);
    mountain(28.0f, -1.0f);
    mountain(38.0f, -3.0f);
    mountain(45.0f, -1.0f);
    mountain(50.0f, -4.0f);

    windmill(0.0f,0.0f);
    windmill(20.0f,0.0f);

    land();

    grass(0.0f, -1.5f);
    grass(-5.0f, -1.5f);
    grass(-40.0f, -2.0f);
    grass(-44.0f, -2.0f);
    grass(-60.0f, -2.0f);
    grass(-70.0f, -2.0f);
    grass(-35.0f, -2.0f);
    grass(-80.0f, -2.0f);

    river();

    trafficLight(-12.0f,0.0f);
    trafficLight(53.0f,0.0f);

    streetLamp(-20.0f,0.0f);
    streetLamp(-28.0f,0.0f);
    streetLamp(60.0f,0.0f);
    streetLamp(68.0f,0.0f);

    prerequisideRotating();

    pillar(0.0f,10.0f);
    pillar(50.0f,10.0f);
    pillar(0.0f,0.0f);
    pillar(50.0f,0.0f);

    if(isRaining){
    cloudsForRain(cloudTranslationX, 0.0f);
    cloudsForRain(cloudTranslationX - 3.0f, 0.5f);
    cloudsForRain(cloudTranslationX - 30.0f, 2.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 70.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 90.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 93.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 10.0f, 3.5f);
    cloudsForRain(cloudTranslationX, 2.0f);
    cloudsForRain(cloudTranslationX - 20.0f, 10.0f);
    cloudsForRain(cloudTranslationX - 3.0f, -0.5f);
    cloudsForRain(cloudTranslationX - 30.0f, 12.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 23.0f);
    cloudsForRain(cloudTranslationX - 74.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 80.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 95.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 30.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 5.0f , 2.9f);
    cloudsForRain(cloudTranslationX - 74.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 60.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 45.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 50.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 65.0f , 2.9f);
    cloudsForRain(cloudTranslationX - 4.0f, 3.0f);
    cloudsForRain(cloudTranslationX - 8.0f, 1.0f);
    cloudsForRain(cloudTranslationX - 15.0f, 4.0f);
    cloudsForRain(cloudTranslationX - 7.0f, 3.5f);
    cloudsForRain(cloudTranslationX - 6.0f , 2.9f);
    }

    raindrops();

    glFlush();
}

void updateWindmill(int value)
{if (startRotation)
    {
        rotateAngle += rotationSpeed;
        if (rotateAngle > 360.0f)
        {
            rotateAngle -= 360.0f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateWindmill, 0);
}


void updateSun(int value)
{
    if (moveSunDown)
    {
        sunTranslationY -= 0.01f;
         if (sunTranslationY < -4.0f)
        {
            glutDisplayFunc(displayScene2Evening);
            glutPostRedisplay();
        }
        if (sunTranslationY < -6.0f)
        {
            glutDisplayFunc(displayScene2Night);
            glutPostRedisplay();
        }
        if (sunTranslationY < -8.0f)
        {
            glutDisplayFunc(displayScene2Morning);
            glutPostRedisplay();
        }
        if (sunTranslationY < -8.0f)
        {
            sunTranslationY = 4.0f;
        }
        glutPostRedisplay();
        glutTimerFunc(16, updateSun, 0);
    }
}

void updateClouds(int value)
{
    if (moveClouds)
    {
        cloudTranslationX += 0.02f;
        if (cloudTranslationX > 50.0f)
        {
            cloudTranslationX = -50.0f;
        }
        glutPostRedisplay();
        glutTimerFunc(16, updateClouds, 0);
    }
}

void updateAirplane(int value)
{
    if (moveAirplaneRight)
    {
        airplaneTranslationX += 0.1f;

        glutPostRedisplay();
        glutTimerFunc(16, updateAirplane, 0);
    }
}


void resetAirplanePosition() {
    moveAirplaneRight = false;
    airplaneTranslationX = 0.0f;
}

// Reset function for updateRotateBridge
void resetUpdateRotateBridge() {
    Y = 0.0f;
    X = 0.0f;
    yright = 0.0f;
    xrigth = 0.0f;
    isBridgeRotateStopped = 0;
    rotatingBridge = 0;
    isTrafficLightRed = 0;
}

// Reset function for updateBridgeRotateReverse
void resetUpdateBridgeRotateReverse() {
    Y = 0.0f;
    X = 0.0f;
    yright = 0.0f;
    xrigth = 0.0f;
    isBridgeReversed = 0;
    isTrafficLightRed = 0;
}

// Reset function for carMove, carMove2, and updateCarMove
void resetCarMove() {
    carSpeed = 0.0f;
}

// Reset function for movingShip, updateShipMove
void resetShipMove() {
    shipspeed = 0.0f;
    isShipMoved = 0;
}

// Reset function for prerequisideRotating
void resetPrerequisideRotating() {
    rotateBridge = 0;
}

// Call this function when you want to reset everything
void resetScene() {
    resetPrerequisideRotating();
    resetUpdateRotateBridge();
    resetUpdateBridgeRotateReverse();
    resetCarMove();
    stopCar();
    resetShipMove();
    resetAirplanePosition();
    glutPostRedisplay();
}

void handleKeypress(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'c':
    case 'C':
        moveClouds = !moveClouds;
        if (moveClouds)
            glutTimerFunc(16, updateClouds, 0);
        break;
    case 'a':
    case 'A':
       moveAirplaneRight = !moveAirplaneRight;
        if (moveAirplaneRight)
            glutTimerFunc(16, updateAirplane, 0);
        break;
    case 'b':
    case 'B':
        resetAirplanePosition();
        glutPostRedisplay();
        break;
    case 's':
    case 'S':
        moveSunDown = !moveSunDown;
        if (moveSunDown)
            glutTimerFunc(16, updateSun, 0);
            break;
    case 'w':
    case 'W':
        startRotation = !startRotation;
        if (startRotation)
            glutTimerFunc(16, updateWindmill, 0);
        break;
    case 'r':
    case 'R':
        isRaining = !isRaining;
        if (isRaining) {
            // Initialize raindrop positions when rain starts
            for (int i = 0; i < numRaindrops; ++i) {
                raindropX[i] = static_cast<float>(rand() % 100 - 50);
                raindropY[i] = static_cast<float>(rand() % 70);
            }
            glutTimerFunc(16, updateRain, 0);
        } else {
            // Reset raindrop positions when rain stops
            resetRain();
        }
        break;
    case 'd':
    case 'D':
        BridgeRotate = !BridgeRotate;
        if (BridgeRotate)
            glutTimerFunc(200,Rotating_Moving_CarMoving,0);
        break;
    case 'z':
    case 'Z':
          resetScene();
          break;

        default:
            break;
    }
}

void handleMouseClick(int button, int state, int x, int y) {
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        carsMoving = !carsMoving;
        if (carsMoving) {
            glutTimerFunc(2, updateCarMove, 0);
        } else {
            carSpeed = 0.0f;
            glutPostRedisplay();
        }
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutCreateWindow("Project");
    glutInitWindowSize(1400, 800);
    glutDisplayFunc(displayScene2Morning);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouseClick);
    glutTimerFunc(16, updateRain, 0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-50.0, 50.0, -40.0, 40.0);
    glutMainLoop();
    return 0;
}
