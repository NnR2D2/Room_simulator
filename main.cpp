
#include <GLUT/glut.h>
#include <iostream>

#include <libgen.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>

#include "parameter.h"
#include "motion.h"
#include "objects.h"
#include "bitmap.h"
#include "light.h"
#include "picking.h"

/* TEXTURE HANDLING */
void loadTexture(GLuint texture, const char *filename)
{
	BmpLoader image(filename);
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, image.iWidth, image.iHeight, GL_RGB, GL_UNSIGNED_BYTE, image.data);
}

void textureInit()
{
	// Create Texture.
	textures = new GLuint[NUM_TEXTURE];
	glGenTextures(NUM_TEXTURE, textures);

	// Load the Texture.
	for (int i = 0; i < NUM_TEXTURE; i++)
		loadTexture(textures[i], texPath[i]);
}

/* REDNDERING HANDLING */
void change_size(int w, int h)
{
	// Update global parameters
	width = w;
	hight = h;
	// Do reshape
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	float ratio = 0.0f;
	h = h == 0 ? 1 : h;
	ratio = (float)w / (float)h;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(80.0f, ratio, 0.7f, 100.0f);
	glMatrixMode(GL_MODELVIEW);
}

void renderScene()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	gluLookAt(x, 5.0f, z,
						x + lx, y, z + lz,
						0.0f, 1.0f, 0.0f);

	if (page == 1)
	{
		drawGround();
		drawCube();
		cpuView();
		drawCPU();
	}
	else if (page == 0)
	{
		front_page();
		progress_wheel();
	}
	glutSwapBuffers();
}

// forward declarations for mouse callbacks
void onMouseClick(int button, int state, int x, int y);
void onMouseDrag(int x, int y);

void opengl_init(void)
{
	glEnable(GL_DEPTH_TEST);
	textureInit();
	// assign pick IDs (non-zero)
	gpu_.pickId = 1;
	harddisk_.pickId = 2;
	psu_.pickId = 3;
	envTable_.pickId = 4;
	glutDisplayFunc(renderScene);
	glutIdleFunc(renderScene);
	glutReshapeFunc(change_size);
	glutKeyboardFunc(processNormalKeys);
	glutSpecialFunc(processSpecialKeys);
	glutPassiveMotionFunc(mouse_follow);
	glutMouseFunc(onMouseClick);
	glutMotionFunc(onMouseDrag);
	show_light_effect();
}

// Simple mouse handlers for picking and dragging
void onMouseClick(int button, int state, int x, int y)
{
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		int id = pickAt(x, y);
		selectedPickId = id;
		lastMouseX = x;
		lastMouseY = y;
		if (selectedPickId == gpu_.pickId)
		{
			isDragging = true;
		}
		else
		{
			isDragging = false;
		}
	}
	if (button == GLUT_LEFT_BUTTON && state == GLUT_UP)
	{
		isDragging = false;
	}
}

void onMouseDrag(int x, int y)
{
	if (!isDragging)
		return;
	int dx = x - lastMouseX;
	// Map pixel delta to world movement along GPU's move.x
	float scale = 0.02f;
	gpu_.move.x += -dx * scale; // negative to match visible drag
	if (gpu_.move.x < disapphereLimit)
		gpu_.move.x = disapphereLimit;
	if (gpu_.move.x > 0.0f)
		gpu_.move.x = 0.0f;
	lastMouseX = x;
	lastMouseY = y;
}

void setDeltaTime()
{
	int timeSinceStart = glutGet(GLUT_ELAPSED_TIME);
	deltaTime = (timeSinceStart - oldTimeSinceStart) * 0.2f;
	oldTimeSinceStart = timeSinceStart;
}

int main(int argc, char **argv)
{
	// Attempt to change working directory to the executable's directory so
	// relative resource paths (e.g. "data/...") work even when launching
	// the binary from a different current directory.
	if (argc > 0 && argv[0])
	{
		char resolvedPath[PATH_MAX];
		if (realpath(argv[0], resolvedPath) != NULL)
		{
			char *dir = dirname(resolvedPath);
			if (dir && chdir(dir) != 0)
			{
				perror("chdir");
			}
		}
	}
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(width, hight);
	glutCreateWindow("Graphical Simulation of Desktop & it's Components");
	opengl_init();
	glutFullScreen();
	setDeltaTime();
	glutMainLoop();
	getchar();
	return 0;
}
