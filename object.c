/*
Darcy Morgan s3659847
*/ 
#include "main.h"


waveObject fWater = {
	0,0.8,0.03,5,-0.04,
	FBLUE,
};
object fGround1 = {
	ground, -1, -0.8, 0,0,0,0,
	FWHITE,
};
object fGround2 = {
	ground, -0.3, 0, 0,0,0,0,
	FWHITE,
};
object fGround3 = {
	ground, 0.8, 1, 0,0,0,0,
	FWHITE,
};

object fRoad = {
	elevatedGround, -0.8, -0.3, 0, ROAD_HEIGHT, 0, 0,
	FWHITE,
};

object fWaterbox = {
	elevatedGround, 0, 0.8, 0, -0.1, 0, 0,
	FWHITE,

};

object fCar1 = {
	car, -0.75, -0.65, ROAD_HEIGHT + 0.04, ROAD_HEIGHT, 0, 0, FYELLOW,
};


// frog init
frog Frog = {
	{ 
		SPAWN,  
		INITIAL_TRAJECTORY, 
		SPAWN, 
		INITIAL_TRAJECTORY 
	},
	{0 + AIR_FRICTION_X, GRAVITY + AIR_FRICTION_Y},
	INITIAL_AIM,
	INITIAL_AIM_POLAR,
	{0, FROG_DISTORT},
	false, false, -1, 
};


void initObjects() 
{

	objects[0] = fGround1;
	objects[1] = fGround2;
	objects[2] = fGround3;

	objects[3] = fWaterbox;
	objects[4] = fRoad; 

	Frog.aim = p2c(Frog.aimPolar);

}

// since this function does no drawing, 
// and interacts with the objects array
// it belongs in object.c and not 
// drawing.c


void drawObjects(){
	vec2f location;
	for(int i=0;i<MAX_OBJECTS;i++){
		location.x = objects[i].x1;
		location.y = objects[i].y1;
		switch(objects[i].objectType){
			case frogLog:
			drawEllipsoid(
				objects[i].r, 
				location, 
				(v2fPolar) {objects[i].distort, LOG_DISTORT_FACTOR},
				objects[i].c);
			break;
			case ground:
			case elevatedGround:
			drawGround(objects[i]);
			break;
			case car:
			drawQuad(objects[i], 2);
			default:
			break;
		}
	}
}