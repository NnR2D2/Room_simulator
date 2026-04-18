#include "picking.h"
#include "parameter.h"
#include "objects.h"

// We render a pick pass: clear, draw pick-only geometry, read pixel
int pickAt(int mx, int my)
{
  // Save current state
  GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
  GLboolean texWasEnabled = glIsEnabled(GL_TEXTURE_2D);

  glPushAttrib(GL_ALL_ATTRIB_BITS);

  // Set up for flat color rendering
  glDisable(GL_LIGHTING);
  glDisable(GL_BLEND);
  glDisable(GL_DITHER);
  glDisable(GL_TEXTURE_2D);

  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Render pick colors for chosen objects
  // Each object must have pickId set.
  gpu_.renderForPick();
  harddisk_.renderForPick();
  psu_.renderForPick();
  envTable_.renderForPick();

  // Read pixel (note OpenGL window origin lower-left)
  unsigned char pixel[3] = {0, 0, 0};
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  int readY = viewport[3] - my - 1;
  glReadPixels(mx, readY, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixel);

  // restore state
  glPopAttrib();

  unsigned int id = colorToId(pixel[0], pixel[1], pixel[2]);
  if (id == 0)
    return -1; // reserve 0 as "no object"
  return (int)id;
}
