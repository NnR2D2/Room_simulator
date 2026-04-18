#ifndef ENV_COUCH
#define ENV_COUCH

#include "parameter.h"
#include <math.h>

class env
{
	GLfloat stdHight = 2.4f, stdThickness = .1f, stdWidth = .15; /// Stand Parameters
	void desktop();
	void keyboard();

public:
	void render();
};

void env::keyboard()
{
	glPushMatrix();
	glTranslatef(3.3, 2.2, -7.);
	glColor3f(1., 1., 1.);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[KEYBOARD]);
	glBegin(GL_POLYGON);
	glTexCoord2f(0., 0.);
	glVertex3f(-1., .95, 0.);
	glTexCoord2f(0., 1.);
	glVertex3f(-1., 1., -0.7);
	glTexCoord2f(1., 1.);
	glVertex3f(1., 1., -0.7);
	glTexCoord2f(1., 0.);
	glVertex3f(1., .95, 0.);
	glEnd();
	glDisable(GL_TEXTURE_2D);

	glColor3f(0.1, 0.1, 0.1);
	glBegin(GL_POLYGON);
	glVertex3f(-1., 0.9, 0.);
	glVertex3f(-1., 0.9, -0.7);
	glVertex3f(1., 0.9, -0.7);
	glVertex3f(1., 0.9, 0.);
	glEnd();

	glBegin(GL_QUAD_STRIP);
	glVertex3f(-1., .95, 0.);
	glVertex3f(-1., 0.9, 0.);

	glVertex3f(-1., 1., -0.7);
	glVertex3f(-1., 0.9, -0.7);

	glVertex3f(1., 1., -0.7);
	glVertex3f(1., 0.9, -0.7);

	glVertex3f(1., .95, 0.);
	glVertex3f(1., 0.9, 0.);

	glVertex3f(-1., .95, 0.);
	glVertex3f(-1., 0.9, 0.);
	glEnd();

	// Rounded mouse model (right side of keyboard)
	const GLfloat mx = 1.22f;
	const GLfloat mz = -0.30f;
	const GLfloat halfLen = 0.18f;
	const GLfloat halfWid = 0.12f;
	const GLfloat topY = 0.962f;
	const GLfloat bottomY = 0.922f;
	const int seg = 18;

	// Top cap (rounded shape) with top texture
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[MOUSE_TOP]);
	glColor3f(1.f, 1.f, 1.f);
	glBegin(GL_TRIANGLE_FAN);
	glTexCoord2f(0.5f, 0.5f);
	glVertex3f(mx, topY, mz);
	for (int i = 0; i <= seg; ++i)
	{
		float t = (float)i / (float)seg;
		float a = t * 2.0f * 3.1415926f;
		float ex = mx + cos(a) * halfWid;
		float ez = mz + sin(a) * halfLen;
		glTexCoord2f(0.5f + cos(a) * 0.5f, 0.5f - sin(a) * 0.5f);
		glVertex3f(ex, topY, ez);
	}
	glEnd();

	// Left side
	glBindTexture(GL_TEXTURE_2D, textures[MOUSE_LEFT]);
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= seg; ++i)
	{
		float t = (float)i / (float)seg;
		float a = 3.1415926f * 0.5f + t * 3.1415926f; // left half
		float ex = mx + cos(a) * halfWid;
		float ez = mz + sin(a) * halfLen;
		glTexCoord2f(t, 1.0f);
		glVertex3f(ex, topY, ez);
		glTexCoord2f(t, 0.0f);
		glVertex3f(ex, bottomY, ez);
	}
	glEnd();

	// Right side (reuse left texture so top+left assets are enough)
	glBindTexture(GL_TEXTURE_2D, textures[MOUSE_LEFT]);
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= seg; ++i)
	{
		float t = (float)i / (float)seg;
		float a = -3.1415926f * 0.5f + t * 3.1415926f; // right half
		float ex = mx + cos(a) * halfWid;
		float ez = mz + sin(a) * halfLen;
		glTexCoord2f(t, 1.0f);
		glVertex3f(ex, topY, ez);
		glTexCoord2f(t, 0.0f);
		glVertex3f(ex, bottomY, ez);
	}
	glEnd();
	glDisable(GL_TEXTURE_2D);

	// Bottom shadow plate (non-textured) to make it stand out on desk.
	glColor3f(0.08f, 0.08f, 0.08f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(mx, bottomY, mz);
	for (int i = 0; i <= seg; ++i)
	{
		float t = (float)i / (float)seg;
		float a = t * 2.0f * 3.1415926f;
		glVertex3f(mx + cos(a) * (halfWid * 0.98f), bottomY, mz + sin(a) * (halfLen * 0.98f));
	}
	glEnd();

	glPopMatrix();
}

