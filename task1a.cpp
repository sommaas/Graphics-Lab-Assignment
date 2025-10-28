#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdio.h>
#include <stdlib.h>


#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 600


typedef struct {
    int x, y;
} Point;

Point startPoint = {50, 100};
Point endPoint = {550, 500};


void initializeGL() {
    glClearColor(0.1, 0.1, 0.15, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    glPointSize(2.0);
}


void plotPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Bresenham's algorithm for lines with slope between 0 and 1
void drawLineLowSlope(int x0, int y0, int x1, int y1) {
    int deltaX = x1 - x0;
    int deltaY = y1 - y0;
    int stepY = 1;
    
    if (deltaY < 0) {
        stepY = -1;
        deltaY = -deltaY;
    }
    
    int decision = 2 * deltaY - deltaX;
    int y = y0;
    
    for (int x = x0; x <= x1; x++) {
        plotPixel(x, y);
        
        if (decision > 0) {
            y += stepY;
            decision += 2 * (deltaY - deltaX);
        } else {
            decision += 2 * deltaY;
        }
    }
}

// Bresenham's algorithm for lines with slope greater than 1
void drawLineHighSlope(int x0, int y0, int x1, int y1) {
    int deltaX = x1 - x0;
    int deltaY = y1 - y0;
    int stepX = 1;
    
    if (deltaX < 0) {
        stepX = -1;
        deltaX = -deltaX;
    }
    
    int decision = 2 * deltaX - deltaY;
    int x = x0;
    
    for (int y = y0; y <= y1; y++) {
        plotPixel(x, y);
        
        if (decision > 0) {
            x += stepX;
            decision += 2 * (deltaX - deltaY);
        } else {
            decision += 2 * deltaX;
        }
    }
}


void bresenhamLine(int x0, int y0, int x1, int y1) {

    if (abs(y1 - y0) < abs(x1 - x0)) {
        if (x0 > x1) {
            drawLineLowSlope(x1, y1, x0, y0);
        } else {
            drawLineLowSlope(x0, y0, x1, y1);
        }
    } else {
        if (y0 > y1) {
            drawLineHighSlope(x1, y1, x0, y0);
        } else {
            drawLineHighSlope(x0, y0, x1, y1);
        }
    }
}


void renderScene() {
    glClear(GL_COLOR_BUFFER_BIT);
    
  
    glColor3f(0.3, 0.3, 0.3);
    bresenhamLine(0, WINDOW_HEIGHT/2, WINDOW_WIDTH, WINDOW_HEIGHT/2);
    bresenhamLine(WINDOW_WIDTH/2, 0, WINDOW_WIDTH/2, WINDOW_HEIGHT);
    

    glColor3f(0.2, 0.8, 1.0);
    bresenhamLine(startPoint.x, startPoint.y, endPoint.x, endPoint.y);
    

    glColor3f(1.0, 0.3, 0.3);
    glPointSize(6.0);
    plotPixel(startPoint.x, startPoint.y);
    plotPixel(endPoint.x, endPoint.y);
    glPointSize(2.0);
    
    glFlush();
}


void handleKeyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 27: 
        case 'q':
        case 'Q':
            printf("Exiting program...\n");
            exit(0);
            break;
        case 'r':
        case 'R':
        
            startPoint.x = 50; startPoint.y = 100;
            endPoint.x = 550; endPoint.y = 500;
            glutPostRedisplay();
            break;
    }
}


void handleMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        startPoint.x = x;
        startPoint.y = WINDOW_HEIGHT - y;
        printf("Start point set: (%d, %d)\n", startPoint.x, startPoint.y);
    } else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        endPoint.x = x;
        endPoint.y = WINDOW_HEIGHT - y;
        printf("End point set: (%d, %d)\n", endPoint.x, endPoint.y);
        glutPostRedisplay();
    }
}


void displayInstructions() {
    printf("\n========================================\n");
    printf("Task 1a: Bresenham's Line Drawing\n");
    printf("========================================\n");
    printf("Controls:\n");
    printf("  Left Click  : Set start point\n");
    printf("  Right Click : Set end point and draw\n");
    printf("  R           : Reset to default line\n");
    printf("  Q/ESC       : Quit program\n");
    printf("========================================\n\n");
}

int main(int argc, char** argv) {
    displayInstructions();
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(200, 100);
    glutCreateWindow("Task 1a - Bresenham's Line Drawing");
    
    initializeGL();
    
    glutDisplayFunc(renderScene);
    glutKeyboardFunc(handleKeyboard);
    glutMouseFunc(handleMouse);
    
    glutMainLoop();
    return 0;
}
