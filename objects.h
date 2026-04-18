#ifndef OBJECTS
#define OBJECTS

#include <GLUT/glut.h>
// #include <GL/freeglut.h>
#include "bmpLoader.h"

#include "cpu_fan.h"
#include "cpu_motherboard.h"
#include "cpu_case.h"
#include "cpu_ram.h"
#include "cpu_chipset.h"
#include "cpu_gpu.h"
#include "cpu_psu.h"
#include "cpu_harddisk.h"
#include "environment_objects.h"
#include "env_table.h"
#include "cpu_cable.h"

cpu_fan fan_;
cpu_motherboard motherboard_;
cpu_case case_;
cpu_ramstick ram_;
cpu_chipset chipset_;
cpu_gpu gpu_;
cpu_psu psu_;
cpu_harddisk harddisk_;
env env_;
env_table envTable_;
cable sata_;

void drawCube()
{

	glPushMatrix();

	GLfloat wallHeight = 9.;

	glColor3f(0.792f + 0.1f, 0.561f + 0.1f, 0.258f + 0.1f);
	glBegin(GL_POLYGON);
	glVertex3f(-10.0f, 0.0f, -10.0f);
	glVertex3f(-10.0f, 0.0f, 10.0f);
	glVertex3f(-10.0f, wallHeight, 10.0f);
	glVertex3f(-10.0f, wallHeight, -10.0f);
	glEnd();

	glBegin(GL_POLYGON);
	glVertex3f(10.f, 0.0f, -10.0f);
	glVertex3f(10.f, 0.0f, 10.f);
	glVertex3f(10.f, wallHeight, 10.f);
	glVertex3f(10.f, wallHeight, -10.0f);
	glEnd();

	// front face
	glBegin(GL_POLYGON);
	glVertex3f(-10.0f, 0.0f, -10.0f);
	glVertex3f(10.f, 0.0f, -10.0f);
	glVertex3f(10.f, wallHeight, -10.0f);
	glVertex3f(-10.0f, wallHeight, -10.0f);
	glEnd();

	// Door animation state
	const float targetDoorAngle = doorOpen ? 78.0f : 0.0f;
	const float doorSpeed = 170.0f; // degrees per second
	if (doorAngle < targetDoorAngle)
	{
		doorAngle += doorSpeed * deltaTime;
		if (doorAngle > targetDoorAngle)
			doorAngle = targetDoorAngle;
	}
	else if (doorAngle > targetDoorAngle)
	{
		doorAngle -= doorSpeed * deltaTime;
		if (doorAngle < targetDoorAngle)
			doorAngle = targetDoorAngle;
	}

	// Door frame on BACK wall (z = 10), larger size
	const float wallZ = 10.0f;
	const float doorBottom = 0.0f;
	const float doorTop = 6.2f;
	const float doorWidth = 2.8f;
	const float hingeX = -6.2f;
	const float doorThickness = 0.22f;
	const float passageDepth = 3.0f;

	// Back wall with an actual doorway opening
	glColor3f(0.792f + 0.1f, 0.561f + 0.1f, 0.258f + 0.1f);
	// left wall segment
	glBegin(GL_POLYGON);
	glVertex3f(-10.0f, 0.0f, wallZ);
	glVertex3f(hingeX, 0.0f, wallZ);
	glVertex3f(hingeX, wallHeight, wallZ);
	glVertex3f(-10.0f, wallHeight, wallZ);
	glEnd();
	// right wall segment
	glBegin(GL_POLYGON);
	glVertex3f(hingeX + doorWidth, 0.0f, wallZ);
	glVertex3f(10.0f, 0.0f, wallZ);
	glVertex3f(10.0f, wallHeight, wallZ);
	glVertex3f(hingeX + doorWidth, wallHeight, wallZ);
	glEnd();
	// upper lintel segment
	glBegin(GL_POLYGON);
	glVertex3f(hingeX, doorTop, wallZ);
	glVertex3f(hingeX + doorWidth, doorTop, wallZ);
	glVertex3f(hingeX + doorWidth, wallHeight, wallZ);
	glVertex3f(hingeX, wallHeight, wallZ);
	glEnd();

	// Space behind doorway (so it's not another flat wall)
	glColor3f(0.08f, 0.08f, 0.1f);
	// passage floor
	glBegin(GL_POLYGON);
	glVertex3f(hingeX, -0.3f, wallZ);
	glVertex3f(hingeX + doorWidth, -0.3f, wallZ);
	glVertex3f(hingeX + doorWidth, -0.3f, wallZ + passageDepth);
	glVertex3f(hingeX, -0.3f, wallZ + passageDepth);
	glEnd();
	// passage ceiling
	glBegin(GL_POLYGON);
	glVertex3f(hingeX, doorTop, wallZ);
	glVertex3f(hingeX + doorWidth, doorTop, wallZ);
	glVertex3f(hingeX + doorWidth, doorTop, wallZ + passageDepth);
	glVertex3f(hingeX, doorTop, wallZ + passageDepth);
	glEnd();
	// passage left wall
	glBegin(GL_POLYGON);
	glVertex3f(hingeX, 0.0f, wallZ);
	glVertex3f(hingeX, doorTop, wallZ);
	glVertex3f(hingeX, doorTop, wallZ + passageDepth);
	glVertex3f(hingeX, 0.0f, wallZ + passageDepth);
	glEnd();
	// passage right wall
	glBegin(GL_POLYGON);
	glVertex3f(hingeX + doorWidth, 0.0f, wallZ);
	glVertex3f(hingeX + doorWidth, doorTop, wallZ);
	glVertex3f(hingeX + doorWidth, doorTop, wallZ + passageDepth);
	glVertex3f(hingeX + doorWidth, 0.0f, wallZ + passageDepth);
	glEnd();
	// passage back panel
	glBegin(GL_POLYGON);
	glVertex3f(hingeX, 0.0f, wallZ + passageDepth);
	glVertex3f(hingeX + doorWidth, 0.0f, wallZ + passageDepth);
	glVertex3f(hingeX + doorWidth, doorTop, wallZ + passageDepth);
	glVertex3f(hingeX, doorTop, wallZ + passageDepth);
	glEnd();

	glColor3f(0.16f, 0.10f, 0.06f);
	glBegin(GL_LINE_LOOP);
	glVertex3f(hingeX, doorBottom, wallZ - 0.01f);
	glVertex3f(hingeX + doorWidth, doorBottom, wallZ - 0.01f);
	glVertex3f(hingeX + doorWidth, doorTop, wallZ - 0.01f);
	glVertex3f(hingeX, doorTop, wallZ - 0.01f);
	glEnd();

	// Hinged door slab (opens inward from back wall)
	glPushMatrix();
	glTranslatef(hingeX, doorBottom, wallZ - 0.02f); // hinge pivot
	glRotatef(doorAngle, 0.f, 1.f, 0.f);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[WOODEN_FINISH]);
	glColor3f(1.f, 1.f, 1.f);
	// outer face
	glBegin(GL_POLYGON);
	glTexCoord2f(0.f, 0.f);
	glVertex3f(0.f, 0.f, 0.f);
	glTexCoord2f(1.f, 0.f);
	glVertex3f(doorWidth, 0.f, 0.f);
	glTexCoord2f(1.f, 1.f);
	glVertex3f(doorWidth, doorTop - doorBottom, 0.f);
	glTexCoord2f(0.f, 1.f);
	glVertex3f(0.f, doorTop - doorBottom, 0.f);
	glEnd();
	// inner face
	glBegin(GL_POLYGON);
	glTexCoord2f(1.f, 0.f);
	glVertex3f(0.f, 0.f, -doorThickness);
	glTexCoord2f(0.f, 0.f);
	glVertex3f(doorWidth, 0.f, -doorThickness);
	glTexCoord2f(0.f, 1.f);
	glVertex3f(doorWidth, doorTop - doorBottom, -doorThickness);
	glTexCoord2f(1.f, 1.f);
	glVertex3f(0.f, doorTop - doorBottom, -doorThickness);
	glEnd();
	// top edge
	glBegin(GL_POLYGON);
	glTexCoord2f(0.f, 0.f);
	glVertex3f(0.f, doorTop - doorBottom, 0.f);
	glTexCoord2f(1.f, 0.f);
	glVertex3f(doorWidth, doorTop - doorBottom, 0.f);
	glTexCoord2f(1.f, 1.f);
	glVertex3f(doorWidth, doorTop - doorBottom, -doorThickness);
	glTexCoord2f(0.f, 1.f);
	glVertex3f(0.f, doorTop - doorBottom, -doorThickness);
	glEnd();
	// bottom edge
	glBegin(GL_POLYGON);
	glTexCoord2f(0.f, 0.f);
	glVertex3f(0.f, 0.f, 0.f);
	glTexCoord2f(1.f, 0.f);
	glVertex3f(doorWidth, 0.f, 0.f);
	glTexCoord2f(1.f, 1.f);
	glVertex3f(doorWidth, 0.f, -doorThickness);
	glTexCoord2f(0.f, 1.f);
	glVertex3f(0.f, 0.f, -doorThickness);
	glEnd();
	// free (handle-side) edge
	glBegin(GL_POLYGON);
	glTexCoord2f(0.f, 0.f);
	glVertex3f(doorWidth, 0.f, 0.f);
	glTexCoord2f(1.f, 0.f);
	glVertex3f(doorWidth, doorTop - doorBottom, 0.f);
	glTexCoord2f(1.f, 1.f);
	glVertex3f(doorWidth, doorTop - doorBottom, -doorThickness);
	glTexCoord2f(0.f, 1.f);
	glVertex3f(doorWidth, 0.f, -doorThickness);
	glEnd();
	// hinge edge
	glBegin(GL_POLYGON);
	glTexCoord2f(0.f, 0.f);
	glVertex3f(0.f, 0.f, 0.f);
	glTexCoord2f(1.f, 0.f);
	glVertex3f(0.f, doorTop - doorBottom, 0.f);
	glTexCoord2f(1.f, 1.f);
	glVertex3f(0.f, doorTop - doorBottom, -doorThickness);
	glTexCoord2f(0.f, 1.f);
	glVertex3f(0.f, 0.f, -doorThickness);
	glEnd();
	glDisable(GL_TEXTURE_2D);

	// 3D door handle (visible both sides)
	const float hx1 = doorWidth - 0.45f;
	const float hx2 = doorWidth - 0.22f;
	const float hy1 = 2.75f;
	const float hy2 = 3.12f;
	const float hFront = 0.09f;
	const float hBack = -doorThickness - 0.09f;

	glColor3f(0.82f, 0.70f, 0.20f);
	glBegin(GL_QUADS);
	// front face
	glVertex3f(hx1, hy1, hFront);
	glVertex3f(hx2, hy1, hFront);
	glVertex3f(hx2, hy2, hFront);
	glVertex3f(hx1, hy2, hFront);
	// back face
	glVertex3f(hx1, hy1, hBack);
	glVertex3f(hx2, hy1, hBack);
	glVertex3f(hx2, hy2, hBack);
	glVertex3f(hx1, hy2, hBack);
	// top
	glVertex3f(hx1, hy2, hBack);
	glVertex3f(hx2, hy2, hBack);
	glVertex3f(hx2, hy2, hFront);
	glVertex3f(hx1, hy2, hFront);
	// bottom
	glVertex3f(hx1, hy1, hBack);
	glVertex3f(hx2, hy1, hBack);
	glVertex3f(hx2, hy1, hFront);
	glVertex3f(hx1, hy1, hFront);
	// left
	glVertex3f(hx1, hy1, hBack);
	glVertex3f(hx1, hy2, hBack);
	glVertex3f(hx1, hy2, hFront);
	glVertex3f(hx1, hy1, hFront);
	// right
	glVertex3f(hx2, hy1, hBack);
	glVertex3f(hx2, hy2, hBack);
	glVertex3f(hx2, hy2, hFront);
	glVertex3f(hx2, hy1, hFront);
	glEnd();

	glPopMatrix();

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[WALL]);
	/////fill
	glDisable(GL_TEXTURE_2D);

	glEnable(GL_TEXTURE_2D);
	glColor3f(1, 1, 1);
	glBindTexture(GL_TEXTURE_2D, textures[CEILING]);

	glBegin(GL_POLYGON);
	glTexCoord2f(3., 3.);
	glVertex3f(-10.0f, wallHeight, -10.0f);
	glTexCoord2f(3., 0.);
	glVertex3f(10.1f, wallHeight, -10.0f);
	glTexCoord2f(0., 3.);
	glVertex3f(10.1f, wallHeight, 10.0f);
	glTexCoord2f(0., 0.);
	glVertex3f(-10.0f, wallHeight, 10.0f);

	glEnd();

	glDisable(GL_TEXTURE_2D);

	glPopMatrix();
}

void drawGround()
{

	glColor3f(1., 1., 1.);
	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textures[WOODEN_FINISH]);
	glColor3f(1., 1., 1.);
	glBegin(GL_QUADS);
	glTexCoord2f(3., 3.);
	glVertex3f(-15., -0.3f, -15.f);
	glTexCoord2f(3., 0.);
	glVertex3f(-15.f, -0.3f, 15.f);
	glTexCoord2f(0., 0.);
	glVertex3f(15.f, -0.3f, 15.f);
	glTexCoord2f(0., 3.);
	glVertex3f(15.f, -0.3f, -15.f);
	glEnd();
	glPopMatrix();
	glDisable(GL_TEXTURE_2D);
}

void drawCPU()
{
	fan_.render(); // Renders Fan
	motherboard_.render();
	ram_.render(8., 4.845, -4.296);
	ram_.render(8., 4.845, -4.268);
	ram_.render(8., 4.845, -4.235);
	chipset_.render();
	gpu_.render();
	psu_.render();
	harddisk_.render();
	env_.render();
	envTable_.render();
	sata_.render();
	case_.render();
}

#endif // OBJECTS