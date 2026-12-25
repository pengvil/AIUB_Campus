#include <windows.h>
#include <mmsystem.h>
#include <cstdio>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
    
#define PI 3.14159

// Animation variables
GLfloat wheelAngle = 0.0f;      // Current rotation angle of the Ferris wheel
const int wheelSpeedCount = 5;
const GLfloat wheelSpeeds[wheelSpeedCount] = {0.2f, 0.8f, 1.6f, 2.8f, 4.0f};
int wheelSpeedLevel = 1;


const GLfloat planeEntryX = 11.12f; // Right edge (10.0) plus the nose offset.
GLfloat planeX = 11.8f;
GLfloat planeY = 6.3f;
const int planeSpeedCount = 6;
const GLfloat planeSpeeds[planeSpeedCount] = {0.0f, 0.04f, 0.08f, 0.14f, 0.22f, 0.32f};
int planeSpeedLevel = 2;
GLfloat cloudX = 0.0f;
GLfloat cloudSpeed = 0.06f;


const GLfloat carRoadY = -2.22f;
const GLfloat carRoadLeft = -9.50f;
const GLfloat carRoadRight = 9.50f;
GLfloat carX = -6.66f;
GLfloat carY = -1.53f;
const int carSpeedCount = 6;
const GLfloat carSpeeds[carSpeedCount] = {0.0f, 0.04f, 0.07f, 0.11f, 0.16f, 0.22f};
int carSpeedLevel = 0;
int carDirection = 1;


const int DAWN = 0;
const int NOON = 1;
const int EVENING = 2;
const int NIGHT = 3;
int timeOfDay = DAWN;

void sound()
{
    PlaySound(TEXT("plane.wav"), NULL, SND_ASYNC | SND_FILENAME);
}

void update(int value)
{
    (void)value;

    wheelAngle -= wheelSpeeds[wheelSpeedLevel];
    if (wheelAngle <= -360.0f)
        wheelAngle += 360.0f;

    bool wasOffscreen = planeX > planeEntryX;
    GLfloat planeSpeed = planeSpeeds[planeSpeedLevel];
    planeX -= planeSpeed;
    planeY += planeSpeed * 0.07f;
    if (wasOffscreen && planeX <= planeEntryX)
        sound();

    if (planeX < -15.5f)
    {
        planeX = 12.2f;
        planeY = 6.3f;
    }

    GLfloat carSpeed = carSpeeds[carSpeedLevel];
    if (carY > carRoadY)
    {
        // Pull straight out of the parking bay before turning onto the road.
        carY -= carSpeed;
        if (carY < carRoadY)
            carY = carRoadY;
    }
    else
    {
        carX += carDirection * carSpeed;
        if (carX < carRoadLeft)
            carX = carRoadLeft;
        else if (carX > carRoadRight)
            carX = carRoadRight;
    }

    glutPostRedisplay();
    glutTimerFunc(25, update, 0);
}

// Move the clouds from left to right.
void cloudUpdate(int value)
{
    (void)value;
    cloudX += cloudSpeed;
    if (cloudX >= 20.0f)
        cloudX -= 20.0f;

    glutPostRedisplay();
    glutTimerFunc(100, cloudUpdate, 0);
}

// 1) KEYBOARD - Select a time of day and drive the car
void handleKeypress(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;
    switch (key)
    {
    case '1':
        timeOfDay = DAWN;
        break;
    case '2':
        timeOfDay = NOON;
        break;
    case '3':
        timeOfDay = EVENING;
        break;
    case '4':
        timeOfDay = NIGHT;
        break;
    case 'n':
    case 'N':
        if (timeOfDay == NIGHT)
            timeOfDay = NOON;
        else
            timeOfDay = NIGHT;
        break;
    case 'w':
    case 'W':
        if (carSpeedLevel < carSpeedCount - 1)
            ++carSpeedLevel;
        break;
    case 's':
    case 'S':
        if (carSpeedLevel > 0)
            --carSpeedLevel;
        break;
    case 'a':
    case 'A':
        carDirection = -1;
        break;
    case 'd':
    case 'D':
        carDirection = 1;
        break;
    case 27: // ESC
        exit(0);
        break;
    }
    glutPostRedisplay();
}

// 2) SPECIAL KEYS - Up and Down adjust aeroplane speed one step at a time
void SpecialInput(int key, int x, int y)
{
    (void)x;
    (void)y;
    switch (key)
    {
    case GLUT_KEY_UP:
        if (planeSpeedLevel < planeSpeedCount - 1)
            ++planeSpeedLevel;
        break;
    case GLUT_KEY_DOWN:
        if (planeSpeedLevel > 0)
            --planeSpeedLevel;
        break;
    }
    glutPostRedisplay();
}

// 3) MOUSE - left click speeds up the Ferris wheel and right click slows it down
void handleMouse(int button, int state, int x, int y)
{
    (void)x;
    (void)y;
    if (state == 0)
    {
        if (button == GLUT_LEFT_BUTTON)
        {
            if (wheelSpeedLevel < wheelSpeedCount - 1)
                ++wheelSpeedLevel;
        }
        else if (button == GLUT_RIGHT_BUTTON)
        {
            if (wheelSpeedLevel > 0)
                --wheelSpeedLevel;
        }
        glutPostRedisplay();
    }
}

