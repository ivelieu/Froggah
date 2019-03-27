/*
Darcy Morgan s3659847

main.c
time to have fun hopping around!
*/ 
#include "main.h"

const float g = -9.8;
const int milli = 1000;


// global settings

// note that the value of segments represents the current tessellation value
global_t global = { 
  .go = false, 
  .startTime = 0.0, 
  .OSD = true, 
  .frames = 0, 
  .frameRate = 0.0, 
  .frameRateInterval = 0.2, 
  .lastFrameRateT = 0.0, 
  .wireframe = true, 
  .segments = 64, 
  .animation = true};


// colour palette
// appending with f (for frogger) 
// to not override enum definition
// also for object names

// note that I am not storing the 
// objects in an iteratible array 
// due to the low number of them

// Idle callback for animation
void update(void)
{
  static float lastT = -1.0;
  float t, dt;
/*
  if (!global.go) 
    return;*/

  t = glutGet(GLUT_ELAPSED_TIME) / (float)milli - global.startTime;

  if (lastT < 0.0) {
    lastT = t;
    return;
  }

  dt = t - lastT;
  lastT = t;

  /* Frame rate */
  dt = t - global.lastFrameRateT;
  if (dt > global.frameRateInterval) {
    global.frameRate = global.frames / dt;
    global.lastFrameRateT = t;
    global.frames = 0;
  }
  updateFrog(t, dt);

  glutPostRedisplay();
}


void myReshape(int w, int h)
{
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}



void display(void)
{
  GLenum err;

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  glPushMatrix();

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  ///////////////////////////////////////////////////////////////////////////////////////////////

  //axes
  drawAxes();

  // clearing the buffer in case anything strange happened 
  /*
  drawVector(0,0,0,0,0.1,FWHITE,1);*/
  float t = glutGet(GLUT_ELAPSED_TIME) / (float)milli - global.startTime;

  // the water
  drawWave(fWater,t);
  // the logs

  //bounding box for the water

  // the road


  // the cars


  // the frog
  drawFrog();

  drawObjects();

  // the OSD

  if (global.OSD)
   displayOSD();


  // having fun with things
  //moveWindow();

  ///////////////////////////////////////////////////////////////////////////////////////////////
 glPopMatrix();

 glutSwapBuffers();


 global.frames++;

  // Check for errors
 while ((err = glGetError()) != GL_NO_ERROR)
  printf("%s\n",gluErrorString(err));
}


/*  Main Loop
 *  Open window with initial window size, title bar, 
 *  RGBA display mode, and handle input events.
 */
int main(int argc, char** argv)
{

  glutInit(&argc, argv);
  glutInitDisplayMode( GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(500, 500);
  glutCreateWindow("Frogger");
  glutKeyboardFunc(keyboardCB);
  glutSpecialFunc(arrowKeyInput);
  glutReshapeFunc(myReshape);
  glutDisplayFunc(display);
  glutIdleFunc(update);


  initObjects();



  glutMainLoop();
}

void moveWindow(){
  // messing around
  static vec2f wPos = {0, 0};
  static int stepX = 1;
  static int stepY = 1;

  wPos.x += stepX;
  wPos.y += stepY;

  if(wPos.y >= 576 || wPos.y == 0){
    stepY = -2 * stepY;
    if(stepY > 10){
      stepY = 1;
    }
  }

  if(wPos.x >= 1088 || wPos.x == 0){
    stepX = -2 * stepX;
    if(stepX > 10){
      stepX = 1;
    }
  }
  glutReshapeWindow(300 + wPos.x, 200 + wPos.y);
  glutPositionWindow(wPos.x, wPos.y);

}