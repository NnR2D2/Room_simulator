#ifndef MOTION
#define MOTION

#include <ctype.h>

#include "parameter.h"
#include "objects.h"

int prev_x = 0, prev_y = 0;
bool escape_pressed = false;
bool reposition = false;

bool normalKeyDown[256] = {false};
bool specialKeyDown[256] = {false};

float clampf(float v, float lo, float hi)
{
	if (v < lo)
		return lo;
	if (v > hi)
		return hi;
	return v;
}

void updateKeyboardMotion()
{
	float moveSpeed = 11.5f;
	float rotateSpeed = 0.95f;
	float verticalSpeed = 2.4f;

	if (!motion_present)
		return;

	// Arrow key movement (hold)
	if (specialKeyDown[GLUT_KEY_LEFT])
	{
		x -= cos(angle) * deltaTime * moveSpeed;
		z -= sin(angle) * deltaTime * moveSpeed;
	}
	if (specialKeyDown[GLUT_KEY_RIGHT])
	{
		x += cos(angle) * deltaTime * moveSpeed;
		z += sin(angle) * deltaTime * moveSpeed;
	}
	if (specialKeyDown[GLUT_KEY_UP])
	{
		x += lx * deltaTime * moveSpeed;
		z += lz * deltaTime * moveSpeed;
	}
	if (specialKeyDown[GLUT_KEY_DOWN])
	{
		x -= lx * deltaTime * moveSpeed;
		z -= lz * deltaTime * moveSpeed;
	}
	if (specialKeyDown[GLUT_KEY_HOME])
	{
		angle -= deltaTime * rotateSpeed;
		lx = sin(angle);
		lz = -cos(angle);
	}
	if (specialKeyDown[GLUT_KEY_END])
	{
		angle += deltaTime * rotateSpeed;
		lx = sin(angle);
		lz = -cos(angle);
	}
	if (specialKeyDown[GLUT_KEY_PAGE_UP])
		y = clampf((float)y + deltaTime * verticalSpeed, LOWER_Y, UPPER_Y);
	if (specialKeyDown[GLUT_KEY_PAGE_DOWN])
		y = clampf((float)y - deltaTime * verticalSpeed, LOWER_Y, UPPER_Y);

	// WASD movement (hold)
	if (normalKeyDown['w'])
	{
		x += lx * deltaTime * moveSpeed;
		z += lz * deltaTime * moveSpeed;
	}
	if (normalKeyDown['s'])
	{
		x -= lx * deltaTime * moveSpeed;
		z -= lz * deltaTime * moveSpeed;
	}
	if (normalKeyDown['a'])
	{
		x -= cos(angle) * deltaTime * moveSpeed;
		z -= sin(angle) * deltaTime * moveSpeed;
	}
	if (normalKeyDown['d'])
	{
		x += cos(angle) * deltaTime * moveSpeed;
		z += sin(angle) * deltaTime * moveSpeed;
	}

	// IJKL look control (hold)
	if (normalKeyDown['j'])
	{
		angle -= deltaTime * rotateSpeed;
		lx = sin(angle);
		lz = -cos(angle);
	}
	if (normalKeyDown['l'])
	{
		angle += deltaTime * rotateSpeed;
		lx = sin(angle);
		lz = -cos(angle);
	}
	if (normalKeyDown['i'])
		y = clampf((float)y + deltaTime * verticalSpeed, LOWER_Y, UPPER_Y);
	if (normalKeyDown['k'])
		y = clampf((float)y - deltaTime * verticalSpeed, LOWER_Y, UPPER_Y);

	x = clampf((float)x, xmin, xmax);
	z = clampf((float)z, zmin, zmax);
}

void processSpecialKeys(int key, int xx, int yy)
{
	if (key >= 0 && key < 256)
		specialKeyDown[key] = true;
}