void init()
{
    glLoadIdentity();
    gluOrtho2D(-10.0, 10.0, -10.0, 10.0);

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    gluOrtho2D(-10.0, 10.0, -10.0, 10.0);

    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;
    const bool isDay = timeOfDay != NIGHT;
    const bool lightsOn = timeOfDay == EVENING || timeOfDay == NIGHT;

    // Sky colors run from the horizon to the top of the view.
    glBegin(GL_QUADS);
    if (timeOfDay == DAWN) glColor3ub(255, 181, 148);
    else if (timeOfDay == NOON) glColor3ub(175, 224, 248);
    else if (timeOfDay == EVENING) glColor3ub(255, 141, 80);
    else glColor3ub(28, 46, 92);
    glVertex2f(-10.0f, 0.0f);
    glVertex2f(10.0f, 0.0f);
    if (timeOfDay == DAWN) glColor3ub(133, 159, 218);
    else if (timeOfDay == NOON) glColor3ub(82, 168, 232);
    else if (timeOfDay == EVENING) glColor3ub(80, 60, 124);
    else glColor3ub(10, 16, 44);
    glVertex2f(10.0f, 10.0f);
    glVertex2f(-10.0f, 10.0f);
    glEnd();

    // Sun / Moon
    const GLfloat sunPositionsX[] = {-8.6f, -1.1f, 8.2f, -8.25f};
    const GLfloat sunPositionsY[] = {7.3f, 8.8f, 5.7f, 8.55f};
    GLfloat sunX = sunPositionsX[timeOfDay];
    GLfloat sunY = sunPositionsY[timeOfDay];
    GLfloat sunHaloR = 0.98f;
    GLfloat sunR = 0.70f;

    // Outer glow
    glBegin(GL_POLYGON);
    if (timeOfDay == DAWN) glColor3ub(255, 204, 163);
    else if (timeOfDay == NOON) glColor3ub(255, 245, 180);
    else if (timeOfDay == EVENING) glColor3ub(246, 143, 105);
    else glColor3ub(65, 85, 130);
    for (int j = 0; j < triangleAmount; j++)
    {
        glVertex2f(
            sunX + (sunHaloR * cos(j * twicePi / triangleAmount)),
            sunY + (sunHaloR * sin(j * twicePi / triangleAmount))
        );
    }
    glEnd();

    // Main disc
    glBegin(GL_POLYGON);
    if (timeOfDay == DAWN) glColor3ub(255, 224, 168);
    else if (timeOfDay == NOON) glColor3ub(255, 221, 50);
    else if (timeOfDay == EVENING) glColor3ub(255, 179, 90);
    else glColor3ub(245, 245, 210);
    for (int j = 0; j < triangleAmount; j++)
    {
        glVertex2f(
            sunX + (sunR * cos(j * twicePi / triangleAmount)),
            sunY + (sunR * sin(j * twicePi / triangleAmount))
        );
    }
    glEnd();

    // Moving clouds
    // Each cloud has a center and scale. Noon uses only the small first cloud.
    const GLfloat cloudCenterX[] = {7.7f, -3.7f, 2.7f, -7.2f, -0.5f, 5.25f};
    const GLfloat cloudCenterY[] = {8.5f, 8.65f, 8.9f, 9.0f, 7.65f, 7.55f};
    const GLfloat cloudScale[] = {0.55f, 1.1f, 0.92f, 0.87f, 0.85f, 0.76f};
    const GLfloat circleX[] = {-0.62f, 0.0f, 0.63f, 0.0f};
    const GLfloat circleY[] = {-0.18f, 0.08f, -0.16f, -0.35f};
    const GLfloat circleRadius[] = {0.52f, 0.68f, 0.49f, 0.52f};
    const int cloudCounts[] = {6, 1, 3, 2};
    if (timeOfDay == DAWN) glColor3ub(255, 229, 228);
    else if (timeOfDay == NOON) glColor3ub(250, 252, 255);
    else if (timeOfDay == EVENING) glColor3ub(215, 154, 175);
    else glColor3ub(61, 79, 122);

    // Draw a second copy so the clouds wrap around the scene.
    for (int copy = 0; copy < 2; copy++)
    {
        glPushMatrix();
        glTranslatef(cloudX - 20.0f * copy, 0.0f, 0.0f);

        for (int cloud = 0; cloud < cloudCounts[timeOfDay]; cloud++)
        {
            GLfloat scale = cloudScale[cloud];
            for (int circle = 0; circle < 4; circle++)
            {
                GLfloat x = cloudCenterX[cloud] + scale * circleX[circle];
                GLfloat y = cloudCenterY[cloud] + scale * circleY[circle];
                GLfloat radius = scale * circleRadius[circle];
                glBegin(GL_POLYGON);
                for (int j = 0; j < 40; j++)
                {
                    GLfloat angle = j * twicePi / 40;
                    glVertex2f(x + radius * cos(angle), y + radius * sin(angle));
                }
                glEnd();
            }
        }

        glPopMatrix();
    }

    // Ground
    glBegin(GL_QUADS);
    if (timeOfDay == DAWN) glColor3ub(97, 148, 84);
    else if (timeOfDay == NOON) glColor3ub(104, 174, 88);
    else if (timeOfDay == EVENING) glColor3ub(79, 118, 71);
    else glColor3ub(32, 62, 42);
    glVertex2f(-10.0f, -10.0f);
    glVertex2f(10.0f, -10.0f);
    glVertex2f(10.0f, 0.2f);
    glVertex2f(-10.0f, 0.2f);
    glEnd();

    // Distant buildings
    glBegin(GL_QUADS);
    if (timeOfDay == DAWN) glColor3ub(166, 148, 169);
    else if (timeOfDay == NOON) glColor3ub(168, 192, 214);
    else if (timeOfDay == EVENING) glColor3ub(111, 87, 112);
    else glColor3ub(25, 38, 68);

    // Far left skyline
    glVertex2f(-9.9f, 0.2f);
    glVertex2f(-9.1f, 0.2f);
    glVertex2f(-9.1f, 3.3f);
    glVertex2f(-9.9f, 3.3f);
    glVertex2f(-9.1f, 0.2f);
    glVertex2f(-8.2f, 0.2f);
    glVertex2f(-8.2f, 2.7f);
    glVertex2f(-9.1f, 2.7f);
    glVertex2f(-5.8f, 0.2f);
    glVertex2f(-4.7f, 0.2f);
    glVertex2f(-4.7f, 3.6f);
    glVertex2f(-5.8f, 3.6f);
    // Far right skyline
    glVertex2f(8.6f, 0.2f);
    glVertex2f(9.4f, 0.2f);
    glVertex2f(9.4f, 3.4f);
    glVertex2f(8.6f, 3.4f);
    glVertex2f(9.3f, 0.2f);
    glVertex2f(10.0f, 0.2f);
    glVertex2f(10.0f, 2.6f);
    glVertex2f(9.3f, 2.6f);
    glEnd();

    // Ferris wheel
    GLfloat wheelX = -7.25f;
    GLfloat wheelY = 5.05f;
    GLfloat wheelR = 2.05f;
    GLfloat innerR = 1.42f;

    // A-frame support stand
    glLineWidth(4.5f);
    glBegin(GL_LINES);
    if (isDay) glColor3ub(190, 196, 204);
    else glColor3ub(110, 120, 140);
    glVertex2f(wheelX, wheelY);
    glVertex2f(wheelX - 1.15f, 0.2f);
    glVertex2f(wheelX, wheelY);
    glVertex2f(wheelX + 1.15f, 0.2f);
    // Cross brace
    glVertex2f(wheelX - 0.58f, 2.7f);
    glVertex2f(wheelX + 0.58f, 2.7f);
    glEnd();
    glLineWidth(1.0f);

    // Rotating wheel assembly
    glPushMatrix();
    glTranslatef(wheelX, wheelY, 0.0f);
    glRotatef(wheelAngle, 0.0f, 0.0f, 1.0f);

    // Spokes (12 spokes)
    int numCabins = 12;
    glLineWidth(1.8f);
    glBegin(GL_LINES);
    if (isDay) glColor3ub(225, 232, 240);
    else glColor3ub(175, 195, 225);
    for (int k = 0; k < numCabins; k++)
    {
        GLfloat ang = k * twicePi / numCabins;
        glVertex2f(0.0f, 0.0f);
        glVertex2f(wheelR * cos(ang), wheelR * sin(ang));
    }
    glEnd();

    // Inner rim
    glLineWidth(2.2f);
    glBegin(GL_LINES);
    if (isDay) glColor3ub(210, 58, 58);
    else glColor3ub(255, 100, 100);
    for (int j = 0; j < 80; j++)
    {
        GLfloat a1 = j * twicePi / 80;
        GLfloat a2 = (j + 1) * twicePi / 80;
        glVertex2f(innerR * cos(a1), innerR * sin(a1));
        glVertex2f(innerR * cos(a2), innerR * sin(a2));
    }
    glEnd();

    // Outer rim
    glLineWidth(3.2f);
    glBegin(GL_LINES);
    if (isDay) glColor3ub(210, 58, 58);
    else glColor3ub(255, 100, 100);
    for (int j = 0; j < 80; j++)
    {
        GLfloat a1 = j * twicePi / 80;
        GLfloat a2 = (j + 1) * twicePi / 80;
        glVertex2f(wheelR * cos(a1), wheelR * sin(a1));
        glVertex2f(wheelR * cos(a2), wheelR * sin(a2));
    }
    glEnd();
    glLineWidth(1.0f);

    // Hanging cabins / gondolas (counter-rotated to remain upright)
    for (int k = 0; k < numCabins; k++)
    {
        GLfloat ang = k * twicePi / numCabins;
        GLfloat cx = wheelR * cos(ang);
        GLfloat cy = wheelR * sin(ang);

        glPushMatrix();
        glTranslatef(cx, cy, 0.0f);
        glRotatef(-wheelAngle, 0.0f, 0.0f, 1.0f);

        // Hanger bar
        glLineWidth(1.5f);
        glBegin(GL_LINES);
        glColor3ub(90, 95, 105);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(0.0f, -0.14f);
        glEnd();
        glLineWidth(1.0f);

        // Cabin body (alternating colors)
        glBegin(GL_QUADS);
        if (k % 3 == 0)
            glColor3ub(220, 62, 62);
        else if (k % 3 == 1)
            glColor3ub(42, 165, 195);
        else
            glColor3ub(238, 178, 45);
        glVertex2f(-0.17f, -0.40f);
        glVertex2f(0.17f, -0.40f);
        glVertex2f(0.15f, -0.14f);
        glVertex2f(-0.15f, -0.14f);
        glEnd();

        // Cabin window
        glBegin(GL_QUADS);
        if (lightsOn) glColor3ub(255, 230, 120);
        else glColor3ub(210, 240, 255);
        glVertex2f(-0.11f, -0.28f);
        glVertex2f(0.11f, -0.28f);
        glVertex2f(0.10f, -0.18f);
        glVertex2f(-0.10f, -0.18f);
        glEnd();

        glPopMatrix();
    }

    // Center hub
    glBegin(GL_POLYGON);
    glColor3ub(220, 65, 65);
    for (int j = 0; j < 40; j++)
    {
        glVertex2f(0.24f * cos(j * twicePi / 40), 0.24f * sin(j * twicePi / 40));
    }
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(240, 240, 240);
    for (int j = 0; j < 40; j++)
    {
        glVertex2f(0.10f * cos(j * twicePi / 40), 0.10f * sin(j * twicePi / 40));
    }
    glEnd();

    glPopMatrix();

    // Left-side campus buildings
    // Far-left building block
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(215, 222, 228);
    else glColor3ub(65, 76, 98);
    glVertex2f(-9.5f, 0.1f);
    glVertex2f(-7.7f, 0.1f);
    glVertex2f(-7.7f, 2.05f);
    glVertex2f(-9.5f, 2.05f);
    glEnd();

    // Left-inner building (Annex 9 style)
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(230, 234, 238);
    else glColor3ub(74, 86, 110);
    glVertex2f(-7.55f, 0.1f);
    glVertex2f(-5.45f, 0.1f);
    glVertex2f(-5.45f, 2.35f);
    glVertex2f(-7.55f, 2.35f);
    glEnd();

    // Window strips on left buildings
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(62, 138, 192);
    else glColor3ub(250, 215, 110);

    // Far-left building windows (3 rows)
    for (int row = 0; row < 3; row++)
    {
        GLfloat wy1 = 0.42f + row * 0.52f;
        GLfloat wy2 = wy1 + 0.28f;
        glVertex2f(-9.25f, wy1);
        glVertex2f(-7.95f, wy1);
        glVertex2f(-7.95f, wy2);
        glVertex2f(-9.25f, wy2);
    }

    // Left-inner building windows (4 rows)
    for (int row = 0; row < 4; row++)
    {
        GLfloat wy1 = 0.36f + row * 0.48f;
        GLfloat wy2 = wy1 + 0.25f;
        glVertex2f(-7.35f, wy1);
        glVertex2f(-5.65f, wy1);
        glVertex2f(-5.65f, wy2);
        glVertex2f(-7.35f, wy2);
    }
    glEnd();

    // Left buildings outlines
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glColor3ub(60, 75, 90);
        glVertex2f(-9.5f, 0.1f);
        glVertex2f(-7.7f, 0.1f);
        glVertex2f(-7.7f, 0.1f);
        glVertex2f(-7.7f, 2.05f);
        glVertex2f(-7.7f, 2.05f);
        glVertex2f(-9.5f, 2.05f);
        glVertex2f(-9.5f, 2.05f);
        glVertex2f(-9.5f, 0.1f);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(-7.55f, 0.1f);
        glVertex2f(-5.45f, 0.1f);
        glVertex2f(-5.45f, 0.1f);
        glVertex2f(-5.45f, 2.35f);
        glVertex2f(-5.45f, 2.35f);
        glVertex2f(-7.55f, 2.35f);
        glVertex2f(-7.55f, 2.35f);
        glVertex2f(-7.55f, 0.1f);
    glEnd();
    glLineWidth(1.0f);

    // NX-9 building
    glBegin(GL_POLYGON);
    if (isDay) glColor3ub(224, 228, 232);
    else glColor3ub(72, 84, 108);
    glVertex2f(-1.45f, 0.0f);
    glVertex2f(1.50f, 0.0f);
    glVertex2f(1.50f, 3.85f);
    glVertex2f(-1.45f, 3.45f);
    glEnd();

    // NX-9 roof trim
    glBegin(GL_POLYGON);
    if (isDay) glColor3ub(145, 158, 172);
    else glColor3ub(48, 58, 82);
    glVertex2f(-1.45f, 3.45f);
    glVertex2f(1.50f, 3.85f);
    glVertex2f(1.50f, 3.65f);
    glVertex2f(-1.45f, 3.25f);
    glEnd();

    // NX-9 horizontal glass bands
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(52, 128, 185);
    else glColor3ub(248, 212, 108);
    for (int row = 0; row < 4; row++)
    {
        GLfloat wy1 = 0.65f + row * 0.58f;
        GLfloat wy2 = wy1 + 0.30f;
        glVertex2f(-1.25f, wy1);
        glVertex2f(1.30f, wy1);
        glVertex2f(1.30f, wy2);
        glVertex2f(-1.25f, wy2);
    }
    glEnd();

    // NX-9 vector label on upper facade
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    if (isDay) glColor3ub(40, 58, 85);
    else glColor3ub(220, 235, 255);
    // N
    glVertex2f(-0.20f, 2.98f);
    glVertex2f(-0.20f, 3.28f);
    glVertex2f(-0.20f, 3.28f);
    glVertex2f(0.02f, 2.98f);
    glVertex2f(0.02f, 2.98f);
    glVertex2f(0.02f, 3.28f);
    // X
    glVertex2f(0.14f, 2.98f);
    glVertex2f(0.36f, 3.28f);
    glVertex2f(0.14f, 3.28f);
    glVertex2f(0.36f, 2.98f);
    glVertex2f(0.45f, 3.13f);
    glVertex2f(0.60f, 3.13f);
    // 9
    glVertex2f(0.70f, 3.28f);
    glVertex2f(0.92f, 3.28f);
    glVertex2f(0.92f, 3.28f);
    glVertex2f(0.92f, 2.98f);
    glVertex2f(0.70f, 2.98f);
    glVertex2f(0.92f, 2.98f);
    glVertex2f(0.70f, 3.28f);
    glVertex2f(0.70f, 3.13f);
    glVertex2f(0.70f, 3.13f);
    glVertex2f(0.92f, 3.13f);
    glEnd();
    glLineWidth(1.0f);

    // Building D
    // Main facade
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(236, 238, 240);
    else glColor3ub(78, 90, 112);
    glVertex2f(1.65f, 0.0f);
    glVertex2f(8.95f, 0.0f);
    glVertex2f(8.95f, 4.75f);
    glVertex2f(1.65f, 4.75f);
    glEnd();

    // Rooftop penthouse block (upper-right on D, from draft)
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(152, 168, 184);
    else glColor3ub(52, 64, 86);
    glVertex2f(6.75f, 4.75f);
    glVertex2f(8.45f, 4.75f);
    glVertex2f(8.45f, 5.45f);
    glVertex2f(6.75f, 5.45f);
    glEnd();

    // Building D glass window rows (left wing and right wing)
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(52, 132, 192);
    else glColor3ub(250, 215, 112);
    for (int row = 0; row < 4; row++)
    {
        GLfloat wy1 = 0.60f + row * 0.92f;
        GLfloat wy2 = wy1 + 0.48f;

        // Left wing
        glVertex2f(1.90f, wy1);
        glVertex2f(4.45f, wy1);
        glVertex2f(4.45f, wy2);
        glVertex2f(1.90f, wy2);

        // Right wing
        glVertex2f(5.85f, wy1);
        glVertex2f(8.70f, wy1);
        glVertex2f(8.70f, wy2);
        glVertex2f(5.85f, wy2);
    }
    glEnd();

    // Window vertical dividers on Building D
    glLineWidth(1.2f);
    glBegin(GL_LINES);
    if (isDay) glColor3ub(210, 224, 236);
    else glColor3ub(130, 115, 70);
    for (GLfloat wx = 2.5f; wx < 4.4f; wx += 0.65f)
    {
        glVertex2f(wx, 0.55f);
        glVertex2f(wx, 4.05f);
    }
    for (GLfloat wx = 6.45f; wx < 8.6f; wx += 0.65f)
    {
        glVertex2f(wx, 0.55f);
        glVertex2f(wx, 4.05f);
    }
    glEnd();
    glLineWidth(1.0f);

    // Building D central vertical tower
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(210, 214, 218);
    else glColor3ub(64, 74, 96);
    glVertex2f(4.55f, 0.0f);
    glVertex2f(5.75f, 0.0f);
    glVertex2f(5.75f, 4.95f);
    glVertex2f(4.55f, 4.95f);
    glEnd();

    // Entrance glass on central tower
    glBegin(GL_QUADS);
    if (lightsOn) glColor3ub(255, 225, 130);
    else glColor3ub(42, 95, 140);
    glVertex2f(4.78f, 0.0f);
    glVertex2f(5.52f, 0.0f);
    glVertex2f(5.52f, 0.95f);
    glVertex2f(4.78f, 0.95f);
    glEnd();

    // Bold letter "D" on central tower
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(255, 255, 255);
    else glColor3ub(255, 235, 165);
    glVertex2f(4.85f, 3.65f);
    glVertex2f(5.02f, 3.65f);
    glVertex2f(5.02f, 4.50f);
    glVertex2f(4.85f, 4.50f);
    glEnd();

    // Curved part of "D": one separate quad per segment
    glBegin(GL_QUADS);
    for (int j = 0; j < 20; j++)
    {
        GLfloat a1 = -PI / 2.0f + j * (PI / 20.0f);
        GLfloat a2 = -PI / 2.0f + (j + 1) * (PI / 20.0f);
        glVertex2f(5.02f + 0.25f * cos(a1), 4.075f + 0.265f * sin(a1));
        glVertex2f(5.02f + 0.42f * cos(a1), 4.075f + 0.425f * sin(a1));
        glVertex2f(5.02f + 0.42f * cos(a2), 4.075f + 0.425f * sin(a2));
        glVertex2f(5.02f + 0.25f * cos(a2), 4.075f + 0.265f * sin(a2));
    }
    glEnd();

    // Building D outer frame
    glLineWidth(1.6f);
    glBegin(GL_LINES);
    glColor3ub(55, 70, 88);
        glVertex2f(1.65f, 0.0f);
        glVertex2f(8.95f, 0.0f);
        glVertex2f(8.95f, 0.0f);
        glVertex2f(8.95f, 4.75f);
        glVertex2f(8.95f, 4.75f);
        glVertex2f(1.65f, 4.75f);
        glVertex2f(1.65f, 4.75f);
        glVertex2f(1.65f, 0.0f);
    glEnd();
    glLineWidth(1.0f);

    // Spherical glass building
    GLfloat sx = -3.45f;
    GLfloat sy = 1.50f;
    GLfloat sr = 2.15f;

    // Oval plaza base under sphere
    glBegin(GL_POLYGON);
    if (isDay) glColor3ub(208, 212, 206);
    else glColor3ub(60, 68, 80);
    for (int j = 0; j < 60; j++)
    {
        glVertex2f(
            sx + (2.75f * cos(j * twicePi / 60)),
            -1.05f + (0.42f * sin(j * twicePi / 60))
        );
    }
    glEnd();

    // Cylindrical pedestal / ground columns under sphere
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(120, 134, 148);
    else glColor3ub(42, 52, 70);
    glVertex2f(sx - 1.35f, -1.05f);
    glVertex2f(sx + 1.35f, -1.05f);
    glVertex2f(sx + 1.55f, -0.45f);
    glVertex2f(sx - 1.55f, -0.45f);
    glEnd();

    // Pedestal dark entrance glass
    glBegin(GL_QUADS);
    if (lightsOn) glColor3ub(255, 220, 120);
    else glColor3ub(45, 75, 105);
    glVertex2f(sx - 0.85f, -1.05f);
    glVertex2f(sx + 0.85f, -1.05f);
    glVertex2f(sx + 0.85f, -0.58f);
    glVertex2f(sx - 0.85f, -0.58f);
    glEnd();

    // Main sphere base circle
    glBegin(GL_POLYGON);
    if (isDay) glColor3ub(195, 215, 232);
    else glColor3ub(75, 108, 145);
    for (int j = 0; j < triangleAmount; j++)
    {
        glVertex2f(
            sx + (sr * cos(j * twicePi / triangleAmount)),
            sy + (sr * sin(j * twicePi / triangleAmount))
        );
    }
    glEnd();

    // Horizontal glass & metallic bands clipped smoothly to sphere circle
    int numBands = 10;
    GLfloat bandH = (2.0f * sr) / numBands;
    for (int b = 0; b < numBands; b++)
    {
        GLfloat dyBot = -sr + b * bandH;
        GLfloat dyTop = dyBot + bandH;

        glBegin(GL_POLYGON);
        if (b % 2 == 0)
        {
            if (isDay) glColor3ub(64, 148, 204);
            else glColor3ub(70, 185, 230);
        }
        else
        {
            if (isDay) glColor3ub(218, 230, 240);
            else glColor3ub(95, 126, 165);
        }

        // Left arc bottom-to-top
        for (int s = 0; s <= 10; s++)
        {
            GLfloat dy = dyBot + (dyTop - dyBot) * (s / 10.0f);
            GLfloat widthSquared = sr * sr - dy * dy;
            if (widthSquared < 0.0f)
                widthSquared = 0.0f;
            GLfloat dx = sqrtf(widthSquared);
            glVertex2f(sx - dx, sy + dy);
        }
        // Right arc top-to-bottom
        for (int s = 10; s >= 0; s--)
        {
            GLfloat dy = dyBot + (dyTop - dyBot) * (s / 10.0f);
            GLfloat widthSquared = sr * sr - dy * dy;
            if (widthSquared < 0.0f)
                widthSquared = 0.0f;
            GLfloat dx = sqrtf(widthSquared);
            glVertex2f(sx + dx, sy + dy);
        }
        glEnd();
    }

    // Subtle vertical meridian ribs on sphere (separate line segments)
    glLineWidth(1.2f);
    GLfloat ribScale[] = {-0.62f, -0.25f, 0.15f, 0.55f};
    for (int r = 0; r < 4; r++)
    {
        glBegin(GL_LINES);
        if (isDay) glColor3ub(150, 180, 205);
        else glColor3ub(120, 175, 220);
        for (int s = 0; s < 30; s++)
        {
            for (int end = 0; end <= 1; end++)
            {
                GLfloat dy = -sr + (2.0f * sr) * ((s + end) / 30.0f);
                GLfloat widthSquared = sr * sr - dy * dy;
                if (widthSquared < 0.0f)
                    widthSquared = 0.0f;
                GLfloat dx = ribScale[r] * sqrtf(widthSquared);
                glVertex2f(sx + dx, sy + dy);
            }
        }
        glEnd();
    }

    // Sphere outer outline
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3ub(55, 78, 102);
    for (int j = 0; j < triangleAmount; j++)
    {
        GLfloat a1 = j * twicePi / triangleAmount;
        GLfloat a2 = (j + 1) * twicePi / triangleAmount;
        glVertex2f(sx + (sr * cos(a1)), sy + (sr * sin(a1)));
        glVertex2f(sx + (sr * cos(a2)), sy + (sr * sin(a2)));
    }
    glEnd();
    glLineWidth(1.0f);

    // Amphitheatre
    GLfloat ax = 0.55f;
    GLfloat ay = -0.95f;

    // Outer green landscaped curved wall behind amphitheatre
    glBegin(GL_POLYGON);
    if (isDay) glColor3ub(82, 162, 82);
    else glColor3ub(28, 74, 42);
    glVertex2f(ax, ay);
    for (int j = 0; j <= 50; j++)
    {
        GLfloat ang = j * (PI / 50.0f);
        glVertex2f(ax + 1.95f * cos(ang), ay + 1.55f * sin(ang));
    }
    glEnd();

    // Tiered seating semicircles (outside to inside)
    GLfloat tierRx[] = {1.75f, 1.45f, 1.15f, 0.85f, 0.55f};
    GLfloat tierRy[] = {1.35f, 1.12f, 0.88f, 0.65f, 0.42f};
    for (int t = 0; t < 5; t++)
    {
        glBegin(GL_POLYGON);
        if (t == 4)
        {
            if (isDay) glColor3ub(160, 166, 162);
            else glColor3ub(54, 60, 74);
        }
        else if (t % 2 == 0)
        {
            if (isDay) glColor3ub(224, 224, 218);
            else glColor3ub(92, 96, 110);
        }
        else
        {
            if (isDay) glColor3ub(188, 192, 188);
            else glColor3ub(72, 78, 92);
        }
        glVertex2f(ax, ay);
        for (int j = 0; j <= 50; j++)
        {
            GLfloat ang = j * (PI / 50.0f);
            glVertex2f(ax + tierRx[t] * cos(ang), ay + tierRy[t] * sin(ang));
        }
        glEnd();

        // Step riser outline (separate line segments)
        glBegin(GL_LINES);
        glColor3ub(110, 118, 128);
        for (int j = 0; j < 50; j++)
        {
            GLfloat a1 = j * (PI / 50.0f);
            GLfloat a2 = (j + 1) * (PI / 50.0f);
            glVertex2f(ax + tierRx[t] * cos(a1), ay + tierRy[t] * sin(a1));
            glVertex2f(ax + tierRx[t] * cos(a2), ay + tierRy[t] * sin(a2));
        }
        glEnd();
    }

    // Radial aisle stair lines on amphitheatre
    glBegin(GL_LINES);
    glColor3ub(120, 126, 134);
    for (int a = 1; a <= 3; a++)
    {
        GLfloat ang = a * (PI / 4.0f);
        glVertex2f(ax + tierRx[4] * cos(ang), ay + tierRy[4] * sin(ang));
        glVertex2f(ax + tierRx[0] * cos(ang), ay + tierRy[0] * sin(ang));
    }
    glEnd();

    // Parking lot
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(78, 82, 90);
    else glColor3ub(40, 44, 54);
    glVertex2f(-9.5f, -1.90f);
    glVertex2f(-5.55f, -1.90f);
    glVertex2f(-5.55f, 0.05f);
    glVertex2f(-9.5f, 0.05f);
    glEnd();

    // Parking border, open at the drivable car's bay.
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glColor3ub(230, 230, 220);
    glVertex2f(-7.08f, -1.90f);
    glVertex2f(-9.5f, -1.90f);
    glVertex2f(-9.5f, -1.90f);
    glVertex2f(-9.5f, 0.05f);
    glVertex2f(-9.5f, 0.05f);
    glVertex2f(-5.55f, 0.05f);
    glVertex2f(-5.55f, 0.05f);
    glVertex2f(-5.55f, -1.90f);
    glVertex2f(-5.55f, -1.90f);
    glVertex2f(-6.30f, -1.90f);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(235, 235, 235);
    for (GLfloat px = -8.7f; px <= -6.2f; px += 0.8f)
    {
        glVertex2f(px, -1.90f);
        glVertex2f(px, -1.10f);
        glVertex2f(px, -0.70f);
        glVertex2f(px, 0.05f);
    }
    glEnd();
    glLineWidth(1.0f);

    // Stationary cars in the top row
    const GLfloat parkedCarX[] = {-9.30f, -7.70f};
    const GLfloat parkedCarY = -0.62f;
    for (int c = 0; c < 2; c++)
    {
        glBegin(GL_QUADS);
        if (c == 0) glColor3ub(205, 55, 55);
        else glColor3ub(55, 125, 205);
        glVertex2f(parkedCarX[c], parkedCarY);
        glVertex2f(parkedCarX[c] + 0.48f, parkedCarY);
        glVertex2f(parkedCarX[c] + 0.48f, parkedCarY + 0.55f);
        glVertex2f(parkedCarX[c], parkedCarY + 0.55f);
        glEnd();

        // Car windshield
        glBegin(GL_QUADS);
        glColor3ub(35, 50, 65);
        glVertex2f(parkedCarX[c] + 0.08f, parkedCarY + 0.14f);
        glVertex2f(parkedCarX[c] + 0.40f, parkedCarY + 0.14f);
        glVertex2f(parkedCarX[c] + 0.40f, parkedCarY + 0.38f);
        glVertex2f(parkedCarX[c] + 0.08f, parkedCarY + 0.38f);
        glEnd();
    }

    // Campus road
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(212, 210, 202);
    else glColor3ub(64, 68, 78);
    glVertex2f(-5.55f, -2.50f);
    glVertex2f(9.95f, -2.50f);
    glVertex2f(9.95f, -1.35f);
    glVertex2f(-5.55f, -1.35f);
    glEnd();

    // Left connector path below parking
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(212, 210, 202);
    else glColor3ub(64, 68, 78);
    glVertex2f(-9.95f, -2.50f);
    glVertex2f(-5.55f, -2.50f);
    glVertex2f(-5.55f, -1.95f);
    glVertex2f(-9.95f, -1.95f);
    glEnd();

    // Short ramp between the parking bay and road.
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(169, 172, 173);
    else glColor3ub(57, 61, 71);
    glVertex2f(-7.08f, -2.02f);
    glVertex2f(-6.30f, -2.02f);
    glVertex2f(-6.30f, -1.90f);
    glVertex2f(-7.08f, -1.90f);
    glEnd();

    // Road border lines
    glBegin(GL_LINES);
    glColor3ub(135, 138, 142);
    glVertex2f(-9.95f, -2.50f);
    glVertex2f(9.95f, -2.50f);
    glVertex2f(-5.55f, -1.35f);
    glVertex2f(9.95f, -1.35f);
    glEnd();

    // Lawn and green-roofed wing
    // Green-roofed long building / covered walkway at bottom-left (from draft)
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(228, 232, 236);
    else glColor3ub(70, 82, 102);
    glVertex2f(-9.4f, -8.9f);
    glVertex2f(-2.2f, -8.9f);
    glVertex2f(-2.2f, -6.1f);
    glVertex2f(-9.4f, -6.1f);
    glEnd();

    // Teal-green angled roof panel (matches AIUB photo & draft)
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(78, 178, 148);
    else glColor3ub(38, 96, 86);
    glVertex2f(-9.2f, -7.8f);
    glVertex2f(-2.4f, -7.8f);
    glVertex2f(-2.4f, -6.25f);
    glVertex2f(-9.2f, -6.25f);
    glEnd();

    // Roof skylight ribs
    glBegin(GL_LINES);
    if (isDay) glColor3ub(145, 222, 198);
    else glColor3ub(65, 135, 120);
    for (GLfloat rx = -8.4f; rx <= -3.0f; rx += 0.9f)
    {
        glVertex2f(rx, -7.8f);
        glVertex2f(rx, -6.25f);
    }
    glEnd();

    // Building wall windows below green roof
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(60, 135, 188);
    else glColor3ub(250, 215, 112);
    for (GLfloat wx = -9.0f; wx <= -3.2f; wx += 1.0f)
    {
        glVertex2f(wx, -8.65f);
        glVertex2f(wx + 0.65f, -8.65f);
        glVertex2f(wx + 0.65f, -8.05f);
        glVertex2f(wx, -8.05f);
    }
    glEnd();

    // Garden path & courtyard plot above green-roofed wing
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(132, 194, 110);
    else glColor3ub(42, 76, 52);
    glVertex2f(-9.3f, -5.55f);
    glVertex2f(-2.3f, -5.55f);
    glVertex2f(-2.3f, -3.05f);
    glVertex2f(-9.3f, -3.05f);
    glEnd();

    // Annex 1
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(230, 234, 238);
    else glColor3ub(74, 86, 108);
    glVertex2f(-1.45f, -9.15f);
    glVertex2f(2.05f, -9.15f);
    glVertex2f(2.05f, -2.85f);
    glVertex2f(-1.45f, -2.85f);
    glEnd();

    // Annex 1 roof border
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(78, 172, 145);
    else glColor3ub(38, 92, 82);
    glVertex2f(-1.55f, -3.35f);
    glVertex2f(2.15f, -3.35f);
    glVertex2f(2.15f, -2.85f);
    glVertex2f(-1.55f, -2.85f);
    glEnd();

    // Annex 1 vertical glass facade grid (5 rows x 3 columns)
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(55, 136, 195);
    else glColor3ub(250, 215, 112);
    for (int row = 0; row < 5; row++)
    {
        GLfloat ay1 = -7.95f + row * 0.92f;
        GLfloat ay2 = ay1 + 0.56f;
        for (int col = 0; col < 3; col++)
        {
            GLfloat ax1 = -1.15f + col * 1.02f;
            GLfloat ax2 = ax1 + 0.76f;
            glVertex2f(ax1, ay1);
            glVertex2f(ax2, ay1);
            glVertex2f(ax2, ay2);
            glVertex2f(ax1, ay2);
        }
    }
    glEnd();

    // Annex 1 entrance doorway
    glBegin(GL_QUADS);
    if (lightsOn) glColor3ub(255, 228, 140);
    else glColor3ub(45, 78, 110);
    glVertex2f(-0.20f, -9.15f);
    glVertex2f(0.80f, -9.15f);
    glVertex2f(0.80f, -8.25f);
    glVertex2f(-0.20f, -8.25f);
    glEnd();

    // Annex 1 outline
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glColor3ub(58, 72, 90);
        glVertex2f(-1.45f, -9.15f);
        glVertex2f(2.05f, -9.15f);
        glVertex2f(2.05f, -9.15f);
        glVertex2f(2.05f, -2.85f);
        glVertex2f(2.05f, -2.85f);
        glVertex2f(-1.45f, -2.85f);
        glVertex2f(-1.45f, -2.85f);
        glVertex2f(-1.45f, -9.15f);
    glEnd();
    glLineWidth(1.0f);

    // Playground
    // 1. Upper Court: Blue Basketball / Tennis Court
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(48, 128, 202);
    else glColor3ub(28, 72, 122);
    glVertex2f(2.75f, -5.65f);
    glVertex2f(9.35f, -5.65f);
    glVertex2f(9.35f, -2.85f);
    glVertex2f(2.75f, -2.85f);
    glEnd();

    // Court white lines
    glLineWidth(1.8f);
    glBegin(GL_LINES);
    glColor3ub(245, 248, 250);
        glVertex2f(2.95f, -5.45f);
        glVertex2f(9.15f, -5.45f);
        glVertex2f(9.15f, -5.45f);
        glVertex2f(9.15f, -3.05f);
        glVertex2f(9.15f, -3.05f);
        glVertex2f(2.95f, -3.05f);
        glVertex2f(2.95f, -3.05f);
        glVertex2f(2.95f, -5.45f);
    glEnd();

    glBegin(GL_LINES);
    // Half-court line
    glVertex2f(6.05f, -5.45f);
    glVertex2f(6.05f, -3.05f);
    glEnd();

    // Center circle on blue court
    glBegin(GL_LINES);
    for (int j = 0; j < 40; j++)
    {
        GLfloat a1 = j * twicePi / 40;
        GLfloat a2 = (j + 1) * twicePi / 40;
        glVertex2f(6.05f + 0.55f * cos(a1), -4.25f + 0.55f * sin(a1));
        glVertex2f(6.05f + 0.55f * cos(a2), -4.25f + 0.55f * sin(a2));
    }
    glEnd();

    // Left & right key rectangles
    glBegin(GL_LINES);
        glVertex2f(2.95f, -4.65f);
        glVertex2f(3.95f, -4.65f);
        glVertex2f(3.95f, -4.65f);
        glVertex2f(3.95f, -3.85f);
        glVertex2f(3.95f, -3.85f);
        glVertex2f(2.95f, -3.85f);
        glVertex2f(2.95f, -3.85f);
        glVertex2f(2.95f, -4.65f);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(8.15f, -4.65f);
        glVertex2f(9.15f, -4.65f);
        glVertex2f(9.15f, -4.65f);
        glVertex2f(9.15f, -3.85f);
        glVertex2f(9.15f, -3.85f);
        glVertex2f(8.15f, -3.85f);
        glVertex2f(8.15f, -3.85f);
        glVertex2f(8.15f, -4.65f);
    glEnd();
    glLineWidth(1.0f);

    // 2. Lower Field: Green Football / Sports Field
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(52, 152, 66);
    else glColor3ub(26, 78, 38);
    glVertex2f(2.75f, -9.25f);
    glVertex2f(9.35f, -9.25f);
    glVertex2f(9.35f, -6.05f);
    glVertex2f(2.75f, -6.05f);
    glEnd();

    // Alternating mowed grass stripes
    glBegin(GL_QUADS);
    if (isDay) glColor3ub(64, 168, 78);
    else glColor3ub(32, 92, 46);
    for (int s = 0; s < 3; s++)
    {
        GLfloat sx1 = 3.25f + s * 2.0f;
        GLfloat sx2 = sx1 + 1.0f;
        glVertex2f(sx1, -9.15f);
        glVertex2f(sx2, -9.15f);
        glVertex2f(sx2, -6.15f);
        glVertex2f(sx1, -6.15f);
    }
    glEnd();

    // Football pitch white markings
    glLineWidth(1.8f);
    glBegin(GL_LINES);
    glColor3ub(248, 250, 248);
        glVertex2f(2.95f, -9.05f);
        glVertex2f(9.15f, -9.05f);
        glVertex2f(9.15f, -9.05f);
        glVertex2f(9.15f, -6.25f);
        glVertex2f(9.15f, -6.25f);
        glVertex2f(2.95f, -6.25f);
        glVertex2f(2.95f, -6.25f);
        glVertex2f(2.95f, -9.05f);
    glEnd();

    glBegin(GL_LINES);
    glVertex2f(6.05f, -9.05f);
    glVertex2f(6.05f, -6.25f);
    glEnd();

    glBegin(GL_LINES);
    for (int j = 0; j < 40; j++)
    {
        GLfloat a1 = j * twicePi / 40;
        GLfloat a2 = (j + 1) * twicePi / 40;
        glVertex2f(6.05f + 0.65f * cos(a1), -7.65f + 0.65f * sin(a1));
        glVertex2f(6.05f + 0.65f * cos(a2), -7.65f + 0.65f * sin(a2));
    }
    glEnd();

    // Penalty boxes
    glBegin(GL_LINES);
        glVertex2f(2.95f, -8.35f);
        glVertex2f(3.85f, -8.35f);
        glVertex2f(3.85f, -8.35f);
        glVertex2f(3.85f, -6.95f);
        glVertex2f(3.85f, -6.95f);
        glVertex2f(2.95f, -6.95f);
        glVertex2f(2.95f, -6.95f);
        glVertex2f(2.95f, -8.35f);
    glEnd();
    glBegin(GL_LINES);
        glVertex2f(8.25f, -8.35f);
        glVertex2f(9.15f, -8.35f);
        glVertex2f(9.15f, -8.35f);
        glVertex2f(9.15f, -6.95f);
        glVertex2f(9.15f, -6.95f);
        glVertex2f(8.25f, -6.95f);
        glVertex2f(8.25f, -6.95f);
        glVertex2f(8.25f, -8.35f);
    glEnd();
    glLineWidth(1.0f);

    // Campus trees and pathway lamps
    GLfloat treeX[] = {-5.25f, -1.7f, 2.3f, 9.15f, -8.4f, -5.8f, -3.2f};
    GLfloat treeY[] = {-1.05f, -1.1f, -1.1f, -1.1f, -4.3f, -4.3f, -4.3f};
    for (int t = 0; t < 7; t++)
    {
        // Trunk
        glBegin(GL_QUADS);
        glColor3ub(108, 68, 38);
        glVertex2f(treeX[t] - 0.08f, treeY[t] - 0.35f);
        glVertex2f(treeX[t] + 0.08f, treeY[t] - 0.35f);
        glVertex2f(treeX[t] + 0.06f, treeY[t] + 0.10f);
        glVertex2f(treeX[t] - 0.06f, treeY[t] + 0.10f);
        glEnd();

        // Canopy
        glBegin(GL_POLYGON);
        if (isDay) glColor3ub(46, 148, 62);
        else glColor3ub(22, 76, 38);
        for (int j = 0; j < 30; j++)
        {
            glVertex2f(
                treeX[t] + 0.38f * cos(j * twicePi / 30),
                treeY[t] + 0.35f + 0.38f * sin(j * twicePi / 30)
            );
        }
        glEnd();
    }

    // Pathway lamps glow in the evening and at night.
    GLfloat lampX[] = {-4.2f, -0.4f, 3.8f, 7.2f};
    for (int l = 0; l < 4; l++)
    {
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glColor3ub(65, 72, 82);
        glVertex2f(lampX[l], -1.45f);
        glVertex2f(lampX[l], -0.75f);
        glEnd();
        glLineWidth(1.0f);

        if (lightsOn)
        {
            // Warm ambient light for the lamp heads
            const GLfloat global_ambient[] = {1.0f, 0.88f, 0.50f, 1.0f};
            glEnable(GL_LIGHTING);
            glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);
            glBegin(GL_POLYGON);
            glColor3ub(255, 255, 235);
            for (int j = 0; j < 20; j++)
            {
                glVertex2f(lampX[l] + 0.16f * cos(j * twicePi / 20), -0.72f + 0.16f * sin(j * twicePi / 20));
            }
            glEnd();
            glDisable(GL_LIGHTING);
        }
        else
        {
            glBegin(GL_QUADS);
            glColor3ub(235, 240, 245);
            glVertex2f((lampX[l]) - 0.075f, (-0.72f) - 0.075f);
            glVertex2f((lampX[l]) + 0.075f, (-0.72f) - 0.075f);
            glVertex2f((lampX[l]) + 0.075f, (-0.72f) + 0.075f);
            glVertex2f((lampX[l]) - 0.075f, (-0.72f) + 0.075f);
            glEnd();
        }
    }

    // Drivable car (the local positive x-axis is the front).
    glPushMatrix();
    glTranslatef(carX, carY, 0.0f);
    if (carY > carRoadY)
        glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
    else if (carDirection < 0)
        glRotatef(180.0f, 0.0f, 0.0f, 1.0f);

    // Tires
    glBegin(GL_QUADS);
    glColor3ub(32, 34, 40);
    for (int side = -1; side <= 1; side += 2)
    {
        for (int axle = -1; axle <= 1; axle += 2)
        {
            GLfloat tireX = axle * 0.21f;
            GLfloat tireY = side * 0.17f;
            glVertex2f(tireX - 0.07f, tireY - 0.04f);
            glVertex2f(tireX + 0.07f, tireY - 0.04f);
            glVertex2f(tireX + 0.07f, tireY + 0.04f);
            glVertex2f(tireX - 0.07f, tireY + 0.04f);
        }
    }
    glEnd();

    // Body and windshield
    glBegin(GL_POLYGON);
    glColor3ub(245, 153, 30);
    glVertex2f(-0.35f, -0.11f);
    glVertex2f(-0.28f, -0.17f);
    glVertex2f(0.26f, -0.17f);
    glVertex2f(0.35f, -0.10f);
    glVertex2f(0.35f, 0.10f);
    glVertex2f(0.26f, 0.17f);
    glVertex2f(-0.28f, 0.17f);
    glVertex2f(-0.35f, 0.11f);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(36, 65, 88);
    glVertex2f(-0.17f, -0.12f);
    glVertex2f(0.14f, -0.10f);
    glVertex2f(0.14f, 0.10f);
    glVertex2f(-0.17f, 0.12f);
    glEnd();

    // Headlights and taillights show the current direction.
    glBegin(GL_QUADS);
    if (lightsOn) glColor3ub(255, 247, 170);
    else glColor3ub(246, 246, 230);
    glVertex2f((0.30f) - 0.045f, (-0.095f) - 0.045f);
    glVertex2f((0.30f) + 0.045f, (-0.095f) - 0.045f);
    glVertex2f((0.30f) + 0.045f, (-0.095f) + 0.045f);
    glVertex2f((0.30f) - 0.045f, (-0.095f) + 0.045f);
    glVertex2f((0.30f) - 0.045f, (0.095f) - 0.045f);
    glVertex2f((0.30f) + 0.045f, (0.095f) - 0.045f);
    glVertex2f((0.30f) + 0.045f, (0.095f) + 0.045f);
    glVertex2f((0.30f) - 0.045f, (0.095f) + 0.045f);
    glColor3ub(181, 37, 41);
    glVertex2f((-0.29f) - 0.045f, (-0.095f) - 0.045f);
    glVertex2f((-0.29f) + 0.045f, (-0.095f) - 0.045f);
    glVertex2f((-0.29f) + 0.045f, (-0.095f) + 0.045f);
    glVertex2f((-0.29f) - 0.045f, (-0.095f) + 0.045f);
    glVertex2f((-0.29f) - 0.045f, (0.095f) - 0.045f);
    glVertex2f((-0.29f) + 0.045f, (0.095f) - 0.045f);
    glVertex2f((-0.29f) + 0.045f, (0.095f) + 0.045f);
    glVertex2f((-0.29f) - 0.045f, (0.095f) + 0.045f);
    glEnd();
    glPopMatrix();

    // Moving aeroplane
    glPushMatrix();
    glTranslatef(planeX, planeY, 0.0f);

    // Contrails behind the aeroplane
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    if (isDay) glColor3ub(245, 250, 255);
    else glColor3ub(120, 145, 185);
    glVertex2f(1.15f, 0.08f);
    glVertex2f(4.60f, -0.08f);
    glVertex2f(1.15f, -0.06f);
    glVertex2f(4.20f, -0.22f);
    glEnd();
    glLineWidth(1.0f);

    // Upper far wing
    glBegin(GL_TRIANGLES);
    glColor3ub(175, 190, 208);
    glVertex2f(-0.20f, 0.12f);
    glVertex2f(0.32f, 0.12f);
    glVertex2f(0.58f, 0.45f);
    glEnd();

    // Tail fin
    glBegin(GL_POLYGON);
    glColor3ub(38, 92, 168);
    glVertex2f(0.55f, 0.12f);
    glVertex2f(0.95f, 0.12f);
    glVertex2f(1.15f, 0.56f);
    glVertex2f(0.82f, 0.56f);
    glEnd();

    // Main fuselage
    glBegin(GL_POLYGON);
    if (isDay) glColor3ub(248, 250, 252);
    else glColor3ub(210, 220, 232);
    glVertex2f(-1.12f, -0.04f);
    glVertex2f(-0.85f, -0.14f);
    glVertex2f(0.95f, -0.10f);
    glVertex2f(1.08f, 0.04f);
    glVertex2f(0.92f, 0.14f);
    glVertex2f(-0.72f, 0.14f);
    glVertex2f(-0.98f, 0.06f);
    glEnd();

    // Airline accent stripe along fuselage
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3ub(38, 92, 168);
    glVertex2f(-0.75f, -0.02f);
    glVertex2f(0.92f, 0.00f);
    glEnd();
    glLineWidth(1.0f);

    // Cockpit windshield
    glBegin(GL_POLYGON);
    glColor3ub(40, 82, 128);
    glVertex2f(-0.95f, 0.04f);
    glVertex2f(-0.70f, 0.04f);
    glVertex2f(-0.68f, 0.12f);
    glVertex2f(-0.86f, 0.11f);
    glEnd();

    // Passenger windows
    glBegin(GL_QUADS);
    if (lightsOn) glColor3ub(255, 225, 110);
    else glColor3ub(45, 85, 130);
    for (GLfloat pwx = -0.50f; pwx <= 0.50f; pwx += 0.16f)
    {
        glVertex2f((pwx) - 0.045f, (0.05f) - 0.045f);
        glVertex2f((pwx) + 0.045f, (0.05f) - 0.045f);
        glVertex2f((pwx) + 0.045f, (0.05f) + 0.045f);
        glVertex2f((pwx) - 0.045f, (0.05f) + 0.045f);
    }
    glEnd();

    // Lower near swept wing
    glBegin(GL_POLYGON);
    glColor3ub(195, 208, 222);
    glVertex2f(-0.22f, -0.04f);
    glVertex2f(0.28f, -0.04f);
    glVertex2f(0.62f, -0.46f);
    glVertex2f(0.32f, -0.46f);
    glEnd();

    glPopMatrix();

    // Outer border
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3ub(25, 35, 50);
        glVertex2f(-9.95f, -9.95f);
        glVertex2f(9.95f, -9.95f);
        glVertex2f(9.95f, -9.95f);
        glVertex2f(9.95f, 9.95f);
        glVertex2f(9.95f, 9.95f);
        glVertex2f(-9.95f, 9.95f);
        glVertex2f(-9.95f, 9.95f);
        glVertex2f(-9.95f, -9.95f);
    glEnd();
    glLineWidth(1.0f);

    glutSwapBuffers();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(80, 40);
    glutCreateWindow("AIUB Campus");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutSpecialFunc(SpecialInput);
    glutMouseFunc(handleMouse);
    glutTimerFunc(25, update, 0);
    glutTimerFunc(100, cloudUpdate, 0);
    glutMainLoop();

    return 0;
}
