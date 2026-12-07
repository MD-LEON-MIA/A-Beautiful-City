#include <iostream>
#include <stdio.h>
#include <math.h>
#include <cstdlib>

#ifdef __APPLE__
  #include <GLUT/glut.h>
#else
  #include <windows.h>
  #include <GL/glut.h>
#endif

using namespace std;

const int totalDrops =1000;
float busPosition = -100.0;
float speed =0.8;
float busPosition2=-200;
float speed2 = 0.90;        // Scenario 1: bus2 (blue) individual speed
bool  bus1On = true;        // Scenario 1: red bus on/off
bool  bus2On = true;        // Scenario 1: blue bus on/off
float sunPosX = 400.0f;
float sunPosY = 400.0f;
float speedY = 0.8f;
float cloudposition = -500;
float cloudpositiony = -50;
float cloudSpeed =1.2;
static float angle =0.0f;
float dropX[totalDrops], dropY[totalDrops];

// Scenario 1 Bird Flock System
// 3 flocks: Flock A = 5 birds, Flock B = 3 birds, Flock C = 2 birds
// Each flock flies together with gap between them

// Flock A: 5 ti kore birds jabe
float sc1_AX[5]  = { -300, -330, -310, -355, -340 };
float sc1_AY[5]  = {  680,  695,  668,  685,  702  };
float sc1_ASpd   = 1.55f;
float sc1_AWing[5] = {0, 0.8f, 1.6f, 2.4f, 3.2f};
bool  sc1_AWait  = false;
int   sc1_ATimer = 0;
const int SC1_A_PAUSE = 180;

// Flock B: then 3 ti kore birds jabe
float sc1_BX[3]  = { -600, -630, -615 };
float sc1_BY[3]  = {  675,  690,  660  };
float sc1_BSpd   = 1.50f;
float sc1_BWing[3]= {0, 1.2f, 2.4f};
bool  sc1_BWait  = false;
int   sc1_BTimer = 0;
const int SC1_B_PAUSE = 160;

// Flock C:then 2ti kore birds jabe
float sc1_CX[2]  = { -650, -675 };
float sc1_CY[2]  = {  688,  670  };
float sc1_CSpd   = 1.45f;
float sc1_CWing[2]= {0, 1.8f};
bool  sc1_CWait  = false;
int   sc1_CTimer = 0;
const int SC1_C_PAUSE = 200;

void myInit ()
{
    glClearColor(0.0,0.0,0.0,0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 700, 0, 800, -10.0, 10.0);
}

void circle(GLfloat rx,GLfloat ry,GLfloat cx,GLfloat cy)///radius_x,radius_y,centre_position_x,centre_position_y///
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0; i<=360; i++)
    {
        float angle = 3.1416f * i/180;
        float x = rx * cosf(angle);
        float y = ry * sinf(angle);
        glVertex2f((x+cx),(y+cy));
    }
    glEnd();

}
///ob29
void background1(){
///background and sky main color

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(0,100);
    glVertex2f(800,100);
    glColor3ub(102, 204, 255);
    glVertex2f(800,800);
    glVertex2f(0,800);
    glEnd();
                             ///2nd building front area geeen
    glBegin(GL_QUADS);
    glColor3ub(90,147,48);
    glVertex2f(0,100);
    glVertex2f(800,100);
    glVertex2f(800,119.5);
    glVertex2f(0,119.5);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.2,0.2,0.2);
    glVertex2f(0,30);
    glVertex2f(800,30);
    glVertex2f(800,80);
    glVertex2f(0,80);
    glEnd();

                              ///1st building front area geeen
    glBegin(GL_QUADS);
    glColor3ub(90, 147, 48);
    glVertex2f(0,82);
    glVertex2f(800,82);
    glVertex2f(800,90);
    glVertex2f(0,90);
    glEnd();
                         ///last small tree area geeen
    glBegin(GL_QUADS);
    glColor3ub(90, 147, 48);
    glVertex2f(0,38);
    glVertex2f(800,38);
    glVertex2f(800,0);
    glVertex2f(0,0);
    glEnd();
    }
    void background(){
     ///background and sky main color

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 147);
    glVertex2f(0,100);
    glVertex2f(800,100);
    glColor3ub(102, 204, 255);
    glVertex2f(800,800);
    glVertex2f(0,800);
    glEnd();
                             ///2nd building front area geeen
    glBegin(GL_QUADS);
    glColor3ub(90,147,48);
    glVertex2f(0,100);
    glVertex2f(800,100);
    glVertex2f(800,119.5);
    glVertex2f(0,119.5);
    glEnd();
                                      ///road color gray
    glBegin(GL_QUADS);
    glColor3f(0.2,0.2,0.2);
    glVertex2f(0,30);
    glVertex2f(800,30);
    glVertex2f(800,80);
    glVertex2f(0,80);
    glEnd();


                              ///1st building front area geeen
    glBegin(GL_QUADS);
    glColor3ub(90, 147, 48);
    glVertex2f(0,82);
    glVertex2f(800,82);
    glVertex2f(800,90);
    glVertex2f(0,90);
    glEnd();
                         ///last small tree area geeen
    glBegin(GL_QUADS);
    glColor3ub(90, 147, 48);
    glVertex2f(0,38);
    glVertex2f(800,38);
    glVertex2f(800,0);
    glVertex2f(0,0);
    glEnd();
}
//ob2
void road(){
      glBegin(GL_LINES);//Road top bar
    glLineWidth(2);
	glColor3f(1.0,1.0,1.0);
    glVertex2f(0,81);
    glVertex2f(800,81);
    glEnd();

    glBegin(GL_LINES);//Road middle bar
    glLineWidth(2);
	glColor3f(1.0,1.0,1.0);
    glVertex2f(0,62);
    glVertex2f(800,62);
    glEnd();

    glBegin(GL_LINES);//Road Bottop bar
    glLineWidth(2);
	glColor3f(1.0,1.0,1.0);
    glVertex2f(0,39);
    glVertex2f(800,39);
    glEnd();}
