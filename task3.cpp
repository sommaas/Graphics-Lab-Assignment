#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdio.h>
#include <stdlib.h>

#define DISPLAY_WIDTH 650
#define DISPLAY_HEIGHT 650
#define MAX_LINE_COUNT 15


typedef struct {
    float x1, y1, x2, y2;
    int isVisible;
} LineSegment;


float clipMinX = 150.0f;
float clipMinY = 150.0f;
float clipMaxX = 500.0f;
float clipMaxY = 500.0f;


LineSegment lineList[MAX_LINE_COUNT];
int totalLines = 0;

void setupOpenGL() {
    glClearColor(0.12, 0.12, 0.15, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, DISPLAY_WIDTH, 0, DISPLAY_HEIGHT);
    glPointSize(2.0);
}

void drawPoint(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Basic line drawing using Bresenham
void renderLineSegment(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    
    int x = x1, y = y1;
    
    while (1) {
        drawPoint(x, y);
        
        if (x == x2 && y == y2) break;
        
        int e2 = 2 * err;
        
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

// Parametric clipping test for Liang-Barsky
int performClipTest(float p, float q, float *paramT1, float *paramT2) {
    if (p == 0.0f) {
        return (q >= 0.0f);
    }
    
    float r = q / p;
    
    if (p < 0.0f) {
        if (r > *paramT2) {
            return 0;
        }
        if (r > *paramT1) {
            *paramT1 = r;
        }
    } else {
        if (r < *paramT1) {
            return 0;
        }
        if (r < *paramT2) {
            *paramT2 = r;
        }
    }
    
    return 1;
}

// Liang-Barsky clipping algorithm
int clipLineSegment(float x1, float y1, float x2, float y2,
                    float *clippedX1, float *clippedY1,
                    float *clippedX2, float *clippedY2) {
    float deltaX = x2 - x1;
    float deltaY = y2 - y1;
    float t1 = 0.0f;
    float t2 = 1.0f;
    
  
    if (performClipTest(-deltaX, x1 - clipMinX, &t1, &t2)) {
        if (performClipTest(deltaX, clipMaxX - x1, &t1, &t2)) {
            if (performClipTest(-deltaY, y1 - clipMinY, &t1, &t2)) {
                if (performClipTest(deltaY, clipMaxY - y1, &t1, &t2)) {
               
                    *clippedX1 = x1 + t1 * deltaX;
                    *clippedY1 = y1 + t1 * deltaY;
                    *clippedX2 = x1 + t2 * deltaX;
                    *clippedY2 = y1 + t2 * deltaY;
                    return 1;
                }
            }
        }
    }
    
    return 0; 
}

// Draw the clipping window
void drawClippingBoundary() {
    glColor3f(0.9, 0.9, 0.9);
    glLineWidth(2.0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(clipMinX, clipMinY);
    glVertex2f(clipMaxX, clipMinY);
    glVertex2f(clipMaxX, clipMaxY);
    glVertex2f(clipMinX, clipMaxY);
    glEnd();
    glLineWidth(1.0);
}


void displayScene() {
    glClear(GL_COLOR_BUFFER_BIT);
    

    drawClippingBoundary();
    

    for (int i = 0; i < totalLines; i++) {
        float cx1, cy1, cx2, cy2;
        

        glColor3f(0.9, 0.2, 0.2);
        renderLineSegment((int)lineList[i].x1, (int)lineList[i].y1,
                         (int)lineList[i].x2, (int)lineList[i].y2);
        
   
        if (clipLineSegment(lineList[i].x1, lineList[i].y1,
                           lineList[i].x2, lineList[i].y2,
                           &cx1, &cy1, &cx2, &cy2)) {
         
            glColor3f(0.2, 0.9, 0.3);
            glLineWidth(3.0);
            
       
            for (int offset = -1; offset <= 1; offset++) {
                renderLineSegment((int)cx1 + offset, (int)cy1,
                                 (int)cx2 + offset, (int)cy2);
                renderLineSegment((int)cx1, (int)cy1 + offset,
                                 (int)cx2, (int)cy2 + offset);
            }
            
            glLineWidth(1.0);
        }
    }
    

    glColor3f(0.9, 0.9, 0.9);
    glRasterPos2i(10, DISPLAY_HEIGHT - 25);
    char legend1[] = "Red: Original Lines | Green: Clipped Lines";
    for (char* c = legend1; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
    
    glRasterPos2i(10, DISPLAY_HEIGHT - 45);
    char legend2[50];
    sprintf(legend2, "Total Lines: %d", totalLines);
    for (char* c = legend2; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
    
    glFlush();
}


void initializeTestLines() {
    totalLines = 7;
    
    // Line 0: Diagonal crossing window
    lineList[0].x1 = 50; lineList[0].y1 = 200;
    lineList[0].x2 = 600; lineList[0].y2 = 450;
    
    // Line 1: Vertical line intersecting
    lineList[1].x1 = 300; lineList[1].y1 = 50;
    lineList[1].x2 = 300; lineList[1].y2 = 600;
    
    // Line 2: Completely inside
    lineList[2].x1 = 250; lineList[2].y1 = 250;
    lineList[2].x2 = 400; lineList[2].y2 = 350;
    
    // Line 3: Diagonal opposite direction
    lineList[3].x1 = 100; lineList[3].y1 = 550;
    lineList[3].x2 = 550; lineList[3].y2 = 100;
    
    // Line 4: Completely outside
    lineList[4].x1 = 10; lineList[4].y1 = 10;
    lineList[4].x2 = 80; lineList[4].y2 = 80;
    
    // Line 5: Horizontal crossing
    lineList[5].x1 = 50; lineList[5].y1 = 325;
    lineList[5].x2 = 600; lineList[5].y2 = 325;
    
    // Line 6: Partially outside on right
    lineList[6].x1 = 400; lineList[6].y1 = 200;
    lineList[6].x2 = 600; lineList[6].y2 = 400;
}


void handleKeyPress(unsigned char key, int x, int y) {
    switch(key) {
        case 'c':
        case 'C':
      
            totalLines = 0;
            printf("All lines cleared\n");
            glutPostRedisplay();
            break;
        case 'r':
        case 'R':
     
            initializeTestLines();
            printf("Test lines reloaded\n");
            glutPostRedisplay();
            break;
        case 27: // ESC
        case 'q':
        case 'Q':
            exit(0);
            break;
    }
}


int clickCount = 0;
float tempX1, tempY1;

void handleMouseClick(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        float mouseX = (float)x;
        float mouseY = (float)(DISPLAY_HEIGHT - y);
        
        if (clickCount == 0) {
            tempX1 = mouseX;
            tempY1 = mouseY;
            clickCount = 1;
            printf("First point: (%.0f, %.0f)\n", tempX1, tempY1);
        } else {
            if (totalLines < MAX_LINE_COUNT) {
                lineList[totalLines].x1 = tempX1;
                lineList[totalLines].y1 = tempY1;
                lineList[totalLines].x2 = mouseX;
                lineList[totalLines].y2 = mouseY;
                totalLines++;
                printf("Line added: (%.0f, %.0f) to (%.0f, %.0f)\n",
                       tempX1, tempY1, mouseX, mouseY);
                glutPostRedisplay();
            }
            clickCount = 0;
        }
    }
}

void printInstructions() {
    printf("\n==========================================\n");
    printf("Task 3: Liang-Barsky Line Clipping\n");
    printf("==========================================\n");
    printf("Controls:\n");
    printf("  Left Click  : Add custom line (2 clicks)\n");
    printf("  C           : Clear all lines\n");
    printf("  R           : Reload test lines\n");
    printf("  Q/ESC       : Exit\n");
    printf("==========================================\n");
    printf("Clipping Window: (%.0f,%.0f) to (%.0f,%.0f)\n",
           clipMinX, clipMinY, clipMaxX, clipMaxY);
    printf("==========================================\n\n");
}

int main(int argc, char** argv) {
    printInstructions();
    
    initializeTestLines();
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(DISPLAY_WIDTH, DISPLAY_HEIGHT);
    glutInitWindowPosition(200, 50);
    glutCreateWindow("Task 3 - Liang-Barsky Line Clipping");
    
    setupOpenGL();
    glutDisplayFunc(displayScene);
    glutKeyboardFunc(handleKeyPress);
    glutMouseFunc(handleMouseClick);
    
    glutMainLoop();
    return 0;
}
