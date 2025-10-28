#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIN_WIDTH 600
#define WIN_HEIGHT 600


int thickness = 5;
typedef struct { int x, y; } Coordinate;
Coordinate p1 = {100, 150}, p2 = {500, 450};

void setupGraphics() {
    glClearColor(0.05, 0.05, 0.1, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_WIDTH, 0, WIN_HEIGHT);
    glPointSize(1.5);
}

void setPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}


void renderLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int error = dx - dy;
    
    int currentX = x1;
    int currentY = y1;
    
    while (1) {
        setPixel(currentX, currentY);
        
        if (currentX == x2 && currentY == y2) break;
        
        int doubleError = 2 * error;
        
        if (doubleError > -dy) {
            error -= dy;
            currentX += sx;
        }
        
        if (doubleError < dx) {
            error += dx;
            currentY += sy;
        }
    }
}


void renderThickLine(int x1, int y1, int x2, int y2, int width) {
    if (x1 == x2 && y1 == y2) {
       
        for (int i = -width/2; i <= width/2; i++) {
            for (int j = -width/2; j <= width/2; j++) {
                setPixel(x1 + i, y1 + j);
            }
        }
        return;
    }
    

    double dx = x2 - x1;
    double dy = y2 - y1;
    double length = sqrt(dx * dx + dy * dy);
    

    double normalX = -dy / length;
    double normalY = dx / length;
    

    int halfWidth = width / 2;
    for (int offset = -halfWidth; offset <= halfWidth; offset++) {
        int offsetX = (int)(normalX * offset + 0.5);
        int offsetY = (int)(normalY * offset + 0.5);
        renderLine(x1 + offsetX, y1 + offsetY, x2 + offsetX, y2 + offsetY);
    }
}


void displayContent() {
    glClear(GL_COLOR_BUFFER_BIT);
    

    glColor3f(0.2, 0.2, 0.25);
    for (int i = 0; i <= WIN_WIDTH; i += 50) {
        renderLine(i, 0, i, WIN_HEIGHT);
    }
    for (int i = 0; i <= WIN_HEIGHT; i += 50) {
        renderLine(0, i, WIN_WIDTH, i);
    }
    
    
    glColor3f(1.0, 0.8, 0.2);
    renderThickLine(p1.x, p1.y, p2.x, p2.y, thickness);
    

    glColor3f(0.9, 0.2, 0.2);
    glPointSize(8.0);
    setPixel(p1.x, p1.y);
    setPixel(p2.x, p2.y);
    glPointSize(1.5);
    

    char info[50];
    sprintf(info, "Thickness: %d pixels", thickness);
    glColor3f(0.8, 0.8, 0.8);
    glRasterPos2i(10, WIN_HEIGHT - 20);
    for (char* c = info; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
    
    glFlush();
}


void keyboardHandler(unsigned char key, int x, int y) {
    switch(key) {
        case '+':
        case '=':
            thickness++;
            printf("Thickness increased to: %d\n", thickness);
            glutPostRedisplay();
            break;
        case '-':
        case '_':
            if (thickness > 1) {
                thickness--;
                printf("Thickness decreased to: %d\n", thickness);
                glutPostRedisplay();
            }
            break;
        case 'r':
        case 'R':
            thickness = 5;
            p1.x = 100; p1.y = 150;
            p2.x = 500; p2.y = 450;
            printf("Reset to defaults\n");
            glutPostRedisplay();
            break;
        case 27: 
        case 'q':
        case 'Q':
            exit(0);
            break;
    }
}


void mouseHandler(int button, int state, int x, int y) {
    int yCoord = WIN_HEIGHT - y;
    
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        p1.x = x;
        p1.y = yCoord;
        printf("First point: (%d, %d)\n", p1.x, p1.y);
    } else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        p2.x = x;
        p2.y = yCoord;
        printf("Second point: (%d, %d)\n", p2.x, p2.y);
        glutPostRedisplay();
    }
}

void printUsage() {
    printf("\n==========================================\n");
    printf("Task 1b: Thick Line Drawing\n");
    printf("==========================================\n");
    printf("Controls:\n");
    printf("  +/-         : Increase/Decrease thickness\n");
    printf("  Left Click  : Set first point\n");
    printf("  Right Click : Set second point\n");
    printf("  R           : Reset\n");
    printf("  Q/ESC       : Exit\n");
    printf("==========================================\n\n");
}

int main(int argc, char** argv) {
    printUsage();
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIN_WIDTH, WIN_HEIGHT);
    glutInitWindowPosition(250, 100);
    glutCreateWindow("Task 1b - Thick Line Drawing");
    
    setupGraphics();
    glutDisplayFunc(displayContent);
    glutKeyboardFunc(keyboardHandler);
    glutMouseFunc(mouseHandler);
    
    glutMainLoop();
    return 0;
}