void env::desktop()
{

	glPushMatrix();
	glTranslatef(0., 2.6, -7.7);
	glColor3f(1., 1., 1.);
	// Screen
	/// Flat Screen
	glEnable(GL_TEXTURE_2D);
	if (objIndex < REMOVE_RAM_STICK)
		glBindTexture(GL_TEXTURE_2D, textures[DESK_WALLPAPER]);
	else
		glBindTexture(GL_TEXTURE_2D, textures[DESK_WALLPAPER_BLANK]);

	GLfloat monXmax = 135. / 180. * 6.5, monXmin = 45. / 180. * 6.5;
	glBegin(GL_POLYGON);
	glTexCoord2i(0, 0);
	glVertex3f(monXmin, 1., -sin(rad(45)));
	glTexCoord2i(1, 0);
	glVertex3f(monXmax, 1., -sin(rad(45)));
	glTexCoord2i(1, 1);
	glVertex3f(monXmax, 2.5, -sin(rad(45)));
	glTexCoord2i(0, 1);
	glVertex3f(monXmin, 2.5, -sin(rad(45)));
	glEnd();

	glDisable(GL_TEXTURE_2D);

	/// Curve Behind
	glColor3f(0., 0., 0.);
	glBegin(GL_QUAD_STRIP);
	for (int i = 45; i <= 135; i = i + 1)
	{
		glVertex3f(i / 180. * 6.5, 1., -sin(rad(i)));
		glVertex3f(i / 180. * 6.5, 2.5, -sin(rad(i)));
	}
	glEnd();

	/// Bottom edge Screen
	glColor3f(0., 0., 0.);
	glBegin(GL_QUAD_STRIP);
	for (int i = 45; i <= 135; i = i + 1)
	{
		glVertex3f(i / 180. * 6.5, 1., -sin(rad(45)));
		glVertex3f(i / 180. * 6.5, 1., -sin(rad(i)));
	}
	glEnd();

	/// Top edge Screen
	glColor3f(0., 0., 0.);
	glBegin(GL_QUAD_STRIP);
	for (int i = 45; i <= 135; i = i + 1)
	{
		glVertex3f(i / 180. * 6.5, 2.5, -sin(rad(45)));
		glVertex3f(i / 180. * 6.5, 2.5, -sin(rad(i)));
	}
	glEnd();

	// Stand
	/// Front Face
	glBegin(GL_POLYGON);
	glVertex3f(3.25 - stdWidth, 0., -1.);
	glVertex3f(3.25 + stdWidth, 0., -1.);
	glVertex3f(3.25 + stdWidth, stdHight, -1.);
	glVertex3f(3.25 - stdWidth, stdHight, -1.);
	glEnd();

	/// Back face
	glColor3f(0.2, 0.2, 0.2);
	glBegin(GL_POLYGON);
	glVertex3f(3.25 - stdWidth, 0., -1. - stdThickness);
	glVertex3f(3.25 + stdWidth, 0., -1. - stdThickness);
	glVertex3f(3.25 + stdWidth, stdHight, -1. - stdThickness);
	glVertex3f(3.25 - stdWidth, stdHight, -1. - stdThickness);
	glEnd();

	/// Left Side face
	glBegin(GL_POLYGON);
	glVertex3f(3.25 - stdWidth, 0., -1.);
	glVertex3f(3.25 - stdWidth, 1., -1.);
	glVertex3f(3.25 - stdWidth, 1., -1. - stdThickness);
	glVertex3f(3.25 - stdWidth, 0., -1. - stdThickness);
	glEnd();

	/// Right Side face
	glBegin(GL_POLYGON);
	glVertex3f(3.25 + stdWidth, 0., -1.);
	glVertex3f(3.25 + stdWidth, stdHight, -1.);
	glVertex3f(3.25 + stdWidth, stdHight, -1. - stdThickness);
	glVertex3f(3.25 + stdWidth, 0., -1. - stdThickness);
	glEnd();

	/// Bottom Surface
	glPushMatrix();
	glColor3f(0.05, 0.05, 0.05);
	glTranslatef(1.5, 0., 0.15);
	glBegin(GL_QUAD_STRIP);
	for (int i = 45; i <= 135; i = i + 1)
	{
		glVertex3f(i / 180. * 3.5, .42, -sin(rad(i)));
		glVertex3f(i / 180. * 3.5, .42, -1.5 * sin(rad(i)));
	}
	glEnd();
	glPopMatrix();

	glPopMatrix();
}

