/*
Darcy Morgan s3659847
*/
#include "main.h"


// shape is both the radius distortion and the rotation 
void drawEllipsoid(float radius, vec2f r, v2fPolar shape, colour3f c){
	float theta;
	float x, y;
	glColor3f(c.R, c.G, c.B);
	glBegin(GL_LINE_LOOP);
	for (int i = 0; i <= global.segments; i++) {

		// calculating which angle to draw this iteration
		theta = i / (float)global.segments * 2.0 * M_PI;

		// initial parametric calculation
		x = (cosf(theta) * radius);
		x /= shape.magnitude;
		y = (sinf(theta) * radius);

		// rotation
		x = x * cosf(shape.theta);
		y = y * sinf(shape.theta);

		// translation
		x += r.x;
		y += r.y;
		glVertex2f(x, y);
	}
	glEnd();
}
void drawQuad(object q,
	float depth){
	glBegin(GL_QUADS);
	glColor3f(q.c.R,q.c.G,q.c.B);
	glVertex3f(q.x1,q.y1,depth);
	glVertex3f(q.x2,q.y1,depth);
	glVertex3f(q.x2,q.y2,depth);
	glVertex3f(q.x1,q.y2,depth);
	glEnd();
}

void drawGround(object q){

	glBegin(GL_LINE_STRIP);
	glColor3f(q.c.R,q.c.G,q.c.B);
	if(q.y2 == 0.0){
		glVertex2f(q.x1,q.y1);
		glVertex2f(q.x2,q.y1);
	}
	else{
		glVertex2f(q.x1,q.y1);
		glVertex2f(q.x1,q.y2);
		glVertex2f(q.x2,q.y2);
		glVertex2f(q.x2,q.y1);

	}

	glEnd();
}

void drawAxes(){
	float length = 1;
	glBegin(GL_LINES);
	glColor3f(1,0,0);
	glVertex3f(-length,0,0);
	glVertex3f(length,0,0);
	glEnd();

	glColor3f(0,1,0);
	glBegin(GL_LINES);
	glVertex3f(0,-length,0);
	glVertex3f(0,length,0);
	glEnd();

	glColor3f(0,0,1);
	glBegin(GL_LINES);
	glVertex3f(0,0,-length);
	glVertex3f(0,0,length);
	glEnd();
}

float sine(float a, float t, float k, float x){
	return a*sin((k*x + t)*M_PI);
}
void drawWave(waveObject w, float t){

/*	
	draw a sine wave between points x1 and x2, centred around ybase. 
	the wave has amplitude a, frequency k and is offset by t.

*/	

	glColor3f(w.c.R,w.c.G,w.c.B);
	float y;
	float dist = w.x2 - w.x1;
	float stepSize = dist / global.segments;
	glBegin(GL_LINE_STRIP);
	for(int i=0; i<=global.segments; i++){
		// a little random seasoning to make the sine wave look prettier
		// (purely cosmetic)
		float noise = (float)(rand()-0.5)*0.15*w.a/RAND_MAX;
		y = sine(w.a,t*0.5,w.k,w.x1);
		glVertex2f(w.x1,y + w.ybase + noise);
		w.x1 += stepSize;
	}
	glEnd();
}

void drawParabola(vec2f s,
	vec2f v, 
	vec2f a, 
	colour3f c){
	/*	
	draw a parabola modeled by 
	initial position, velocity and acceleration
	which starts at the start vector, 
	and continues until an object is collided with -- using the collision detection functions.

	2 loops are necessary: first to determine
	the horizontal component of
	the length of the line (with very high
	precision), then to draw the line according to
	global.segments, encompassing the start and 
	end points.

	I have modified this so that there is a "bounce-back" effect when the frog is aiming up -- the trajectory parabola shrinks in and out. purely cosmetic, and this is more of an artistic feature. 
	*/

	vec2f prevS = s;
	vec2f prevV = v;
	vec2f prevA = a;
	float xLength = 0; 
	// precision only affects the first loop -- 
	// calculating the length of the parabola. 
	float precision = 0.05;

	for(int i=0; i<LARGE_CONSTANT;i++){
		if(detectCollision(s) == none || i == 0){
			s.x += v.x * precision;
			xLength += v.x * precision;
			s.y += v.y * precision;

			v.x += a.x * precision;
			v.y += a.y * precision;
		}
		else{
			break;
		}
	}
	s = prevS;
	v = prevV;
	a = prevA;
	float stepSize = 20 * fabs(xLength) / global.segments;
	glColor3f(c.R,c.G,c.B);
	glBegin(GL_LINE_STRIP);
	for(int i=0; i<global.segments;i++){
		if(detectCollision(s) == none || i == 0){
			glVertex2f(s.x, s.y);
			s.x += v.x * stepSize;
			s.y += v.y * stepSize;

			v.x += a.x * stepSize;
			v.y += a.y * stepSize;
		}
		else{
			glEnd();
			return;
		}
	}
	glEnd();
}
void drawVector(
	float x,
	float y,
	float a,
	float b,
	float s,
	colour3f c,
	bool normalise){
  /* 
  draws a vector <a,b> originating at (x,y),
  scaled by s, normalised if required,
  with RGB colours.
  */
	glBegin(GL_LINES);
	glColor3f(c.R,c.G,c.B);
	if(normalise){
		float magnitude = sqrt(pow(a,2)+pow(b,2));
		a = a / magnitude;
		b = b / magnitude;
	}
	a = a * s;
	b = b * s;
	glVertex3f(x,y,0);
	glVertex3f(a+x,b+y,0);
	glEnd();
}