#ifndef PICKING_H
#define PICKING_H

#include <GLUT/glut.h>
#include "objects.h"
#include "parameter.h"

// encode/decode pick id to color
static inline void idToColor(unsigned int id, unsigned char &r, unsigned char &g, unsigned char &b)
{
  r = (id >> 16) & 0xFF;
  g = (id >> 8) & 0xFF;
  b = id & 0xFF;
}

static inline unsigned int colorToId(unsigned char r, unsigned char g, unsigned char b)
{
  return ((unsigned int)r << 16) | ((unsigned int)g << 8) | (unsigned int)b;
}

// perform a pick at window coords (mx,my) and return decoded id or -1
static inline int pickAt(int mx, int my)
{
  // Save and set simple state
  glPushAttrib(GL_ALL_ATTRIB_BITS);
  glDisable(GL_LIGHTING);
  glDisable(GL_BLEND);
  glDisable(GL_DITHER);
  glDisable(GL_TEXTURE_2D);

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // render pick-only geometry
  gpu_.renderForPick();
  harddisk_.renderForPick();
  psu_.renderForPick();
  envTable_.renderForPick();

  unsigned char pixel[3] = {0, 0, 0};
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  int readY = viewport[3] - my - 1;
  glReadPixels(mx, readY, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);

  glPopAttrib();

  unsigned int id = colorToId(pixel[0], pixel[1], pixel[2]);
  if (id == 0)
    return -1;
  return (int)id;
}

#endif // PICKING_H
