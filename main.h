/*
Darcy Morgan s3659847
*/

#ifndef _main_
#define _main_
#include <math.h>
#include <sys/time.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>


// preprocessor definitions
#define LEFT -1
#define RIGHT 1
#define RANGE RIGHT - LEFT

#define MAX_OBJECTS 20
#define MAX_TESSELATION 2048
#define MIN_TESSELATION 1

#define AIR_FRICTION_Y 0.001
#define AIR_FRICTION_X 0.001
#define GRAVITY -0.25
// #define MAX_JUMP_MAGNITUDE 0.25
#define MAX_JUMP_MAGNITUDE 0.6
#define SMALL_CONSTANT 0.001
#define LARGE_CONSTANT 10000
#define TIME_SCALAR 0.1
#define ROAD_HEIGHT 0.1

// for car smoke effects
#define RISE 0.2
// to change log shape
#define LOG_DISTORT_FACTOR 0.5
// for jumpstart tweaking
#define JUMPSTART_FRAMES 5


#define SPAWN (vec2f) { -0.9, 0.032 }
#define ORIGIN (vec2f) { 0.0, 0.0 }
#define INITIAL_TRAJECTORY ORIGIN
#define INITIAL_AIM (vec2f) { 0.15, 0.15 }
#define INITIAL_AIM_POLAR (v2fPolar) { 0.5, 0.2}

#define FROG_RADIUS 0.04
#define FROG_DISTORT 1.6

#define FGREEN (colour3f) {0, 0.9, 0.2}
#define FBLUE (colour3f) {0, 0.2, 0.9}
#define FWHITE (colour3f) {0.9, 0.9, 0.9}
#define FBROWN (colour3f) {0.6, 0.3, 0.1}
#define FYELLOW (colour3f) {1, 1, 0.4}



// data structures

typedef struct { float x, y; } vec2f;
typedef struct { float R; float G; float B;} colour3f;


typedef struct {
  float theta;
  float magnitude;
} v2fPolar;
v2fPolar polar; 

typedef struct { vec2f r0, v0, r, v; } state;

typedef struct {
  state s; 
  vec2f a; 
  vec2f aim;
  v2fPolar aimPolar;
  v2fPolar frogShape;
  bool jumping; 
  bool jumpStart;
  int jumpStartProgress;

} frog;
frog Frog; // only one frog

typedef enum {left,right,up,down,none,death} direction;

// frogLog to not redeclare math log()
// note that elevatedGround can imply up or down elevation
// none is for uninitialized objects so they don't get put into collision detection
typedef enum {uninitialized, ground, elevatedGround, car, frogLog } objectType;


// unused variables are initialized to 0. 
// these are not in separate structures
// to allow objects to change form by only
// changing objectType.
typedef struct {
  objectType objectType;
  float x1, x2, y1, y2, r, distort;
  colour3f c;
} object;


// special wave object to make it more clear 
// what wave variables are, and since
// it doesn't make sense for objects to
// transform into a wave even in a future 
// implementation (it's not a closed box)

// modeling the wave as a filled box is done 
// using fWaterbox and fWater.   
typedef struct {
  float x1, x2, a, k, ybase; colour3f c;
} waveObject; 



typedef struct {
  bool go;
  float startTime;
  bool OSD;
  int frames;
  float frameRate;
  float frameRateInterval;
  float lastFrameRateT;
  bool wireframe;
  int segments;
  bool animation;
} global_t;


// function prototypes
void updateFrog(float t, float dt);
void displayProjectile();
vec2f p2c(v2fPolar p);
v2fPolar c2p(vec2f p);
void drawAxes();
void respawn();

float sine(float a, float t, float k, float x);

void drawWave(waveObject w, float t);
void drawVector(
  float x,
  float y,
  float a,
  float b,
  float s,
  colour3f c,
  bool normalise);
void drawEllipsoid(float radius, vec2f r, v2fPolar shape, colour3f c);
void drawQuad(object q,
  float depth);
void drawObjects();
void drawGround(object q);
void drawFrog();
void drawParabola(vec2f s,
  vec2f v, 
  vec2f a, 
  colour3f c);
direction detectCollision(vec2f s);
bool detectCollisionWave(waveObject w, vec2f r);
bool detectCollisionEllipsoid(object e, vec2f r);
direction detectCollisionQuad(object q, vec2f r);
direction detectCollisionGround(object q, vec2f r);
void detectAllCollision();

void displayOSD();
void initObjects();
void keyboardCB(unsigned char key, int x, int y);
void arrowKeyInput(int key, int x, int y);
void rewindFrame();

// global prototypes
const float g;
const int milli;
global_t global;


// objects 
// inserted into the objects array 
// using initObjects() in object.c
object fGround1, fGround2, fGround3, 
fRoad, fCar1, fCar2, fCar3, 
fLog1, fLog2, fLog3, fLog4, fLog5,
fWaterbox;

// dynamic memory allocation for object vector
// is unnecessary since objects are not
//  added or removed during the game

object objects[MAX_OBJECTS];

waveObject fWater;
#endif