# CSE 426 Graphics Lab Assignment
**Course:** CSE 426 - Computer Graphics Lab  
**Semester:** Spring 2025  
**Student Name:** Soma Das  
**Student ID:** 21201111
**Section:** C1

## Task Solutions

### Task #01: Bresenham's Line Drawing Algorithm

#### Task 1a: Standard Line Drawing
**Description:** Implementation of the classic Bresenham's Line Drawing Algorithm that handles all line orientations (positive and negative slopes, vertical, and horizontal lines).

**Features:**
- Handles all octants and line orientations
- Efficient integer-only arithmetic
- Supports steep and shallow slopes

---

#### Task 1b: Thick Line Drawing
**Description:** Extended implementation of Bresenham's algorithm that draws lines with variable thickness using perpendicular offset technique.

**Features:**
- Adjustable line thickness
- Uses perpendicular vector calculation
- Interactive thickness control with keyboard
- Handles edge cases (zero-length lines)

**Controls:**
- Press `+` to increase thickness
- Press `-` to decrease thickness
- Press `q` to quit

---

### Task #02: Concentric Circles with Gradient

**Description:** Implementation of Midpoint Circle Drawing Algorithm to create multiple concentric circles with increasing radius, thickness, and smooth color gradients.

**Features:**
- Midpoint circle algorithm with 8-way symmetry
- Dynamic circle thickness based on radius
- Smooth RGB color gradient (red to blue transition)
- Multiple concentric circles

---

### Task #03: Liang-Barsky Line Clipping

**Description:** Implementation of Liang-Barsky Line Clipping Algorithm for clipping multiple line segments against a rectangular clipping window.

**Features:**
- Parametric line clipping approach
- Handles all clipping cases:
  - Lines fully inside the window
  - Lines fully outside the window
  - Lines partially intersecting the window
- Visual differentiation:
  - Original lines shown in RED
  - Clipped portions shown in GREEN
  - Clipping window shown in WHITE

**Test Cases:**
- Line 1: Diagonal line crossing the window
- Line 2: Vertical line intersecting window
- Line 3: Line completely inside window
- Line 4: Diagonal line from opposite corners
- Line 5: Line completely outside window

---

## Dependencies
- OpenGL
- GLUT (OpenGL Utility Toolkit)
- Standard C libraries (stdio, stdlib, math)