void env::render()
{

	glPushMatrix();

	desktop();
	keyboard();
	// back face
	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 1.5, 8);
	glVertex3f(-9.9, 0.3, 8);
	glVertex3f(-9.9, 0.3, 4);
	glVertex3f(-9.9, 1.5, 4);
	glEnd();

	glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1, 1);
	glBindTexture(GL_TEXTURE_2D, textures[COUCH_SEAT]);

	glBegin(GL_POLYGON);
	glTexCoord2f(1., 1.);
	glVertex3f(-8.2, 1.5, 8);
	glTexCoord2f(1., 0.);
	glVertex3f(-8.2, 0.3, 8);
	glTexCoord2f(0., 0.);
	glVertex3f(-8.2, 0.3, 4);
	glTexCoord2f(0., 1.);
	glVertex3f(-8.2, 1.5, 4);

	glEnd();
	//

	// glDisable(GL_TEXTURE_2D);

	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 1.5, 8);
	glVertex3f(-8.2, 1.5, 8);
	glVertex3f(-8.2, 0.3, 8);
	glVertex3f(-9.9, 0.3, 8);
	glEnd();

	(1., 0, 0);
	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 1.5, 4);
	glVertex3f(-8.2, 1.5, 4);
	glVertex3f(-8.2, 0.3, 4);
	glVertex3f(-9.9, 0.3, 4);
	glEnd();
	//      glColor3f(0., 1, 1);

	glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1., 1.);
	glBindTexture(GL_TEXTURE_2D, textures[COUCH_PILLOW]);

	glBegin(GL_POLYGON);
	glTexCoord2f(0., 0.);
	glVertex3f(-9.9, 1.5, 8);
	glTexCoord2f(0., 1.);
	glVertex3f(-8.2, 1.5, 8);
	glTexCoord2f(1., 1.);
	glVertex3f(-8.2, 1.5, 4);
	glTexCoord2f(1., 0.);
	glVertex3f(-9.9, 1.5, 4);

	glEnd();
	glDisable(GL_TEXTURE_2D);
	// glColor3f(1., 1, 0);
	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 0.3, 8);
	glVertex3f(-8.2, 0.3, 8);
	glVertex3f(-8.2, 0.3, 4);
	glVertex3f(-9.9, 0.3, 4);
	glEnd();

	// pillow

	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 2.2, 8);
	glVertex3f(-9.9, 1.5, 8);
	glVertex3f(-9.9, 1.5, 4);
	glVertex3f(-9.9, 2.2, 4);
	glEnd();

	glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1., 1.);
	glBindTexture(GL_TEXTURE_2D, textures[COUCH_PILLOW]);

	glBegin(GL_POLYGON);
	glTexCoord2f(1., 1.);
	glVertex3f(-9.2, 2.2, 8);
	glTexCoord2f(1., 0.);
	glVertex3f(-9.2, 1.5, 8);
	glTexCoord2f(0., 0.);
	glVertex3f(-9.2, 1.5, 4);
	glTexCoord2f(0., 1.);
	glVertex3f(-9.2, 2.2, 4);

	glEnd();

	glDisable(GL_TEXTURE_2D);

	// SIDE LEFT
	// glColor3f(1,0,0);
	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 2.2, 8);
	glVertex3f(-8.2, 2.2, 8);
	glVertex3f(-8.2, 1.5, 8);
	glVertex3f(-9.9, 1.5, 8);
	glEnd();
	// SIDE RIGHT
	// glColor3f(0,1,0);
	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 2.2, 4);
	glVertex3f(-8.2, 2.2, 4);
	glVertex3f(-8.2, 1.5, 4);
	glVertex3f(-9.9, 1.5, 4);
	glEnd();
	// TOP
	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 2.2, 8);
	glVertex3f(-9.2, 2.2, 8);
	glVertex3f(-9.2, 2.2, 4);
	glVertex3f(-9.9, 2.2, 4);
	glEnd();
	// glColor3f(0,1,0);
	glBegin(GL_POLYGON);
	glVertex3f(-9.9, 1.5, 8);
	glVertex3f(-9.2, 1.5, 8);
	glVertex3f(-9.2, 1.5, 4);
	glVertex3f(-9.9, 1.5, 4);
	glEnd();

	// base
	glColor3f(0, 0, 0);
	glBegin(GL_POLYGON);
	glVertex3f(-8.2, 0.3, 8);
	glVertex3f(-8.2, 0, 8);
	glVertex3f(-8.2, 0, 7.9);
	glVertex3f(-8.2, 0.3, 7.9);
	glEnd();

	glColor3f(0, 0, 0);
	glBegin(GL_POLYGON);
	glVertex3f(-8.25, 0.3, 8);
	glVertex3f(-8.25, 0, 8);
	glVertex3f(-8.25, 0, 7.9);
	glVertex3f(-8.25, 0.3, 7.9);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.25, 0.3, 8);
	glVertex3f(-8.2, 0.3, 8);
	glVertex3f(-8.2, 0, 8);
	glVertex3f(-8.25, 0, 8);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.25, 0.3, 7.9);
	glVertex3f(-8.2, 0.3, 7.9);
	glVertex3f(-8.2, 0, 7.9);
	glVertex3f(-8.25, 0, 7.9);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.2, 0.3, 8);
	glVertex3f(-8.2, 0.3, 7.9);
	glVertex3f(-8.25, 0.3, 7.9);
	glVertex3f(-8.25, 0.3, 8);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.2, 0, 8);
	glVertex3f(-8.2, 0, 7.9);
	glVertex3f(-8.25, 0, 7.9);
	glVertex3f(-8.25, 0, 8);
	glEnd();

	// end base
	glColor3f(0, 0, 0);
	glBegin(GL_POLYGON);
	glVertex3f(-8.2, 0.3, 4);
	glVertex3f(-8.2, 0, 4);
	glVertex3f(-8.2, 0, 4.1);
	glVertex3f(-8.2, 0.3, 4.1);
	glEnd();

	glColor3f(0, 0, 0);
	glBegin(GL_POLYGON);
	glVertex3f(-8.25, 0.3, 4);
	glVertex3f(-8.25, 0, 4);
	glVertex3f(-8.25, 0, 4.1);
	glVertex3f(-8.25, 0.3, 4.1);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.25, 0.3, 4);
	glVertex3f(-8.2, 0.3, 4);
	glVertex3f(-8.2, 0, 4);
	glVertex3f(-8.25, 0, 4);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.25, 0.3, 4.1);
	glVertex3f(-8.2, 0.3, 4.1);
	glVertex3f(-8.2, 0, 4.1);
	glVertex3f(-8.25, 0, 4.1);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.2, 0.3, 4);
	glVertex3f(-8.2, 0.3, 4.1);
	glVertex3f(-8.25, 0.3, 4.1);
	glVertex3f(-8.25, 0.3, 4);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex3f(-8.2, 0, 4);
	glVertex3f(-8.2, 0, 4.1);
	glVertex3f(-8.25, 0, 4.1);
	glVertex3f(-8.25, 0, 4);
	glEnd();

	glPushMatrix();
	glTranslatef(0., 2., 0.);
	// Bigger TV
	const GLfloat tvFrontX = 9.35f;
	const GLfloat tvBackX = 9.98f;
	const GLfloat tvBottomY = 2.35f;
	const GLfloat tvTopY = 6.75f;
	const GLfloat tvMinZ = 0.15f;
	const GLfloat tvMaxZ = 6.85f;
	const GLfloat tvBackMinZ = 1.05f;
	const GLfloat tvBackMaxZ = 5.95f;

	glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1., 1.);
	glBindTexture(GL_TEXTURE_2D, textures[TV_FRONT]);
	glBegin(GL_POLYGON);
	glTexCoord2f(0., 0.);
	glVertex3f(tvFrontX, tvBottomY, tvMinZ);
	glTexCoord2f(1., 0.);
	glVertex3f(tvFrontX, tvBottomY, tvMaxZ);
	glTexCoord2f(1., 1.);
	glVertex3f(tvFrontX, tvTopY, tvMaxZ);
	glTexCoord2f(0., 1.);
	glVertex3f(tvFrontX, tvTopY, tvMinZ);
	glEnd();
	glDisable(GL_TEXTURE_2D);

	glColor3f(192 / 255.0f, 192 / 255.0f, 192 / 255.0f);
	// back plate
	glBegin(GL_POLYGON);
	glVertex3f(tvBackX, tvBottomY, tvBackMinZ);
	glVertex3f(tvBackX, tvBottomY, tvBackMaxZ);
	glVertex3f(tvBackX, tvTopY, tvBackMaxZ);
	glVertex3f(tvBackX, tvTopY, tvBackMinZ);
	glEnd();
	// left side
	glBegin(GL_POLYGON);
	glVertex3f(tvBackX, tvTopY, tvBackMinZ);
	glVertex3f(tvBackX, tvBottomY, tvBackMinZ);
	glVertex3f(tvFrontX, tvBottomY, tvMinZ);
	glVertex3f(tvFrontX, tvTopY, tvMinZ);
	glEnd();
	// right side
	glBegin(GL_POLYGON);
	glVertex3f(tvBackX, tvTopY, tvBackMaxZ);
	glVertex3f(tvBackX, tvBottomY, tvBackMaxZ);
	glVertex3f(tvFrontX, tvBottomY, tvMaxZ);
	glVertex3f(tvFrontX, tvTopY, tvMaxZ);
	glEnd();
	// top
	glBegin(GL_POLYGON);
	glVertex3f(tvBackX, tvTopY, tvBackMinZ);
	glVertex3f(tvBackX, tvTopY, tvBackMaxZ);
	glVertex3f(tvFrontX, tvTopY, tvMaxZ);
	glVertex3f(tvFrontX, tvTopY, tvMinZ);
	glEnd();
	// bottom
	glBegin(GL_POLYGON);
	glVertex3f(tvBackX, tvBottomY, tvBackMinZ);
	glVertex3f(tvBackX, tvBottomY, tvBackMaxZ);
	glVertex3f(tvFrontX, tvBottomY, tvMaxZ);
	glVertex3f(tvFrontX, tvBottomY, tvMinZ);
	glEnd();

	glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1., 1.);
	glBindTexture(GL_TEXTURE_2D, textures[PIC]);
	glBegin(GL_POLYGON);
	glTexCoord2f(1., 1.);
	glVertex3f(-9.95, 5, -3);
	glTexCoord2f(1., 0.);
	glVertex3f(-9.95, 5, 1);
	glTexCoord2f(0., 0.);
	glVertex3f(-9.95, 3, 1);
	glTexCoord2f(0., 1.);
	glVertex3f(-9.95, 3, -3);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	// tv table
	glBegin(GL_POLYGON);
	glVertex3f(9.9, 1.5, 6);
	glVertex3f(9.9, 0.0, 6);
	glVertex3f(9.9, 0.0, 1);
	glVertex3f(9.9, 1.5, 1);
	glEnd();

	glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1, 1);
	glBindTexture(GL_TEXTURE_2D, textures[TV_TABLE]);

	glBegin(GL_POLYGON);
	glTexCoord2f(1., 1.);
	glVertex3f(8.2, 1.5, 6);
	glTexCoord2f(1., 0.);
	glVertex3f(8.2, 0.0, 6);
	glTexCoord2f(0., 0.);
	glVertex3f(8.2, 0.0, 1);
	glTexCoord2f(0., 1.);
	glVertex3f(8.2, 1.5, 1);

	glEnd();
	glDisable(GL_TEXTURE_2D);

	glBegin(GL_POLYGON);
	glVertex3f(9.9, 1.5, 6);
	glVertex3f(8.2, 1.5, 6);
	glVertex3f(8.2, 0.0, 6);
	glVertex3f(9.9, 0.0, 6);
	glEnd();

	glBegin(GL_POLYGON);
	glVertex3f(9.9, 1.5, 1);
	glVertex3f(8.2, 1.5, 1);
	glVertex3f(8.2, 0.0, 1);
	glVertex3f(9.9, 0.0, 1);
	glEnd();
	//      glColor3f(0., 1, 1);

	//   glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1., 1.);
	// glBindTexture(GL_TEXTURE_2D, textures[COUCH_PILLOW]);

	glBegin(GL_POLYGON);
	// glTexCoord2f(0.,0.);
	glVertex3f(9.9, 1.5, 6);
	// glTexCoord2f(0., 1.);
	glVertex3f(8.2, 1.5, 6);
	// glTexCoord2f(1., 1.);
	glVertex3f(8.2, 1.5, 1);
	// glTexCoord2f(1., 0.);
	glVertex3f(9.9, 1.5, 1);

	glEnd();
	glDisable(GL_TEXTURE_2D);
	// glColor3f(1., 1, 0);
	glBegin(GL_POLYGON);
	glVertex3f(9.9, 0.0, 6);
	glVertex3f(8.2, 0.0, 6);
	glVertex3f(8.2, 0.0, 1);
	glVertex3f(9.9, 0.0, 1);
	glEnd();

	// speaker
	glColor3f(0, 0, 0);

	glBegin(GL_POLYGON);
	glVertex3f(9.9, 2.9, 5);
	glVertex3f(9.9, 0.0, 5);
	glVertex3f(9.9, 0.0, 4.2);
	glVertex3f(9.9, 2.9, 4.2);
	glEnd();

	glEnable(GL_TEXTURE_2D);
	glColor3f(1., 1, 1);
	glBindTexture(GL_TEXTURE_2D, textures[SPEAKER]);

	glBegin(GL_POLYGON);
	glTexCoord2f(1., 1.);
	glVertex3f(8.5, 2.9, 5);
	glTexCoord2f(1., 0.);
	glVertex3f(8.5, 0.0, 5);
	glTexCoord2f(0., 0.);
	glVertex3f(8.5, 0.0, 4.2);
	glTexCoord2f(0., 1.);
	glVertex3f(8.5, 2.9, 4.2);

	glEnd();
	glDisable(GL_TEXTURE_2D);

	glColor3f(0, 0, 0);
	glBegin(GL_POLYGON);
	glVertex3f(9.9, 2.9, 5);
	glVertex3f(8.5, 2.9, 5);
	glVertex3f(8.5, 0.0, 5);
	glVertex3f(9.9, 0.0, 5);
	glEnd();

	glBegin(GL_POLYGON);
	glVertex3f(9.9, 2.9, 4.2);
	glVertex3f(8.5, 2.9, 4.2);
	glVertex3f(8.5, 0.0, 4.2);
	glVertex3f(9.9, 0.0, 4.2);
	glEnd();
	//      glColor3f(0., 1, 1);

	//   glEnable(GL_TEXTURE_2D);

	// glBindTexture(GL_TEXTURE_2D, textures[COUCH_PILLOW]);

	glBegin(GL_POLYGON);
	// glTexCoord2f(0.,0.);
	glVertex3f(9.9, 2.9, 5);
	// glTexCoord2f(0., 1.);
	glVertex3f(8.5, 2.9, 5);
	// glTexCoord2f(1., 1.);
	glVertex3f(8.5, 2.9, 4.2);
	// glTexCoord2f(1., 0.);
	glVertex3f(9.9, 2.9, 4.2);

	glEnd();
	glDisable(GL_TEXTURE_2D);
	// glColor3f(1., 1, 0);
	glBegin(GL_POLYGON);
	glVertex3f(9.9, 0.0, 5);
	glVertex3f(8.5, 0.0, 5);
	glVertex3f(8.5, 0.0, 4.2);
	glVertex3f(9.9, 0.0, 4.2);
	glEnd();

	glPopMatrix();
}

#endif ENV_COUCH
