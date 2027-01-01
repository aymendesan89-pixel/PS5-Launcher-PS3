#ifndef SUNSET_FRUSTUM_H
#define SUNSET_FRUSTUM_H
#include "transform3d.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { float a,b,c,d; } Plane3;
typedef struct { Plane3 planes[6]; } Frustum3;
typedef struct { Vec3 min,max; } Aabb3;
int frustum3_from_view_projection(Frustum3 *out,const Mat4 *view_projection);
int frustum3_intersects_aabb(const Frustum3 *frustum,const Aabb3 *bounds);
#ifdef __cplusplus
}
#endif
#endif
