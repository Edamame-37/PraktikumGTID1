/*
 Nama : Rafa Azlan
 NIM  : 24060124140126
 Lab  : D1
*/

#include <math.h> 
#include <GL/glut.h>
#include <stdio.h> 
#include <string.h> 
#include <stdlib.h> 

#define PI 3.14

float angle = 0.0, deltaAngle = 0.0, ratio;
float x = 5.0f, y = 10.0f, z = 40.0f; // posisi awal kamera 
float lx = 0.0f, ly = 0.0f, lz = -1.0f;
int deltaMove = 0, h, w;
static int rotAngleX = 0, rotAngleY = 0, rotAngleZ = 0;

float posXBadan = 10, posXKotak = 0, posYBadan = 7, posYKotak = 6;
float rotTangan1 = 0.0, rotTangan2 = 0.0, rotTangan3 = 0.0, rotTangan4 = 0.0;
int kick = 0, roll = 0, hit = 0, gerakTangan = 0, drop = 0, bring = 0, grab = 0, tabrak = 0;
float jarak = 1;

GLUquadricObj* IDquadric;

// Variable untuk pencahayaan 
const GLfloat light_ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
const GLfloat light_diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_position[] = { 0.0f, 20.0f, 10.0f, 1.0f };
const GLfloat mat_ambient[] = { 0.7f, 0.7f, 0.7f, 1.0f };
const GLfloat mat_diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
const GLfloat mat_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat high_shininess[] = { 100.0f };

void init(void) {
    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    IDquadric = gluNewQuadric();
    gluQuadricNormals(IDquadric, GLU_SMOOTH);
    gluQuadricTexture(IDquadric, GL_TRUE);
}

void Reshape(int w1, int h1) {
    if (h1 == 0) h1 = 1;
    w = w1;
    h = h1;
    ratio = 1.0f * w / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(45, ratio, 0.1, 1000);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(x, y, z, x + lx, y + ly, z + lz, 0.0f, 1.0f, 0.0f);
}

void orientMe(float ang) {
    lx = sin(ang / 10);
    lz = -cos(ang / 10);
    glLoadIdentity();
    gluLookAt(x, y, z, x + lx, y + ly, z + lz, 0.0f, 1.0f, 0.0f);
}

void moveMeFlat(int i) {
    x = x + i * (lx) * 0.5f;
    z = z + i * (lz) * 0.5f;
    glLoadIdentity();
    gluLookAt(x, y, z, x + lx, y + ly, z + lz, 0.0f, 1.0f, 0.0f);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 'w': rotAngleX += 2; break;
    case 's': rotAngleX -= 2; break;
    case 'a': rotAngleY += 2; break;
    case 'd': rotAngleY -= 2; break;
    case 'q': rotAngleZ += 2; break;
    case 'e': rotAngleZ -= 2; break;
    case 'o':
        if (drop == 0) {
            if (posXBadan > 4) {
                posXBadan -= 1;
                if (bring == 1) { posXKotak -= 1; }
            }
        } else {
            if (posXBadan > posXKotak + 3) { posXBadan -= 1; }
        }
        break;
    case 'p':
        posXBadan += 1;
        if (bring == 1) { posXKotak += 1; }
        break;
    case 'g': gerakTangan = 1; break;
    case 't':
        if (posXBadan >= 8) {
            drop = 1;
            gerakTangan = 3;
        }
        break;
    case 32: // Reset
        rotAngleX = rotAngleY = rotAngleZ = 0;
        posXBadan = 10, posXKotak = 0, posYBadan = 7, posYKotak = 6;
        rotTangan1 = rotTangan2 = rotTangan3 = rotTangan4 = 0;
        kick = roll = gerakTangan = drop = hit = bring = grab = 0;
        break;
    case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void pressKey(int k, int x, int y) {
    switch (k) {
    case GLUT_KEY_UP: deltaMove = 1; break;
    case GLUT_KEY_DOWN: deltaMove = -1; break;
    case GLUT_KEY_LEFT: deltaAngle = -0.01f; break;
    case GLUT_KEY_RIGHT: deltaAngle = 0.01f; break;
    }
}

void releaseKey(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_UP: if (deltaMove > 0) deltaMove = 0; break;
    case GLUT_KEY_DOWN: if (deltaMove < 0) deltaMove = 0; break;
    case GLUT_KEY_LEFT: if (deltaAngle < 0.0f) deltaAngle = 0.0f; break;
    case GLUT_KEY_RIGHT: if (deltaAngle > 0.0f) deltaAngle = 0.0f; break;
    }
}

void lighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, high_shininess);
}

