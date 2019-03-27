/*
Darcy Morgan s3659847
*/ 
#include "main.h"


bool jumpStartTest(float dt){
	/* if in JUMPSTART_FRAMES
	(at the same dt rate)
	the frog is in midair, 
	then the jump is forced
	for those 5 frames
	*/
	// frog state and velocity temporary values
	float frx = Frog.s.r.x;
	float fry = Frog.s.r.y;
	float fvx = Frog.aim.x;
	float fvy = Frog.aim.y;
	for(int i=0;i<JUMPSTART_FRAMES;i++){

		// Position
		frx += fvx * dt;
		fry += fvy * dt;

		// Velocity
		fvx += Frog.a.y * dt;
		fvy += Frog.a.x * dt;
	}
	if(detectCollision((vec2f) {frx, fry}) == none){
		return true;
	}
	return false;
}

void updateFrog(float t, float dt){


	// for each object, check collisions with each object
	// if there is, revert to previous state. 
	// if not, no action is necessary

	// not jumping means no collision is possible 
	// unless it is on a log
	// (ie. stationary Frog)

	if(!global.animation){

	}

	// scaling dt so it does not function too 
	// fast or slow to watch the animation 
	// (obviously, only if animation is enabled)
	dt *= TIME_SCALAR;

	if(Frog.jumping){
		// must "see ahead" if the frog will still be jumping in JUMPSTART_FRAMES frames
		// so that the frog is not "stuck" in the floor
		// if its hitbox is slightly below ground

		if(Frog.jumpStart){
			Frog.jumpStart = !Frog.jumpStart;
			if(jumpStartTest(dt)){
				// jumpStartProgress tracks how many collision override frames are remaining
				Frog.jumpStartProgress = JUMPSTART_FRAMES;
			}
		}
  		// Position
		Frog.s.r.x += Frog.s.v.x * dt;
		Frog.s.r.y += Frog.s.v.y * dt;

  		// Velocity
		Frog.s.v.y += Frog.a.y * dt;
		Frog.s.v.x += Frog.a.x * dt;

  		// if on the edge of viewport, invert velocity
		if(Frog.s.r.y <=-1 && Frog.s.v.y < 0){
			Frog.s.v.y = -Frog.s.v.y;
		}
		if(Frog.s.r.x <=-1 && Frog.s.v.x < 0){
			Frog.s.v.x = -Frog.s.v.x;
		}
		if(Frog.s.r.y >= 1 && Frog.s.v.y > 0){
			Frog.s.v.y = -Frog.s.v.y;
		}
		if(Frog.s.r.x >= 1 && Frog.s.v.x > 0){
			Frog.s.v.x = -Frog.s.v.x;
		}

		if(Frog.jumpStartProgress > -1){
			Frog.jumpStartProgress -= 1;
		}
		else{
			detectAllCollision();		
		}
		Frog.s.r0 = Frog.s.r;
		Frog.s.v0 = Frog.s.v;
	}
	else{
		// if floating on a log, we need to stay on the log. 

	}
}

void rewindFrame(){
	// return to the state last frame
	Frog.s.r.x = Frog.s.r0.x;
	Frog.s.r.y = Frog.s.r0.y;
	Frog.s.v.x = Frog.s.v0.x;
	Frog.s.v.y = Frog.s.v0.y;
}

void respawn(){
	// return to the state at the start
	// of the game
	vec2f origin = SPAWN;
	vec2f initial = INITIAL_TRAJECTORY;
	Frog.s.r = origin;
	Frog.s.v = initial;
	Frog.jumping = false;
	Frog.frogShape.theta = 0;
}

void drawFrog(){
	// wrapper for drawEllipsoid
	// and trajectory vector and parabola

	// draw the current trajectory vector 
	drawVector(Frog.s.r.x, Frog.s.r.y, 
		Frog.aim.x, Frog.aim.y, 1, FWHITE, false);

	// draw the current trajectory curve
	// (only if not jumping)
	if(!Frog.jumping){
		drawParabola(Frog.s.r, Frog.aim, Frog.a, FWHITE);
	}

	Frog.frogShape.theta = c2p(Frog.s.v).theta;
	// draw the frog
	drawEllipsoid(FROG_RADIUS, Frog.s.r, Frog.frogShape, FGREEN
		);
}