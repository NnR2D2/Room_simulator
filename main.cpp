
#include <GLUT/glut.h>
#include <iostream>

#include <libgen.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "parameter.h"
#include "motion.h"
#include "objects.h"
#include "bitmap.h"
#include "light.h"
#include "picking.h"

/* TEXTURE HANDLING */
bool hasBmpExtension(const char *filename)
{
	if (filename == NULL)
		return false;
	const char *dot = strrchr(filename, '.');
	if (dot == NULL)
		return false;
	return strcmp(dot, ".bmp") == 0 || strcmp(dot, ".BMP") == 0;
}

void createFallbackTexture(GLuint texture)
{
	static const unsigned char checker[] = {
			255, 0, 255, 0, 0, 0,
			0, 0, 0, 255, 0, 255};

	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, checker);
}

void loadTexture(GLuint texture, const char *filename)
{
	if (filename == NULL || access(filename, R_OK) != 0 || !hasBmpExtension(filename))
	{
		printf("WARN : TEXTURE LOAD - Fallback texture used : File = %s\n", filename ? filename : "<null>");
		createFallbackTexture(texture);
		return;
	}

	BmpLoader image(filename);
	if (image.data == NULL || image.iWidth <= 0 || image.iHeight <= 0)
	{
		printf("WARN : TEXTURE LOAD - Invalid BMP data, fallback used : File = %s\n", filename);
		createFallbackTexture(texture);
		return;
	}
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
	const int texPathCount = (int)(sizeof(texPath) / sizeof(texPath[0]));
	if (texPathCount != NUM_TEXTURE)
	{
		printf("WARN : TEXTURE COUNT - NUM_TEXTURE=%d but texPathCount=%d\n", NUM_TEXTURE, texPathCount);
	}

	// Create Texture.
	textures = new GLuint[NUM_TEXTURE];
	for (int i = 0; i < NUM_TEXTURE; i++)
		textures[i] = 0;
	glGenTextures(NUM_TEXTURE, textures);

	// Load the Texture.
	for (int i = 0; i < NUM_TEXTURE; i++)
	{
		if (i < texPathCount)
			loadTexture(textures[i], texPath[i]);
		else
			createFallbackTexture(textures[i]);
	}
}

void setDeltaTime();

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
	setDeltaTime();
	updateKeyboardMotion();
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
	glutKeyboardUpFunc(processNormalKeysUp);
	glutSpecialFunc(processSpecialKeys);
	glutSpecialUpFunc(processSpecialKeysUp);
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
	if (oldTimeSinceStart == 0)
	{
		oldTimeSinceStart = timeSinceStart;
		deltaTime = 0.016f;
		return;
	}

	deltaTime = (timeSinceStart - oldTimeSinceStart) / 1000.0f;
	if (deltaTime < 0.001f)
		deltaTime = 0.001f;
	if (deltaTime > 0.05f)
		deltaTime = 0.05f;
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
	glutMainLoop();
	getchar();
	return 0;
}
