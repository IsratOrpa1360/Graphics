#include<windows.h>
#include<GL/freeglut.h>
#define PI 3.1416
#include<math.h>

void display(){
    glClear(GL_COLOR_BUFFER_BIT);



    glBegin(GL_TRIANGLES);
    glColor3ub(255,255,0);//3ub  te value 255 porjnto , 3f e only floating point 0-1


    glFlush();
}

int main(int argc , char **argv){
    glutInit(&argc , argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("3 Transformation Demo");

    glClearColor(1,1,1,1);

    glutDisplayFunc(display);
   // glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
