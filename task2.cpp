#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SCREEN_WIDTH 700
#define SCREEN_HEIGHT 700


int centerX = 350;
int centerY = 350;
int numberOfCircles = 12;
int baseRadius = 25;

void initGraphicsSystem() {
    glClearColor(0.08, 0.08, 0.12, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, SCREEN_WIDTH, 0, SCREEN_HEIGHT);
}

void renderPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Midpoint Circle Algorithm - plots 8 symmetric points
void plot8Points(int xCenter, int yCenter, int dx, int dy) {
    renderPixel(xCenter + dx, yCenter + dy);
    renderPixel(xCenter - dx, yCenter + dy);
    renderPixel(xCenter + dx, yCenter - dy);
    renderPixel(xCenter - dx, yCenter - dy);
    renderPixel(xCenter + dy, yCenter + dx);
    renderPixel(xCenter - dy, yCenter + dx);
    renderPixel(xCenter + dy, yCenter - dx);
    renderPixel(xCenter - dy, yCenter - dx);
}


void drawCircleOutline(int xCenter, int yCenter, int radius) {
    int x = 0;
    int y = radius;
    int decisionParam = 1 - radius;
    
    plot8Points(xCenter, yCenter, x, y);
    
    while (x < y) {
        x++;
        
        if (decisionParam < 0) {
            decisionParam += 2 * x + 1;
        } else {
            y--;
            decisionParam += 2 * (x - y) + 1;
        }
        
        plot8Points(xCenter, yCenter, x, y);
    }
}


void drawCircleWithThickness(int xCenter, int yCenter, int radius, int thick) {
    int startRadius = radius - thick / 2;
    int endRadius = radius + thick / 2;
    
    for (int r = startRadius; r <= endRadius; r++) {
        if (r > 0) {
            drawCircleOutline(xCenter, yCenter, r);
        }
    }
}


void applyColorGradient(int circleIndex, int totalCircles) {
    float ratio = (float)circleIndex / (float)(totalCircles - 1);
    
 
    float red = 1.0f - ratio;
    float green = 0.3f * sin(ratio * 3.14159f);
    float blue = ratio;
    
    glColor3f(red, green, blue);
}


void renderConcentricCircles() {
    glClear(GL_COLOR_BUFFER_BIT);
    

    glColor3f(0.5, 0.5, 0.5);
    glPointSize(4.0);
    renderPixel(centerX, centerY);
    glPointSize(1.0);
    
   
    for (int i = 0; i < numberOfCircles; i++) {
        int currentRadius = baseRadius + (i * baseRadius);
        int currentThickness = 2 + (i / 2);
        
        applyColorGradient(i, numberOfCircles);
        drawCircleWithThickness(centerX, centerY, currentRadius, currentThickness);
    }
    
  
    glColor3f(0.9, 0.9, 0.9);
    glRasterPos2i(10, SCREEN_HEIGHT - 25);
    char info[100];
    sprintf(info, "Circles: %d | Base Radius: %d", numberOfCircles, baseRadius);
    for (char* c = info; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
    
    glFlush();
}


void processKeyboard(unsigned char key, int x, int y) {
    switch(key) {
        case '+':
        case '=':
            numberOfCircles++;
            printf("Number of circles: %d\n", numberOfCircles);
            glutPostRedisplay();
            break;
        case '-':
        case '_':
            if (numberOfCircles > 2) {
                numberOfCircles--;
                printf("Number of circles: %d\n", numberOfCircles);
                glutPostRedisplay();
            }
            break;
        case 'w':
        case 'W':
            baseRadius += 5;
            printf("Base radius: %d\n", baseRadius);
            glutPostRedisplay();
            break;
        case 's':
        case 'S':
            if (baseRadius > 10) {
                baseRadius -= 5;
                printf("Base radius: %d\n", baseRadius);
                glutPostRedisplay();
            }
            break;
        case 'r':
        case 'R':
            numberOfCircles = 12;
            baseRadius = 25;
            centerX = SCREEN_WIDTH / 2;
            centerY = SCREEN_HEIGHT / 2;
            printf("Reset to defaults\n");
            glutPostRedisplay();
            break;
        case 27: // ESC
        case 'q':
        case 'Q':
            exit(0);
            break;
    }
}


void processMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        centerX = x;
        centerY = SCREEN_HEIGHT - y;
        printf("Center moved to: (%d, %d)\n", centerX, centerY);
        glutPostRedisplay();
    }
}

void showInstructions() {
    printf("\n==========================================\n");
    printf("Task 2: Concentric Circles with Gradient\n");
    printf("==========================================\n");
    printf("Controls:\n");
    printf("  +/-         : Add/Remove circles\n");
    printf("  W/S         : Increase/Decrease radius\n");
    printf("  Left Click  : Move center\n");
    printf("  R           : Reset\n");
    printf("  Q/ESC       : Exit\n");
    printf("==========================================\n\n");
}

int main(int argc, char** argv) {
    showInstructions();
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    glutInitWindowPosition(150, 50);
    glutCreateWindow("Task 2 - Concentric Circles with Gradient");
    
    initGraphicsSystem();
    glutDisplayFunc(renderConcentricCircles);
    glutKeyboardFunc(processKeyboard);
    glutMouseFunc(processMouse);
    
    glutMainLoop();
    return 0;
}
