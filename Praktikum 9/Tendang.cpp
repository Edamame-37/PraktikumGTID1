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
float x = -5.0f, y = 12.0f, z = 40.0f; // posisi awal kamera 
float lx = 0.0f, ly = 0.0f, lz = -1.0f;
int deltaMove = 0, h, w;
static int rotAngleX = 0, rotAngleY = 0, rotAngleZ = 0;

float posXKaki = 10, posXBola = -10, posYKaki = 6, posYBola = -5;
float rotKaki = 0.0;
int kick = 0, roll = 0, touch = 0;
float jarak = 1.0;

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
        posXKaki -= 1;
        if (posXBola < -2.9) { posXBola += 1; }
        break;
    case 'p':
        posXKaki += 1;
        posXBola -= 1;
        break;
    case 'k': kick = 1; break;
    case 32: // Spacebar to reset
        rotAngleX = rotAngleY = rotAngleZ = 0;
        posXKaki = 10; posXBola = -10; posYKaki = 6; posYBola = -5;
        rotKaki = kick = roll = touch = 0;
        jarak = 1.0;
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
    glEnable(GL_DEPTH_TEST);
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
    double i;
    const float Z_MIN = -50, Z_MAX = 50;
    const float X_MIN = -50, X_MAX = 50;
    const float gap = 2;
    glDisable(GL_LIGHTING); // Disable lighting for grid lines
    glColor3f(0.5, 0.5, 0.5);
    glBegin(GL_LINES);
    for (i = Z_MIN; i <= Z_MAX; i += gap) {
        glVertex3f(i, 0, Z_MIN);
        glVertex3f(i, 0, Z_MAX);
    }
    for (i = X_MIN; i <= X_MAX; i += gap) {
        glVertex3f(X_MIN, 0, i);
        glVertex3f(X_MAX, 0, i);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void Balok(float panjang, float lebar, float tinggi) {
    float p = panjang / 2;
    float l = lebar / 2;
    float t = tinggi / 2;

    glBegin(GL_QUADS);
    // depan
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-p, 0, l); glVertex3f(p, 0, l); glVertex3f(p, -t * 2, l); glVertex3f(-p, -t * 2, l);
    // belakang
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-p, 0, -l); glVertex3f(p, 0, -l); glVertex3f(p, -t * 2, -l); glVertex3f(-p, -t * 2, -l);
    // atas
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-p, 0, -l); glVertex3f(p, 0, -l); glVertex3f(p, 0, l); glVertex3f(-p, 0, l);
    // bawah
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-p, -t * 2, -l); glVertex3f(p, -t * 2, -l); glVertex3f(p, -t * 2, l); glVertex3f(-p, -t * 2, l);
    // kanan
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-p, -t * 2, -l); glVertex3f(-p, -t * 2, l); glVertex3f(-p, 0, l); glVertex3f(-p, 0, -l);
    // kiri
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(p, -t * 2, -l); glVertex3f(p, -t * 2, l); glVertex3f(p, 0, l); glVertex3f(p, 0, -l);
    glEnd();
}

void pergerakanKaki() {
    // 1. Tarik kaki ke belakang
    if (kick == 1) {
        if (rotKaki <= 45) { rotKaki += 0.5f; }
        else { kick = 2; }
    }
    
    // Cek kontak bola
    if (posXBola > -2.9) { touch = 1; } 
    else if (posXBola < -12) { touch = 0; }

    // 2. Ayunkan kaki ke depan
    if (kick == 2) {
        if (rotKaki >= -90) {
            rotKaki -= 2.0f;
            if (rotKaki < 1 && touch == 1) { roll = 1; }
        } else {
            kick = 3;
        }
    }
    // 3. Kembalikan kaki ke posisi semula
    if (kick == 3) {
        if (rotKaki <= 0) { rotKaki += 1.0f; }
        else { kick = 0; }
    }
}

void pergerakanBola() {
    if (roll == 1) {
        if (jarak > 0) {
            posXBola -= 0.5f; 
            jarak -= 0.02f; 
        } else {
            roll = 0;
            jarak = 1.0;
        }
    }
}

void Object() {
    glPushMatrix();
    glTranslatef(posXKaki, posYKaki, 0);

    // Kaki
    glPushMatrix();
    pergerakanKaki();
    glRotatef(rotKaki, 0, 0, 1);
    glColor3f(1, 1, 1);
    Balok(2, 3, 6);
    glPopMatrix();

    // Bola
    glPushMatrix();
    pergerakanBola();
    glColor3f(0.8, 0.4, 0.0);
    glTranslatef(posXBola, posYBola, 0);
    glutSolidSphere(2, 20, 20); // Ukuran bola diperbesar agar terlihat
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
    glRotated(rotAngleX, 1, 0, 0);
    glRotated(rotAngleY, 0, 1, 0);
    glRotated(rotAngleZ, 0, 0, 1);
    
    Grid();
    Object();
    
    glPopMatrix();
    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Simulasi Tendangan");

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
