/*
Darcy Morgan s3659847
collision.c
collision detection (obviously)
you know, i probably don't 
need to leave file comments 
for such a small project 
*/ 
#include "main.h"


void detectAllCollision(){
	// for the frog specifically
	// calculates bounding box and evaluates
	// each point of it


	vec2f boundingBoxValue;


	// for each segment ...
	for(int i = 0; i < global.segments; i++){

		float theta = i / (float)global.segments * 2.0 * M_PI;
		// calculate bounding box for the frog
/*		boundingBoxValue.x = (Frog.s.r.x * FROG_DISTORT) + (cosf(theta) * FROG_RADIUS);
		boundingBoxValue.x /= FROG_DISTORT; 
		boundingBoxValue.y = (Frog.s.r.y * FROG_DISTORT) + (sinf(theta) * FROG_RADIUS);*/


		boundingBoxValue.x = Frog.s.r.x;
		boundingBoxValue.y = Frog.s.r.y;
/*	  if(Frog.s.r.y > 0.25 && i == 1){
	    printf("r.x:%f,r.y:%f, b.x:%f, b.y:%f\n", Frog.s.r.x, Frog.s.r.y,boundingBoxValue.x, boundingBoxValue.y);
	  }
*/
		// relative to the segment angle
		switch(detectCollision(boundingBoxValue)){
			case none:

			break;
			case up:
			case down:
			rewindFrame();
			Frog.jumping = false;
			break;
			case left:
			case right:
			// hit the side of the ground
			// needs to slide to the bottom
			rewindFrame();
			Frog.s.v.x = 0;
			break;
			case death:
			respawn();
			default:
			break;
		}

	}
}


direction detectCollision(vec2f s){
	// test collision for each object
	// on a given coordinate

	// temp ensures that the death state is
	// not overwritten by a non-death non-none
	// state. this is a gameplay decision that 
	// is also quite easy to change. 
	direction status, temp;
	status = none;
	for(int j = 0; j < MAX_OBJECTS; j++){
		switch(objects[j].objectType){
			case ground:
			case elevatedGround:
			temp = detectCollisionGround(objects[j], s);

			if(status == none && temp != none){
				//printf("collision: %d\n", j);

				status = temp;
			}
			break;
			case car:
			if(detectCollisionQuad(objects[j], s) != none){
				status = death;
			}
			break;
			case frogLog:
			if(detectCollisionEllipsoid(objects[j], s)){
				status = death;

			}
			default:
			break;
		}
	}

	// since the wave "kills" the frog, it needs to be separate from the other objects (hence waveObject)
	if(detectCollisionWave(fWater,s))
	{
		status = death;

	}
	return status;
}


direction detectCollisionGround(object q, vec2f r)
{	
/*
	if(r.y > 0.25 && q.objectType == elevatedGround){
		printf("q.y1:%f, q.y2:%f, q.x1:%f,q.x2:%f,r.x:%f,r.y:%f\n", q.y1, q.y2, q.x1, q.x2, r.x, r.y);
	}*/
	if(r.y <= q.y2 
		&& r.x >= q.x1
		&& r.x <= q.x2)
	{
		// if r.x and q.x1 are very similar, 
		// it is a left collision
		if(r.x - q.x1 < SMALL_CONSTANT
			&& q.y2 - r.y < SMALL_CONSTANT)
		{
			return left;
		}
		if(q.x2 - r.x < SMALL_CONSTANT
			&& q.y2 - r.y < SMALL_CONSTANT)
		{
			return right;
		}


		return up;
	}
	return none;
}

direction detectCollisionQuad(object q, vec2f r)
{
	if(!(q.objectType == car))
	{
		printf("Object is not a quad");
		return none;
	}
  	//ensuring x1 < x2, y1 < y2
	float temp;

	if(q.x1 > q.x2){
		temp = q.x2;
		q.x2 = q.x1;
		q.x1 = temp;
	}
	if(q.y2 > q.y1){
		temp = q.y2;
		q.y2 = q.y1;
		q.y1 = temp;
	}
	if(r.x >= q.x1 && r.x <= q.x2 && r.y >= q.y1 && r.y < q.y2){
		return death;

	}
	return none;

}

bool detectCollisionWave(waveObject w, vec2f r){

	float wavePoint = sine(w.a, 
		(glutGet(GLUT_ELAPSED_TIME) / (float)milli - global.startTime)*0.5,
		w.k,r.x);
	if( wavePoint < r.y ){
		return false;
	}
	if(r.x < w.x1 || r.x > w.x2){
		return false;
	}
	return true;
}

bool detectCollisionEllipsoid(object e, vec2f r){
	if(!(e.objectType == frogLog)){
		printf("Object is not a frog log");
		return false;
	}

	return false;
}