///ob3
void tree1(){ glBegin(GL_QUADS);  ///Bottom tree1 form right  ///
    glColor3ub(75,35,5);
    glVertex2f(680,0);
    glVertex2f(685,0);
    glVertex2f(685,20);
    glVertex2f(680,20);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(675,10);
    glVertex2f(690,10);
    glVertex2f(682.5,40);
    glVertex2f(682.5,40);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(676,15);
    glVertex2f(689,15);
    glVertex2f(682.5,45);
    glVertex2f(682.5,45);
    glEnd();

}

//ob4
void tree2(){ glBegin(GL_QUADS);  ///Bottom tree2   ///
    glColor3ub(75,35,5);
    glVertex2f(580,0);
    glVertex2f(585,0);
    glVertex2f(585,20);
    glVertex2f(580,20);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(575,10);
    glVertex2f(590,10);
    glVertex2f(582.5,40);
    glVertex2f(582.5,40);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(576,15);
    glVertex2f(589,15);
    glVertex2f(582.5,45);
    glVertex2f(582.5,45);
    glEnd();

}
//ob5
void tree3(){ glBegin(GL_QUADS);  ///Bottom tree3   ///
    glColor3ub(75,35,5);
    glVertex2f(480,0);
    glVertex2f(485,0);
    glVertex2f(485,20);
    glVertex2f(480,20);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(475,10);
    glVertex2f(490,10);
    glVertex2f(482.5,40);
    glVertex2f(482.5,40);
    glEnd();
    glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(476,15);
    glVertex2f(489,15);
    glVertex2f(482.5,45);
    glVertex2f(482.5,45);
    glEnd();

}
//ob6

void tree4(){
   glBegin(GL_QUADS);  ///Bottom tree4///
    glColor3ub(75,35,5);
    glVertex2f(380, 0);
    glVertex2f(385, 0);
    glVertex2f(385, 20);
    glVertex2f(380, 20);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(375, 10);
    glVertex2f(390, 10);
    glVertex2f(382.5, 40);
    glVertex2f(382.5, 40);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(376, 15);
    glVertex2f(389, 15);
    glVertex2f(382.5, 45);
    glVertex2f(382.5, 45);
glEnd();


}
//ob7
void tree5(){glBegin(GL_QUADS);  ///Bottom tree5   ///
   glColor3ub(75,35,5);
    glVertex2f(280, 0);
    glVertex2f(285, 0);
    glVertex2f(285, 20);
    glVertex2f(280, 20);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(275, 10);
    glVertex2f(290, 10);
    glVertex2f(282.5, 40);
    glVertex2f(282.5, 40);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(276, 15);
    glVertex2f(289, 15);
    glVertex2f(282.5, 45);
    glVertex2f(282.5, 45);
glEnd();


}


//ob8
void tree6()
{glBegin(GL_QUADS);  ///Bottom tree6   ///
    glColor3ub(75,35,5);;
    glVertex2f(180, 0);
    glVertex2f(185, 0);
    glVertex2f(185, 20);
    glVertex2f(180, 20);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(175, 10);
    glVertex2f(190, 10);
    glVertex2f(182.5, 40);
    glVertex2f(182.5, 40);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(176, 15);
    glVertex2f(189, 15);
    glVertex2f(182.5, 45);
    glVertex2f(182.5, 45);
glEnd();


}


//ob9
void tree7(){
   glColor3ub(75,35,5);
glBegin(GL_QUADS);  ///Bottom tree7///
    glVertex2f(80, 0);
    glVertex2f(85, 0);
    glVertex2f(85, 20);
    glVertex2f(80, 20);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(75, 10);
    glVertex2f(90, 10);
    glVertex2f(82.5, 40);
    glVertex2f(82.5, 40);
glEnd();

glBegin(GL_QUADS);
    glColor3ub(0, 102, 0);
    glVertex2f(76, 15);
    glVertex2f(89, 15);
    glVertex2f(82.5, 45);
    glVertex2f(82.5, 45);
glEnd();


}


void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    background1();   // chaile background() diye dekho
    road();
    tree1(); tree2(); tree3(); tree4();
    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(700, 800);
    glutCreateWindow("Test");
    myInit();                 // tomar code er init (glOrtho 0-700 x 0-800)
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}