void processSpecialKeysUp(int key, int xx, int yy)
{
	if (key >= 0 && key < 256)
		specialKeyDown[key] = false;
}

void processNormalKeys(unsigned char key, int xx, int yy)
{
	unsigned char low = (unsigned char)tolower((int)key);
	normalKeyDown[low] = true;

	switch (key)
	{
	case 13:
		if (page == 0)
			motion_present = true;
		if (page == 1)
		{
			enterPressed = true;
			assemble = false;
			objIndex > REMOVE_MOTHERBOARD ? objIndex : objIndex++;
		}
		page = 1;
		break;
	case 8:
		if (page == 1)
		{
			enterPressed = true;
			assemble = true;
			objIndex < -1 ? objIndex : objIndex--;
		}
		break;
	case 'y':
	case 'Y':
		choice = 'y';
		break;

	case 'n':
	case 'N':
		choice = 'n';
		break;
	case 'o':
	case 'O':
		doorOpen = !doorOpen;
		break;
	case 27:
		escape_pressed = true;
		if (!motion_present && choice == 'y')
		{
			motion_present = true;
		}
		else
			exit(0);
		break;
	}
}

void processNormalKeysUp(unsigned char key, int xx, int yy)
{
	unsigned char low = (unsigned char)tolower((int)key);
	normalKeyDown[low] = false;
}

void mouse_follow(int new_x, int new_y)
{
	float sensitivityX = 0.0010f;
	float sensitivityY = 0.00075f;
	float smoothing = 0.18f;
	static float smoothDx = 0.0f;
	static float smoothDy = 0.0f;

	if (motion_present == false)
		return;

	// How much is varied
	int variation_x = prev_x - new_x;
	int variation_y = prev_y - new_y;

	smoothDx += (variation_x - smoothDx) * smoothing;
	angle -= smoothDx * sensitivityX;
	lx = sin(angle);
	lz = -cos(angle);
	prev_x = new_x;

	smoothDy += (variation_y - smoothDy) * smoothing;
	y = clampf((float)y + smoothDy * sensitivityY, LOWER_Y, UPPER_Y);
	prev_y = new_y;
}

void printMsg(char *message, GLfloat mX, GLfloat mY, GLfloat mZ)
{
	glRasterPos3f(mX, mY, mZ);
	for (char *c = message; *c != '\0'; c++)
	{
		glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
	}
}

void cpuView()
{

	// For CPU View
	GLfloat baseX = 2., baseY = 1., baseZ = -2.;
	// GLfloat baseWidth = 8.;
	// glColor3f(1., 0., 0.);
	// glBegin(GL_POLYGON);
	// glVertex3f(baseX, baseY, baseZ);
	// glVertex3f(baseX + baseWidth, baseY, baseZ);
	// glVertex3f(baseX + baseWidth, baseY, baseZ - baseWidth);
	// glVertex3f(baseX, baseY, baseZ - baseWidth);
	// glEnd();

	if (x >= baseX && z <= baseZ)
	{ // Inside ?
		glColor3f(1., 1., 1.);
		if (choice == '1')
		{
			printMsg((char *)"Do you want to Disassemble ? Enter Y / N", 3., 5., -6.);
			reposition = true;
		}
		else if (choice == 'n')
		{ /// Set camera position
			enterPressed = false;
		}
		else if (choice == 'y')
		{

			if (!escape_pressed)
			{
				printMsg((char *)"Press Enter to disassemble / Backspace to assemble", 5.24, 4.1, -4.275);
				printMsg((char *)"Esc to exit view", 5.24, 3.8, -5.35);
			}
			if (reposition == true)
			{
				x = disXYZ[0];
				lx = disLxLyLz[0];
				z = disXYZ[2];
				lz = disLxLyLz[2];
				reposition = false;
				motion_present = false;
			}
		}
	}
	else
	{
		choice = '1';
		enterPressed = false;
		escape_pressed = false;
	}
}
#endif // MOTION