/*
Darcy Morgan s3659847

left/right: Frog jump angle
up/down: Frog jump magnitude
f: Toggle filled/wireframe rendering
g: Toggle animation on/off
o: Toggle OSD on/off
r: Respawn
+/-: Double/halve wave tessellation
' ' (space): From jump
Esc: Quit the program

File also contains polar transform to handle left/right key input
*/

#include "main.h"


float magnitude(float a, float b){
	return sqrt(pow(a,2) + pow(b,2));
}
/* "you don't need it" */
v2fPolar c2p(vec2f v){
	v2fPolar p; 
	p.magnitude = magnitude(v.x,v.y);
	p.theta = atan(v.y/v.x);
	return p;
}
vec2f p2c(v2fPolar p){
	vec2f v;
	v.x = p.magnitude * cosf(p.theta);
	v.y = p.magnitude * sinf(p.theta);
	return v;
}

void keyboardCB(unsigned char key, int x, int y)
{
	switch (key) {
		case 27:
		exit(EXIT_SUCCESS);
		break;
		case 'f':
		global.wireframe = !global.wireframe;
		break;
		case 'r':
		respawn();
		break;
		case 'g':
		global.animation = !global.animation;
		case 'o':
		global.OSD = !global.OSD;
		break;
		case '+':
		if(global.segments < MAX_TESSELATION){
			global.segments *= 2;
		}
		break;
		case '-':
		if(global.segments > MIN_TESSELATION){
			global.segments /= 2;
		}
		break;
		case 32:
		if(!Frog.jumping){
			Frog.jumping = true;
			Frog.jumpStart = true;
			Frog.s.v = Frog.aim;
		}
		break;
		default:
		break;
	}
	glutPostRedisplay();
}


void arrowKeyInput(int key, int x, int y)
{
	#define ROT_ANG M_PI/16
	switch(key)
	{
		case GLUT_KEY_UP:
		if(Frog.aimPolar.magnitude < MAX_JUMP_MAGNITUDE){
			Frog.aimPolar.magnitude += 0.02; 

		}
		break;	
		case GLUT_KEY_DOWN:
		if(Frog.aimPolar.magnitude > 0){
			Frog.aimPolar.magnitude -= 0.02; 
			
		}
		break;
		case GLUT_KEY_LEFT:
		Frog.aimPolar.theta += 0.02; 
		break;
		case GLUT_KEY_RIGHT:
		Frog.aimPolar.theta -= 0.02;
		break;
	}
	Frog.aim = p2c(Frog.aimPolar);
	glutPostRedisplay();
}