void Grid() {
    glDisable(GL_LIGHTING);
    glColor3f(0.5, 0.5, 0.5);
    glBegin(GL_LINES);
    for (float i = -50; i <= 50; i += 2) {
        glVertex3f(i, 0, -50); glVertex3f(i, 0, 50);
        glVertex3f(-50, 0, i); glVertex3f(50, 0, i);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void Grid2() {
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(-50, 0, 50); glVertex3f(-50, 0, -50);
    glVertex3f(50, 0, -50); glVertex3f(50, 0, 50);
    glEnd();
    glEnable(GL_LIGHTING);
}

void Balok(float panjang, float lebar, float tinggi) {
    float p = panjang / 2;
    float l = lebar / 2;
    float t = tinggi / 2;

    glBegin(GL_QUADS);
    // Depan
    glNormal3f(0, 0, 1);
    glVertex3f(-p, 0, l); glVertex3f(p, 0, l); glVertex3f(p, -t * 2, l); glVertex3f(-p, -t * 2, l);
    // Belakang
    glNormal3f(0, 0, -1);
    glVertex3f(-p, 0, -l); glVertex3f(p, 0, -l); glVertex3f(p, -t * 2, -l); glVertex3f(-p, -t * 2, -l);
    // Atas
    glNormal3f(0, 1, 0);
    glVertex3f(-p, 0, -l); glVertex3f(p, 0, -l); glVertex3f(p, 0, l); glVertex3f(-p, 0, l);
    // Bawah
    glNormal3f(0, -1, 0);
    glVertex3f(-p, -t * 2, -l); glVertex3f(p, -t * 2, -l); glVertex3f(p, -t * 2, l); glVertex3f(-p, -t * 2, l);
    // Kanan
    glNormal3f(1, 0, 0);
    glVertex3f(p, 0, l); glVertex3f(p, 0, -l); glVertex3f(p, -t * 2, -l); glVertex3f(p, -t * 2, l);
    // Kiri
    glNormal3f(-1, 0, 0);
    glVertex3f(-p, 0, l); glVertex3f(-p, 0, -l); glVertex3f(-p, -t * 2, -l); glVertex3f(-p, -t * 2, l);
    glEnd();
}

void perubahKotak() {
    if (drop == 1 && grab == 1) {
        if (posYKotak >= 3) { posYKotak -= 0.1f; }
        else {
            bring = 0;
            hit = 0;
            grab = 0;
        }
    }
}

void pengubahTangan() {
    if (posXBadan > 4.1 || posXBadan < 3.9) { hit = 0; }
    else { hit = 1; }

    if (hit == 1 && grab == 1) { bring = 1; }

    // Memegang
    if (gerakTangan == 1) {
        if (rotTangan1 >= -90) { rotTangan1 -= 0.1f; }
        else { gerakTangan = 2; }
    }
    if (gerakTangan == 2) {
        if (rotTangan2 >= -90) { rotTangan2 -= 0.1f; }
        if (rotTangan2 < -90 && hit == 1) { grab = 1; }
    }
    // Melepas
    if (gerakTangan == 3) {
        if (rotTangan2 <= 0) { rotTangan2 += 0.1f; }
        else { gerakTangan = 4; }
    }
    if (gerakTangan == 4) {
        if (rotTangan1 <= 0) { rotTangan1 += 0.1f; }
        else { gerakTangan = 0; }
    }
}

void Object() {
    // Meja
    glPushMatrix();
    glColor3f(0.1, 0.1, 0.2);
    glTranslatef(0, 3, 0);
    Balok(5, 5, 3);
    glPopMatrix();

    // Kotak pink
    glPushMatrix();
    perubahKotak();
    glColor3f(0.8, 0.3, 0.3);
    glTranslatef(posXKotak, posYKotak, 0);
    Balok(3, 3, 3);
    glPopMatrix();

    // Badan & Tangan
    glPushMatrix();
    pengubahTangan();
    glColor3f(0.3, 0.3, 0.8);
    glTranslatef(posXBadan, posYBadan, 0);
    Balok(3, 3, 7); // Badan

    // Tangan kiri
    glPushMatrix();
    glColor3f(0.2, 0.5, 0.2);
    glTranslatef(0, -2, 2.5);
    glRotatef(rotTangan1, 1, 0, 0);
    glRotatef(rotTangan2, 0, 0, 1);
    Balok(2, 2, 4);
    glPopMatrix();

    // Tangan kanan
    glPushMatrix();
    glColor3f(0.2, 0.5, 0.2);
    glTranslatef(0, -2, -2.5);
    glRotatef(-rotTangan1, 1, 0, 0);
    glRotatef(rotTangan2, 0, 0, 1);
    Balok(2, 2, 4);
    glPopMatrix();

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (deltaMove) moveMeFlat(deltaMove);
    if (deltaAngle) {
        angle += deltaAngle;
        orientMe(angle);
    }

    glPushMatrix();
    glRotated(rotAngleX + 10, 1, 0, 0);
    glRotated(rotAngleY, 0, 1, 0);
    glRotated(rotAngleZ, 0, 0, 1);

    Grid();
    Grid2();
    Object();

    glPopMatrix();
    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Grab Animation Simulation");

    init();
    lighting();

    glutSpecialFunc(pressKey);
    glutSpecialUpFunc(releaseKey);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(display);
    glutReshapeFunc(Reshape);

    glutMainLoop();
    return(0);
}
