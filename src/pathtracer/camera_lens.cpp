#include "camera.h"

#include <iostream>
#include <sstream>
#include <fstream>

#include "CGL/misc.h"
#include "CGL/vector2D.h"
#include "CGL/vector3D.h"

using std::cout;
using std::endl;
using std::max;
using std::min;
using std::ifstream;
using std::ofstream;

namespace CGL {

using Collada::CameraInfo;

Ray Camera::generate_ray_for_thin_lens(double x, double y, double rndR, double rndTheta) const {
  // Part 2, Task 4:
  // compute position and direction of ray from the input sensor sample coordinate.
  // Note: use rndR and rndTheta to uniformly sample a unit disk.

    double tan_h = tan(0.5 * hFov * PI / 180);
    double tan_v = tan(0.5 * vFov * PI / 180);
    Vector3D v_camera = Vector3D((2 * x * tan_h) - tan_h, (2 * y * tan_v) - tan_v, -1);
    Vector3D v_world = c2w * v_camera;
    v_world.normalize();
    Ray redr = Ray(pos, v_world);


    double tempx = lensRadius * sqrt(rndR) * cos(rndTheta);
    double tempy = lensRadius * sqrt(rndR) * sin(rndTheta);
    Vector3D pLens = Vector3D(tempx, tempy, 0);
    Vector3D pFocus = v_camera * focalDistance - pLens;
    pFocus.normalize();
    Ray bluer = Ray(c2w * pLens + pos, c2w * pFocus);
    bluer.max_t = fClip;
    bluer.min_t = nClip;

  return bluer;
}


} // namespace CGL
